// Neon Klein - original native Direct3D9 backend, C++03.
#ifdef _XBOX
#include <xtl.h>
#include <d3dx9.h>
#include <xaudio2.h>
#else
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <d3d9.h>
#include <d3dx9.h>
#include <xinput.h>
#include <xaudio2.h>
#pragma comment(lib,"d3d9.lib")
#pragma comment(lib,"d3dx9.lib")
#pragma comment(lib,"xinput.lib")
#pragma comment(lib,"ole32.lib")
#endif
#include "game.h"
#include <cstring>
using namespace nk;
static IDirect3D9* api=0;static IDirect3DDevice9* dev=0;static IDirect3DVertexDeclaration9* decl=0;static IDirect3DVertexShader9* vs=0;static IDirect3DPixelShader9* ps=0;
static bool running=true;
#ifdef _XBOX
static const char* savePath="game:\\neon_klein.sav";
#else
static const char* savePath="neon_klein.sav";
#endif
static void logmsg(const char* s){OutputDebugStringA(s);OutputDebugStringA("\n");}
static void saveBest(const Game& g){FILE* f=fopen(savePath,"w");if(f){fprintf(f,"%d %d\n",g.best,g.unlocked);for(int i=0;i<100;i++)fputc(g.cleared[i]?'1':'0',f);fputc('\n',f);fclose(f);}}
static int loadBest(Game& g){int n=0;FILE* f=fopen(savePath,"r");if(f){if(fscanf(f,"%d",&n)!=1||n<0)n=0;if(fscanf(f,"%d",&g.unlocked)!=1||g.unlocked<1||g.unlocked>100)g.unlocked=1;int c;do{c=fgetc(f);}while(c==' '||c=='\r'||c=='\n');for(int i=0;i<100&&(c=='0'||c=='1');i++){g.cleared[i]=c=='1';c=fgetc(f);}fclose(f);}return n;}
static const char* vert="struct O {float4 p:POSITION;float4 c:COLOR0;}; O main(float3 p:POSITION,float4 c:COLOR0){O o;o.p=float4(p,1);o.c=c;return o;}";
static const char* pixel="float4 main(float4 c:COLOR0):COLOR0{return c;}";
static bool shader(const char* src,const char* profile,ID3DXBuffer** code){ID3DXBuffer* err=0;HRESULT hr=D3DXCompileShader(src,(UINT)strlen(src),0,0,"main",profile,0,code,&err,0);if(err){logmsg((const char*)err->GetBufferPointer());err->Release();}return SUCCEEDED(hr);}
static bool initGraphics(HWND window){api=Direct3DCreate9(D3D_SDK_VERSION);if(!api)return false;D3DPRESENT_PARAMETERS pp;ZeroMemory(&pp,sizeof(pp));pp.BackBufferWidth=1280;pp.BackBufferHeight=720;pp.BackBufferFormat=D3DFMT_X8R8G8B8;pp.BackBufferCount=1;pp.SwapEffect=D3DSWAPEFFECT_DISCARD;pp.PresentationInterval=D3DPRESENT_INTERVAL_ONE;pp.hDeviceWindow=window;
#ifndef _XBOX
pp.Windowed=TRUE;
#endif
HRESULT hr=api->CreateDevice(0,D3DDEVTYPE_HAL,window,D3DCREATE_HARDWARE_VERTEXPROCESSING,&pp,&dev);if(FAILED(hr))return false;
D3DVERTEXELEMENT9 elems[]={{0,0,D3DDECLTYPE_FLOAT3,D3DDECLMETHOD_DEFAULT,D3DDECLUSAGE_POSITION,0},{0,12,D3DDECLTYPE_FLOAT4,D3DDECLMETHOD_DEFAULT,D3DDECLUSAGE_COLOR,0},D3DDECL_END()};if(FAILED(dev->CreateVertexDeclaration(elems,&decl)))return false;ID3DXBuffer* code=0;if(!shader(vert,"vs_2_0",&code))return false;hr=dev->CreateVertexShader((const DWORD*)code->GetBufferPointer(),&vs);code->Release();if(FAILED(hr))return false;if(!shader(pixel,"ps_2_0",&code))return false;hr=dev->CreatePixelShader((const DWORD*)code->GetBufferPointer(),&ps);code->Release();return SUCCEEDED(hr);}
static void releaseGraphics(){if(ps)ps->Release();if(vs)vs->Release();if(decl)decl->Release();if(dev)dev->Release();if(api)api->Release();}
static void frame(Game& g,Draw& d){d.v.clear();g.render(d);dev->Clear(0,0,D3DCLEAR_TARGET,D3DCOLOR_XRGB(5,7,20),1,0);if(FAILED(dev->BeginScene()))return;dev->SetRenderState(D3DRS_ZENABLE,FALSE);dev->SetRenderState(D3DRS_CULLMODE,D3DCULL_NONE);dev->SetRenderState(D3DRS_ALPHABLENDENABLE,TRUE);dev->SetRenderState(D3DRS_SRCBLEND,D3DBLEND_SRCALPHA);dev->SetRenderState(D3DRS_DESTBLEND,D3DBLEND_INVSRCALPHA);dev->SetVertexDeclaration(decl);dev->SetVertexShader(vs);dev->SetPixelShader(ps);for(size_t i=0;i<d.v.size();){UINT n=(UINT)(d.v.size()-i);if(n>6000)n=6000;dev->DrawPrimitiveUP(D3DPT_TRIANGLELIST,n/3,&d.v[i],sizeof(Vertex));i+=n;}dev->EndScene();dev->Present(0,0,0,0);}
static V stick(SHORT x,SHORT y){V v(x/32768.f,-y/32768.f);float l=len(v);return l<.19f?V():unit(v)*clamp((l-.19f)/.81f,0,1);}
static Input readInput(){Input in;XINPUT_STATE st;ZeroMemory(&st,sizeof(st));if(XInputGetState(0,&st)==ERROR_SUCCESS){XINPUT_GAMEPAD& p=st.Gamepad;in.move=stick(p.sThumbLX,p.sThumbLY);in.aim=stick(p.sThumbRX,p.sThumbRY);in.start=(p.wButtons&XINPUT_GAMEPAD_START)!=0;in.dash=(p.wButtons&XINPUT_GAMEPAD_A)!=0;in.bomb=(p.wButtons&XINPUT_GAMEPAD_B)!=0;in.visual=(p.wButtons&XINPUT_GAMEPAD_X)!=0;in.mute=(p.wButtons&XINPUT_GAMEPAD_Y)!=0;in.up=(p.wButtons&XINPUT_GAMEPAD_DPAD_UP)!=0;in.down=(p.wButtons&XINPUT_GAMEPAD_DPAD_DOWN)!=0;in.left=(p.wButtons&XINPUT_GAMEPAD_DPAD_LEFT)!=0;in.right=(p.wButtons&XINPUT_GAMEPAD_DPAD_RIGHT)!=0;in.back=(p.wButtons&XINPUT_GAMEPAD_BACK)!=0;in.track=(p.wButtons&XINPUT_GAMEPAD_RIGHT_SHOULDER)!=0;in.hud=(p.wButtons&XINPUT_GAMEPAD_LEFT_SHOULDER)!=0;}
#ifndef _XBOX
#define KEY(k) ((GetAsyncKeyState(k)&0x8000)!=0)
V m((KEY('D')?1.f:0)-(KEY('A')?1.f:0),(KEY('S')?1.f:0)-(KEY('W')?1.f:0));V a((KEY(VK_RIGHT)?1.f:0)-(KEY(VK_LEFT)?1.f:0),(KEY(VK_DOWN)?1.f:0)-(KEY(VK_UP)?1.f:0));if(len(m)>0)in.move=unit(m);if(len(a)>0)in.aim=unit(a);in.start=in.start||KEY(VK_RETURN);in.dash=in.dash||KEY(VK_SHIFT);in.bomb=in.bomb||KEY(VK_SPACE);in.visual=in.visual||KEY('X');in.mute=in.mute||KEY('Y');in.up=in.up||KEY(VK_UP);in.down=in.down||KEY(VK_DOWN);in.left=in.left||KEY(VK_LEFT);in.right=in.right||KEY(VK_RIGHT);in.back=in.back||KEY(VK_ESCAPE);in.track=in.track||KEY('T');in.hud=in.hud||KEY('H');if(KEY(VK_F12))running=false;
#undef KEY
#endif
return in;}
// Ten procedural electronic loops, optional external PCM, and event chimes.
struct Audio {
 IXAudio2* xa; IXAudio2MasteringVoice* master; IXAudio2SourceVoice* music; IXAudio2SourceVoice* fx;
 std::vector<short> samples,chimes[7]; int current,lastEvent; bool external; WAVEFORMATEX fmt;
 Audio():xa(0),master(0),music(0),fx(0),current(-1),lastEvent(-1),external(false){}
 bool submit(IXAudio2SourceVoice* v,const std::vector<short>& data,bool loop){
  if(!v||data.empty())return false; XAUDIO2_BUFFER b;ZeroMemory(&b,sizeof(b));b.AudioBytes=(UINT32)(data.size()*sizeof(short));b.pAudioData=(const BYTE*)&data[0];b.LoopCount=loop?XAUDIO2_LOOP_INFINITE:0;return SUCCEEDED(v->SubmitSourceBuffer(&b));
 }
 void compose(int id){
  const int bpm[]={132,148,140,145,136,146,142,138,144,134};const float beat=60.f/bpm[id];int count=(int)(128*beat*22050);samples.resize(count);
  const int bass[3][16]={{33,33,36,33,40,38,36,31,33,33,36,33,43,40,38,36},{38,38,38,41,38,38,45,41,36,36,43,36,34,34,41,36},{36,36,43,36,39,39,46,39,41,41,48,41,43,43,46,43}};
  const int arp[3][16]={{69,72,76,79,67,72,74,76,65,69,72,76,67,71,74,79},{74,77,81,86,74,81,77,84,72,75,79,84,70,74,77,82},{72,75,79,84,75,79,82,87,77,80,84,89,79,82,86,91}};
  unsigned noise=237u+id*131u;
  for(int i=0;i<count;i++){float t=i/22050.f,b=t/beat,phase=b-floorf(b),six=b*4-floorf(b*4),eighth=b*2-floorf(b*2);int n=(int)(b*2)%16,k=(int)(b*4)%16;float f=440*powf(2.f,(bass[id%3][(n+id/3*2)%16]-69+(id/3)*2)/12.f),af=440*powf(2.f,(arp[id%3][(k+id/3*3)%16]-69+(id/3)*2)/12.f);float kick=(id==2?.36f:.52f)*expf(-phase*12)*sinf(2*PI*(48*phase*beat+3*(1-expf(-phase*14))));float bl=.22f*(sinf(2*PI*f*t)+.32f*sinf(4*PI*f*t))*expf(-eighth*3);float lead=.11f*(sinf(2*PI*af*t)+.25f*sinf(4*PI*af*t))*expf(-six*(id==2?2:4));noise=1664525u*noise+1013904223u;float hat=.08f*((noise>>16)/32768.f-1)*expf(-six*10);float fade=clamp(t/.012f,0,1)*clamp((count-i)/265.f,0,1);samples[i]=(short)(clamp((kick+bl+lead+hat)*fade,-.95f,.95f)*32767);}
 }
 bool init(){if(FAILED(XAudio2Create(&xa,0,XAUDIO2_DEFAULT_PROCESSOR)))return false;if(FAILED(xa->CreateMasteringVoice(&master)))return false;ZeroMemory(&fmt,sizeof(fmt));fmt.wFormatTag=WAVE_FORMAT_PCM;fmt.nChannels=1;fmt.nSamplesPerSec=22050;fmt.wBitsPerSample=16;fmt.nBlockAlign=2;fmt.nAvgBytesPerSec=44100;if(FAILED(xa->CreateSourceVoice(&music,&fmt)))return false;xa->CreateSourceVoice(&fx,&fmt);for(int k=1;k<7;k++){chimes[k].resize(11025);for(int i=0;i<11025;i++){float t=i/22050.f;float note=(k==6?660-220*(int)(t*6):440+110*(int)(t*6)+k*33);float e=clamp(t*80,0,1)*clamp((.5f-t)*12,0,1);chimes[k][i]=(short)(9000*e*sinf(2*PI*note*t));}}return true;}
 static unsigned le16(const unsigned char* b){return (unsigned)b[0]|((unsigned)b[1]<<8);}
 static unsigned le32(const unsigned char* b){return le16(b)|(le16(b+2)<<16);}
 bool loadTrack(int id){char path[80];
#ifdef _XBOX
  sprintf(path,"game:\\music\\track%02d.wav",id+1);
#else
  sprintf(path,"music/track%02d.wav",id+1);
#endif
  FILE* f=fopen(path,"rb");if(!f)return false;unsigned char h[16];bool valid=false,ok=false;
  if(fread(h,1,12,f)==12&&!memcmp(h,"RIFF",4)&&!memcmp(h+8,"WAVE",4)){
   while(fread(h,1,8,f)==8){unsigned size=le32(h+4);if(size>44100u*60u*20u)break;
    if(!memcmp(h,"fmt ",4)){if(size<16||fread(h,1,16,f)!=16)break;valid=le16(h)==1&&le16(h+2)==1&&le32(h+4)==22050&&le16(h+14)==16;if(fseek(f,(long)(size-16+(size&1)),SEEK_CUR))break;}
    else if(!memcmp(h,"data",4)){if(!valid||size<2||(size&1))break;samples.resize(size/2);unsigned char chunk[4096];unsigned pos=0;while(pos<size){unsigned n=size-pos;if(n>sizeof(chunk))n=sizeof(chunk);if(fread(chunk,1,n,f)!=n)break;for(unsigned i=0;i<n;i+=2)samples[(pos+i)/2]=(short)le16(chunk+i);pos+=n;}ok=pos==size;break;}
    else if(fseek(f,(long)(size+(size&1)),SEEK_CUR))break;
   }
  }fclose(f);if(!ok)samples.clear();return ok;
 }
 void update(Game& g){if(master){if(current==g.trackId&&music&&external){XAUDIO2_VOICE_STATE st;music->GetState(&st);if(st.BuffersQueued==0)g.trackId=(g.trackId+1)%TRACK_COUNT;}if(current!=g.trackId){if(music){music->DestroyVoice();music=0;}external=loadTrack(g.trackId);g.externalMusic=external;if(!external)compose(g.trackId);if(SUCCEEDED(xa->CreateSourceVoice(&music,&fmt))&&submit(music,samples,!external)){current=g.trackId;music->Start();}else {current=g.trackId;logmsg("Music source unavailable");}}if(music)music->SetVolume(g.muted?0:g.state==Game::PLAY?.55f:.26f);}if(fx){if(lastEvent!=g.eventSerial){if(g.notice!=Game::NONE&&g.mode!=Game::TRIP&&!g.muted){fx->Stop();fx->FlushSourceBuffers();submit(fx,chimes[g.notice],false);fx->Start();}lastEvent=g.eventSerial;}fx->SetVolume(g.muted?0:.55f);}}
 ~Audio(){if(fx)fx->DestroyVoice();if(music)music->DestroyVoice();if(master)master->DestroyVoice();if(xa)xa->Release();}
};
static void loop(){Game g;g.best=loadBest(g);int saved=g.best,savedLevel=g.unlocked,savedCleared=g.clearedCount();Draw d;d.v.reserve(100000);Audio audio;audio.init();LARGE_INTEGER freq,last,now;QueryPerformanceFrequency(&freq);QueryPerformanceCounter(&last);while(running){
#ifndef _XBOX
MSG msg;while(PeekMessage(&msg,0,0,0,PM_REMOVE)){if(msg.message==WM_QUIT)running=false;TranslateMessage(&msg);DispatchMessage(&msg);}if(!running)break;
#endif
QueryPerformanceCounter(&now);float dt=(float)((double)(now.QuadPart-last.QuadPart)/(double)freq.QuadPart);last=now;g.step(readInput(),dt);if(g.clearedCount()!=savedCleared||g.unlocked!=savedLevel||(g.best!=saved&&(g.state!=Game::PLAY||g.wave%5==0))){saveBest(g);saved=g.best;savedLevel=g.unlocked;savedCleared=g.clearedCount();}audio.update(g);frame(g,d);}if(g.best!=saved||g.unlocked!=savedLevel||g.clearedCount()!=savedCleared)saveBest(g);}
#ifdef _XBOX
void __cdecl main(){if(initGraphics(0))loop();else logmsg("Neon Klein: graphics initialization failed");releaseGraphics();}
#else
static LRESULT CALLBACK wndproc(HWND w,UINT m,WPARAM a,LPARAM b){if(m==WM_DESTROY){PostQuitMessage(0);return 0;}return DefWindowProc(w,m,a,b);}
int WINAPI WinMain(HINSTANCE inst,HINSTANCE,LPSTR,int show){CoInitializeEx(0,COINIT_MULTITHREADED);WNDCLASSA wc;ZeroMemory(&wc,sizeof(wc));wc.lpfnWndProc=wndproc;wc.hInstance=inst;wc.lpszClassName="NeonKlein";wc.hCursor=LoadCursor(0,IDC_ARROW);RegisterClassA(&wc);RECT r={0,0,1280,720};AdjustWindowRect(&r,WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX,FALSE);HWND w=CreateWindowA(wc.lpszClassName,"NEON KLEIN - Beyond the Spectrum",WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX,CW_USEDEFAULT,CW_USEDEFAULT,r.right-r.left,r.bottom-r.top,0,0,inst,0);ShowWindow(w,show);if(w&&initGraphics(w))loop();else MessageBoxA(w,"Direct3D initialization failed. Check DirectX June 2010 runtime.","Neon Klein",MB_OK);releaseGraphics();CoUninitialize();return 0;}
#endif
