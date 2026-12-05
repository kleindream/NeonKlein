#ifndef NEON_GAME_H
#define NEON_GAME_H
#include <vector>
#include <cmath>
#include <cstdio>
namespace nk {
const int TRACK_COUNT=10, COMMON_COUNT=30, BOSS_COUNT=20;
const float W=1280.f,H=720.f, PI=3.14159265358979f;
struct V {float x,y; V(float a=0,float b=0):x(a),y(b){} V operator+(V b)const{return V(x+b.x,y+b.y);} V operator-(V b)const{return V(x-b.x,y-b.y);} V operator*(float s)const{return V(x*s,y*s);} };
inline float len(V a){return sqrtf(a.x*a.x+a.y*a.y);} inline V unit(V a){float l=len(a);return l>.001f?a*(1/l):V();} inline float clamp(float x,float a,float b){return x<a?a:x>b?b:x;}
struct C {float r,g,b,a; C(float R=1,float G=1,float B=1,float A=1):r(R),g(G),b(B),a(A){} };
inline C hue(float h,float a=1){return C(.5f+.5f*sinf(h),.5f+.5f*sinf(h+2.0944f),.5f+.5f*sinf(h+4.18879f),a);}
struct Vertex {float x,y,z,r,g,b,a; Vertex(V p,C c):x(p.x/W*2-1),y(1-p.y/H*2),z(0),r(c.r),g(c.g),b(c.b),a(c.a){} };
struct Draw {std::vector<Vertex> v; void tri(V a,V b,V c,C col){v.push_back(Vertex(a,col));v.push_back(Vertex(b,col));v.push_back(Vertex(c,col));} void line(V a,V b,float t,C c){V d=unit(b-a);V n(-d.y*t*.5f,d.x*t*.5f);tri(a+n,b+n,b-n,c);tri(a+n,b-n,a-n,c);} void glow(V a,V b,C c,float t=2){line(a,b,t+9,C(c.r,c.g,c.b,c.a*.08f));line(a,b,t+4,C(c.r,c.g,c.b,c.a*.18f));line(a,b,t,c);} void poly(V p,float r,int n,float angle,C c,float t=2){for(int i=0;i<n;i++){float a=angle+2*PI*i/n,b=angle+2*PI*(i+1)/n;glow(p+V(cosf(a),sinf(a))*r,p+V(cosf(b),sinf(b))*r,c,t);}} void rect(float x,float y,float w,float h,C c){tri(V(x,y),V(x+w,y),V(x+w,y+h),c);tri(V(x,y),V(x+w,y+h),V(x,y+h),c);} void text(float x,float y,float size,const char* s,C c);};
struct Input {V move,aim; bool start,bomb,dash,visual,mute,up,down,left,right,back,track,hud; Input():start(false),bomb(false),dash(false),visual(false),mute(false),up(false),down(false),left(false),right(false),back(false),track(false),hud(false){} };
struct Enemy {V p; int type,hp; float t,fire;}; struct Shot {V p,v;float life;}; struct Particle {V p,v;float life,maxlife;C c;}; struct Gem{V p;float life;};
struct Game {enum State{MENU,PLAY,PAUSE,OVER,WIN}; enum Mode{CAMPAIGN,TRIP,SURVIVAL,BOSS_RUSH}; enum Notice{NONE,LEVEL_START,LEVEL_UP,LEVEL_COMPLETE,BOSS_INCOMING,PLAYER_WIN,GAME_OVER}; State state; Mode mode; Notice notice; int menu,unlocked,selectedLevel,trackId,eventSerial; float noticeTime,intermission,tripTime,endingTime; bool hideHud,ranked,externalMusic; bool cleared[100]; int clearedCount()const; V p; int score,best,wave,kills,combo,lives,bombs,remaining,weapon; float time,stage,spawn,fire,chain,invul,dashTime,beat; bool reduced,muted,autoAim; unsigned rng; std::vector<Enemy> enemies;std::vector<Shot> shots, hazards;std::vector<Particle> particles;std::vector<Gem> gems; Input prev; Game(); void reset();void announce(Notice,float);void begin(Mode);void nextWave();void step(const Input&,float);void render(Draw&)const;void burst(V,C,int);void hit(unsigned);void addEnemy();void bossAttack(Enemy&);float random();};
}
#endif
