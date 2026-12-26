#ifndef NEON_GAME_H
#define NEON_GAME_H
#include <vector>
#include <cmath>
#include <cstdio>
namespace nk {
const int TRACK_COUNT=10, COMMON_COUNT=48, BOSS_COUNT=20, CAMPAIGN_LEVELS=500, BOSS_RUSH_LEVELS=100;
const unsigned ENEMY_CAP=120, TRIP_CAP=48;
const float W=1280.f,H=720.f, PI=3.14159265358979f;
struct V {float x,y; V(float a=0,float b=0):x(a),y(b){} V operator+(V b)const{return V(x+b.x,y+b.y);} V operator-(V b)const{return V(x-b.x,y-b.y);} V operator*(float s)const{return V(x*s,y*s);} };
inline float len(V a){return sqrtf(a.x*a.x+a.y*a.y);} inline V unit(V a){float l=len(a);return l>.001f?a*(1/l):V();} inline float clamp(float x,float a,float b){return x<a?a:x>b?b:x;}
struct C {float r,g,b,a; C(float R=1,float G=1,float B=1,float A=1):r(R),g(G),b(B),a(A){} };
inline C hue(float h,float a=1){return C(.5f+.5f*sinf(h),.5f+.5f*sinf(h+2.0944f),.5f+.5f*sinf(h+4.18879f),a);}
struct Vertex {float x,y,z,r,g,b,a; Vertex(V p,C c):x(p.x/W*2-1),y(1-p.y/H*2),z(0),r(c.r),g(c.g),b(c.b),a(c.a){} };
struct Draw {std::vector<Vertex> v; void tri(V a,V b,V c,C col){v.push_back(Vertex(a,col));v.push_back(Vertex(b,col));v.push_back(Vertex(c,col));} void gradient(V a,V b,V c,C ca,C cb,C cc){v.push_back(Vertex(a,ca));v.push_back(Vertex(b,cb));v.push_back(Vertex(c,cc));} void line(V a,V b,float t,C c){V d=unit(b-a);V n(-d.y*t*.5f,d.x*t*.5f);tri(a+n,b+n,b-n,c);tri(a+n,b-n,a-n,c);} void glow(V a,V b,C c,float t=2){line(a,b,t+9,C(c.r,c.g,c.b,c.a*.08f));line(a,b,t+4,C(c.r,c.g,c.b,c.a*.18f));line(a,b,t,c);} void poly(V p,float r,int n,float angle,C c,float t=2){for(int i=0;i<n;i++){float a=angle+2*PI*i/n,b=angle+2*PI*(i+1)/n;glow(p+V(cosf(a),sinf(a))*r,p+V(cosf(b),sinf(b))*r,c,t);}} void rect(float x,float y,float w,float h,C c){tri(V(x,y),V(x+w,y),V(x+w,y+h),c);tri(V(x,y),V(x+w,y+h),V(x,y+h),c);} void text(float x,float y,float size,const char* s,C c);};
struct Input {V move,aim; bool start,bomb,dash,visual,mute,up,down,left,right,back,track,hud,aimToggle,shoot; Input():start(false),bomb(false),dash(false),visual(false),mute(false),up(false),down(false),left(false),right(false),back(false),track(false),hud(false),aimToggle(false),shoot(false){} };
struct Enemy {V p; int type,hp,maxhp; float t,fire,flash; Enemy():type(0),hp(1),maxhp(1),t(0),fire(0),flash(0){} }; struct Shot {V p,v;float life;}; struct Particle {V p,v;float life,maxlife;C c;}; struct Gem{V p;float life;}; struct Ring {V p; C c; float age,duration,radius;}; struct Trail {V p;float age;};
inline int trackBpm(int id){const int bpm[]={132,148,140,145,136,146,142,138,144,134};return bpm[(id>=0&&id<TRACK_COUNT)?id:0];}
enum Voice { V_WELCOME,V_KLEIN,V_START,V_LEVELUP,V_COMPLETE,V_OVER,V_WIN,V_VICTORY,V_JOURNEY,V_SHIELD,V_POWER,V_LIFE,V_BOSS,V_PAUSE,V_RESUME,V_RECORD,V_FINAL,V_MISSION,V_THANKS,V_LOLITA,V_THREE,V_TWO,V_ONE,V_GO,VOICE_COUNT };
struct SoundEvent {int kind;float pan; SoundEvent(int k,float p):kind(k),pan(p){} };
struct Game {enum State{MENU,PLAY,PAUSE,OVER,WIN}; enum Mode{CAMPAIGN,TRIP,SURVIVAL,BOSS_RUSH,ZEN,JUKEBOX}; enum Notice{NONE,LEVEL_START,LEVEL_UP,LEVEL_COMPLETE,BOSS_INCOMING,PLAYER_WIN,GAME_OVER}; State state; Mode mode; Notice notice; int menu,unlocked,selectedLevel,trackId,eventSerial,shipStyle,scene; float low,mid,high; bool audioReactive; bool peaceful()const{return mode==ZEN||mode==JUKEBOX;} int medals()const; void analyzePCM(const short* data, unsigned count, unsigned pos, bool loop); float noticeTime,intermission,tripTime,endingTime; bool hideHud,ranked,externalMusic; bool autoAim,autoFire,recordAnnounced; bool cleared[CAMPAIGN_LEVELS]; int clearedCount()const; V p,velocity; float thrust,recoil,shieldFlash,rumble; std::vector<SoundEvent> sounds; void sound(int,V); int score,best,wave,kills,combo,lives,bombs,remaining,weapon; float time,stage,spawn,fire,chain,invul,dashTime,beat; bool reduced,muted; unsigned rng; std::vector<Enemy> enemies;std::vector<Shot> shots, hazards;std::vector<Particle> particles;std::vector<Gem> gems;std::vector<Ring> rings;std::vector<Trail> trail;float trailTimer,shake,heading,bank,countdown; int countMark; std::vector<int> voiceEvents; void voice(int);void ring(V,C,float,float); Input prev; Game(); void reset();void announce(Notice,float);void begin(Mode);void nextWave();void step(const Input&,float);void render(Draw&)const;void burst(V,C,int);void hit(unsigned);void updateRecord();bool finale()const{return mode==CAMPAIGN&&wave==CAMPAIGN_LEVELS;}void addEnemy();void bossAttack(Enemy&);float random();};
bool writeProgress(FILE*,const Game&); int readProgress(FILE*,Game&);
}
#endif
