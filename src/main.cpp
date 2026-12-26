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
static void saveBest(const Game& g){FILE* f=fopen(savePath,"w");if(f){writeProgress(f,g);fclose(f);}}
static int loadBest(Game& g){FILE* f=fopen(savePath,"r");if(!f)return 0;int n=readProgress(f,g);fclose(f);return n;}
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
static Input readInput(){Input in;XINPUT_STATE st;ZeroMemory(&st,sizeof(st));if(XInputGetState(0,&st)==ERROR_SUCCESS){XINPUT_GAMEPAD& p=st.Gamepad;in.move=stick(p.sThumbLX,p.sThumbLY);in.aim=stick(p.sThumbRX,p.sThumbRY);in.start=(p.wButtons&XINPUT_GAMEPAD_START)!=0;in.dash=(p.wButtons&XINPUT_GAMEPAD_A)!=0;in.bomb=(p.wButtons&XINPUT_GAMEPAD_B)!=0;in.visual=(p.wButtons&XINPUT_GAMEPAD_X)!=0;in.mute=(p.wButtons&XINPUT_GAMEPAD_Y)!=0;in.up=(p.wButtons&XINPUT_GAMEPAD_DPAD_UP)!=0;in.down=(p.wButtons&XINPUT_GAMEPAD_DPAD_DOWN)!=0;in.left=(p.wButtons&XINPUT_GAMEPAD_DPAD_LEFT)!=0;in.right=(p.wButtons&XINPUT_GAMEPAD_DPAD_RIGHT)!=0;in.back=(p.wButtons&XINPUT_GAMEPAD_BACK)!=0;in.track=(p.wButtons&XINPUT_GAMEPAD_RIGHT_SHOULDER)!=0;in.hud=(p.wButtons&XINPUT_GAMEPAD_LEFT_SHOULDER)!=0;in.aimToggle=p.bLeftTrigger>64;in.shoot=p.bRightTrigger>64;}
#ifndef _XBOX
#define KEY(k) ((GetAsyncKeyState(k)&0x8000)!=0)
V m((KEY('D')?1.f:0)-(KEY('A')?1.f:0),(KEY('S')?1.f:0)-(KEY('W')?1.f:0));V a((KEY(VK_RIGHT)?1.f:0)-(KEY(VK_LEFT)?1.f:0),(KEY(VK_DOWN)?1.f:0)-(KEY(VK_UP)?1.f:0));if(len(m)>0)in.move=unit(m);if(len(a)>0)in.aim=unit(a);in.start=in.start||KEY(VK_RETURN);in.dash=in.dash||KEY(VK_SHIFT);in.bomb=in.bomb||KEY(VK_SPACE);in.visual=in.visual||KEY('X');in.mute=in.mute||KEY('Y');in.up=in.up||KEY(VK_UP);in.down=in.down||KEY(VK_DOWN);in.left=in.left||KEY(VK_LEFT);in.right=in.right||KEY(VK_RIGHT);in.back=in.back||KEY(VK_ESCAPE);in.track=in.track||KEY('T');in.hud=in.hud||KEY('H');in.aimToggle=in.aimToggle||KEY(VK_F1);in.shoot=in.shoot||KEY(VK_F2)||KEY(VK_CONTROL);if(KEY(VK_F12))running=false;
#undef KEY
#endif
return in;}
// Ten procedural electronic loops, optional external PCM, and event chimes.
struct Audio {
 IXAudio2* xa; IXAudio2MasteringVoice* master; IXAudio2SourceVoice* music; IXAudio2SourceVoice* fx; IXAudio2SourceVoice* sfx[4]; std::vector<short> effects[4][5];
 std::vector<short> samples,voices[VOICE_COUNT]; int current; bool external; WAVEFORMATEX fmt; Game::State lastState;
 Audio():xa(0),master(0),music(0),fx(0),current(-1),external(false),lastState(Game::MENU){for(int i=0;i<4;i++)sfx[i]=0;}
 bool submit(IXAudio2SourceVoice* v,const std::vector<short>& data,bool loop){
  if(!v||data.empty())return false; XAUDIO2_BUFFER b;ZeroMemory(&b,sizeof(b));b.AudioBytes=(UINT32)(data.size()*sizeof(short));b.pAudioData=(const BYTE*)&data[0];b.LoopCount=loop?XAUDIO2_LOOP_INFINITE:0;return SUCCEEDED(v->SubmitSourceBuffer(&b));
 }
 void compose(int id){
  const float beat=60.f/trackBpm(id);int count=(int)(128*beat*22050);samples.resize(count);
  const int bass[3][16]={{33,33,36,33,40,38,36,31,33,33,36,33,43,40,38,36},{38,38,38,41,38,38,45,41,36,36,43,36,34,34,41,36},{36,36,43,36,39,39,46,39,41,41,48,41,43,43,46,43}};
  const int arp[3][16]={{69,72,76,79,67,72,74,76,65,69,72,76,67,71,74,79},{74,77,81,86,74,81,77,84,72,75,79,84,70,74,77,82},{72,75,79,84,75,79,82,87,77,80,84,89,79,82,86,91}};
  unsigned noise=237u+id*131u;
  for(int i=0;i<count;i++){float t=i/22050.f,b=t/beat,phase=b-floorf(b),six=b*4-floorf(b*4),eighth=b*2-floorf(b*2);int n=(int)(b*2)%16,k=(int)(b*4)%16;float f=440*powf(2.f,(bass[id%3][(n+id/3*2)%16]-69+(id/3)*2)/12.f),af=440*powf(2.f,(arp[id%3][(k+id/3*3)%16]-69+(id/3)*2)/12.f);float kick=(id==2?.36f:.52f)*expf(-phase*12)*sinf(2*PI*(48*phase*beat+3*(1-expf(-phase*14))));float bl=.22f*(sinf(2*PI*f*t)+.32f*sinf(4*PI*f*t))*expf(-eighth*3);float lead=.11f*(sinf(2*PI*af*t)+.25f*sinf(4*PI*af*t))*expf(-six*(id==2?2:4));noise=1664525u*noise+1013904223u;float hat=.08f*((noise>>16)/32768.f-1)*expf(-six*10);float fade=clamp(t/.012f,0,1)*clamp((count-i)/265.f,0,1);samples[i]=(short)(clamp((kick+bl+lead+hat)*fade,-.95f,.95f)*32767);}
 }
 void initEffects(){WAVEFORMATEX f;ZeroMemory(&f,sizeof(f));f.wFormatTag=WAVE_FORMAT_PCM;f.nChannels=2;f.nSamplesPerSec=22050;f.wBitsPerSample=16;f.nBlockAlign=4;f.nAvgBytesPerSec=88200;for(int k=0;k<4;k++){int n=(int)(22050*(k==0?.085f:k==1?.19f:k==2?.50f:.30f));unsigned rng=234u+k;for(int i=0;i<n;i++){float t=i/22050.f,u=i/(float)n;rng=1664525u*rng+1013904223u;float noise=(rng>>16)/32768.f-1;float wave=k==0?sinf(2*PI*(1150*t-3600*t*t))*.35f:k==3?sinf(2*PI*(220*t+280*t*t))*.4f:noise*.38f+sinf(2*PI*(75*t+3*(1-expf(-t*16))))*.26f;float env=clamp(t/.004f,0,1)*(1-u)*(1-u);for(int b=0;b<5;b++){float pan=(b-2)*.5f;effects[k][b].push_back((short)(wave*env*sqrtf((1-pan)*.5f)*19000));effects[k][b].push_back((short)(wave*env*sqrtf((1+pan)*.5f)*19000));}}}for(int i=0;i<4;i++)if(SUCCEEDED(xa->CreateSourceVoice(&sfx[i],&f))){sfx[i]->SetVolume(.55f);sfx[i]->Start();}}
 void playEffects(const Game& g){if(g.muted||g.state!=Game::PLAY){for(int i=0;i<4;i++)if(sfx[i]){sfx[i]->Stop();sfx[i]->FlushSourceBuffers();sfx[i]->Start();}return;}for(unsigned j=0;j<g.sounds.size();j++){int k=g.sounds[j].kind,b=(int)(clamp(g.sounds[j].pan,-1,1)*2+2.5f);if(k<0||k>3)continue;for(int i=0;i<4;i++)if(sfx[i]){XAUDIO2_VOICE_STATE st;sfx[i]->GetState(&st);if(st.BuffersQueued==0){submit(sfx[i],effects[k][b],false);break;}}}}
 bool init(){if(FAILED(XAudio2Create(&xa,0,XAUDIO2_DEFAULT_PROCESSOR)))return false;if(FAILED(xa->CreateMasteringVoice(&master)))return false;ZeroMemory(&fmt,sizeof(fmt));fmt.wFormatTag=WAVE_FORMAT_PCM;fmt.nChannels=1;fmt.nSamplesPerSec=22050;fmt.wBitsPerSample=16;fmt.nBlockAlign=2;fmt.nAvgBytesPerSec=44100;if(FAILED(xa->CreateSourceVoice(&music,&fmt)))return false;WAVEFORMATEX vf=fmt;vf.nSamplesPerSec=44100;vf.nAvgBytesPerSec=88200;xa->CreateSourceVoice(&fx,&vf);initEffects();
 const char* names[VOICE_COUNT]={"welcome","klein_dream","start","level_up","level_complete","game_over","win","victory","journey_mode","shield","power_up","extra_life","boss","pause","resume","new_record","final_level","mission_complete","thank_you","lolita","three","two","one","go"};
 for(int k=0;k<VOICE_COUNT;k++){char path[96];
#ifdef _XBOX
 sprintf(path,"game:\\voice\\%s.wav",names[k]);
#else
 sprintf(path,"voice/%s.wav",names[k]);
#endif
 if(!loadPCM(path,voices[k],44100))logmsg(path);
 }if(fx){submit(fx,voices[V_KLEIN],false);submit(fx,voices[V_WELCOME],false);submit(fx,voices[V_LOLITA],false);fx->Start();}return true;}
 static unsigned le16(const unsigned char* b){return (unsigned)b[0]|((unsigned)b[1]<<8);}
 static unsigned le32(const unsigned char* b){return le16(b)|(le16(b+2)<<16);}
 bool loadTrack(int id){char path[80];
#ifdef _XBOX
  sprintf(path,"game:\\music\\track%02d.wav",id+1);
#else
  sprintf(path,"music/track%02d.wav",id+1);
#endif
  return loadPCM(path,samples);
 }
 bool loadPCM(const char* path,std::vector<short>& samples,unsigned rate=22050){
  FILE* f=fopen(path,"rb");if(!f)return false;unsigned char h[16];bool valid=false,ok=false;
  if(fread(h,1,12,f)==12&&!memcmp(h,"RIFF",4)&&!memcmp(h+8,"WAVE",4)){
   while(fread(h,1,8,f)==8){unsigned size=le32(h+4);if(size>44100u*60u*20u)break;
    if(!memcmp(h,"fmt ",4)){if(size<16||fread(h,1,16,f)!=16)break;valid=le16(h)==1&&le16(h+2)==1&&le32(h+4)==rate&&le16(h+14)==16;if(fseek(f,(long)(size-16+(size&1)),SEEK_CUR))break;}
    else if(!memcmp(h,"data",4)){if(!valid||size<2||(size&1))break;samples.resize(size/2);unsigned char chunk[4096];unsigned pos=0;while(pos<size){unsigned n=size-pos;if(n>sizeof(chunk))n=sizeof(chunk);if(fread(chunk,1,n,f)!=n)break;for(unsigned i=0;i<n;i+=2)samples[(pos+i)/2]=(short)le16(chunk+i);pos+=n;}ok=pos==size;break;}
    else if(fseek(f,(long)(size+(size&1)),SEEK_CUR))break;
   }
  }fclose(f);if(!ok)samples.clear();return ok;
 }
 void analyze(Game& g, UINT64 played){
  if(samples.empty()){g.audioReactive=false;return;}
  if(external&&played>=samples.size()){g.audioReactive=false;return;}
  g.analyzePCM(&samples[0],(unsigned)samples.size(),(unsigned)(played%samples.size()),!external);
 }
 void update(Game& g){if(master){if(current==g.trackId&&music&&external){XAUDIO2_VOICE_STATE st;music->GetState(&st);if(st.BuffersQueued==0)g.trackId=(g.trackId+1)%TRACK_COUNT;}if(current!=g.trackId){g.low=g.mid=g.high=0;g.audioReactive=false;g.beat=0;if(music){music->DestroyVoice();music=0;}external=loadTrack(g.trackId);g.externalMusic=external;if(!external)compose(g.trackId);if(SUCCEEDED(xa->CreateSourceVoice(&music,&fmt))&&submit(music,samples,!external)){current=g.trackId;music->Start();}else {current=g.trackId;logmsg("Music source unavailable");}}if(music){XAUDIO2_VOICE_STATE st;music->GetState(&st);g.beat=(float)((double)st.SamplesPlayed*trackBpm(g.trackId)/(22050.0*60.0));analyze(g,st.SamplesPlayed);music->SetVolume(g.muted?0:g.state==Game::PLAY?.55f:.26f);}}if(fx){if(g.muted||g.state!=lastState){fx->Stop();fx->FlushSourceBuffers();fx->Start();}XAUDIO2_VOICE_STATE st;fx->GetState(&st);if(!g.muted){for(unsigned i=0;i<g.voiceEvents.size()&&st.BuffersQueued<6;i++){int id=g.voiceEvents[i];if(id>=0&&id<VOICE_COUNT&&submit(fx,voices[id],false))++st.BuffersQueued;}}fx->SetVolume(g.muted?0:.85f);if(music&&st.BuffersQueued&&!g.muted)music->SetVolume(.30f);}playEffects(g);g.voiceEvents.clear();lastState=g.state;}

 ~Audio(){for(int i=0;i<4;i++)if(sfx[i])sfx[i]->DestroyVoice();if(fx)fx->DestroyVoice();if(music)music->DestroyVoice();if(master)master->DestroyVoice();if(xa)xa->Release();}
};
static void vibration(float strength){static WORD previous=0;WORD level=(WORD)(clamp(strength,0,1)*34000);if(level==previous)return;XINPUT_VIBRATION v;ZeroMemory(&v,sizeof(v));v.wLeftMotorSpeed=level;v.wRightMotorSpeed=level/2;if(XInputSetState(0,&v)==ERROR_SUCCESS)previous=level;}
static void loop(){Game g;g.best=loadBest(g);int saved=g.best,savedLevel=g.unlocked,savedCleared=g.clearedCount(),savedStyle=g.shipStyle,savedScene=g.scene,savedWave=g.wave;bool savedReduced=g.reduced,savedAim=g.autoAim,savedFire=g.autoFire;Draw d;d.v.reserve(100000);Audio audio;audio.init();LARGE_INTEGER freq,last,now;QueryPerformanceFrequency(&freq);QueryPerformanceCounter(&last);while(running){
#ifndef _XBOX
MSG msg;while(PeekMessage(&msg,0,0,0,PM_REMOVE)){if(msg.message==WM_QUIT)running=false;TranslateMessage(&msg);DispatchMessage(&msg);}if(!running)break;
#endif
QueryPerformanceCounter(&now);float dt=(float)((double)(now.QuadPart-last.QuadPart)/(double)freq.QuadPart);last=now;g.step(readInput(),dt);if(g.shipStyle!=savedStyle||g.scene!=savedScene||g.reduced!=savedReduced||g.autoAim!=savedAim||g.autoFire!=savedFire||g.clearedCount()!=savedCleared||g.unlocked!=savedLevel||(g.best!=saved&&(g.state!=Game::PLAY||g.wave!=savedWave))){saveBest(g);saved=g.best;savedLevel=g.unlocked;savedCleared=g.clearedCount();savedStyle=g.shipStyle;savedScene=g.scene;savedReduced=g.reduced;savedAim=g.autoAim;savedFire=g.autoFire;}savedWave=g.wave;audio.update(g);vibration(g.state==Game::PLAY&&!g.reduced&&!g.peaceful()?g.rumble:0);frame(g,d);}vibration(0);if(g.best!=saved||g.unlocked!=savedLevel||g.clearedCount()!=savedCleared||g.autoAim!=savedAim||g.autoFire!=savedFire)saveBest(g);}
#ifdef _XBOX
void __cdecl main(){if(initGraphics(0))loop();else logmsg("Neon Klein: graphics initialization failed");releaseGraphics();}
#else
static LRESULT CALLBACK wndproc(HWND w,UINT m,WPARAM a,LPARAM b){if(m==WM_DESTROY){PostQuitMessage(0);return 0;}return DefWindowProc(w,m,a,b);}
int WINAPI WinMain(HINSTANCE inst,HINSTANCE,LPSTR,int show){CoInitializeEx(0,COINIT_MULTITHREADED);WNDCLASSA wc;ZeroMemory(&wc,sizeof(wc));wc.lpfnWndProc=wndproc;wc.hInstance=inst;wc.lpszClassName="NeonKlein";wc.hCursor=LoadCursor(0,IDC_ARROW);RegisterClassA(&wc);RECT r={0,0,1280,720};AdjustWindowRect(&r,WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX,FALSE);HWND w=CreateWindowA(wc.lpszClassName,"NEON KLEIN 1.0 - Cosmic Reality",WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX,CW_USEDEFAULT,CW_USEDEFAULT,r.right-r.left,r.bottom-r.top,0,0,inst,0);ShowWindow(w,show);if(w&&initGraphics(w))loop();else MessageBoxA(w,"Direct3D initialization failed. Check DirectX June 2010 runtime.","Neon Klein",MB_OK);releaseGraphics();CoUninitialize();return 0;}
#endif
