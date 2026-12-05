#include "../src/game.h"
#include <cassert>
#include <limits>
using namespace nk;
static void ticks(Game& g,int n){Input in;for(int i=0;i<n;i++)g.step(in,.05f);}
static void checkDraw(Game& g){Draw d;g.render(d);assert(!d.v.empty()&&d.v.size()%3==0);for(unsigned i=0;i<d.v.size();i++){assert(d.v[i].x==d.v[i].x&&d.v[i].y==d.v[i].y);}}
int main(){
 Game g;Input in;in.start=true;g.step(in,.016f);assert(g.state==Game::PLAY);in.start=false;g.step(in,.016f);
 Enemy e;e.p=V(650,360);e.hp=1;e.type=0;e.t=0;e.fire=2.4f;g.enemies.push_back(e);g.hit(0);assert(g.score==100&&g.best==100);
 in.bomb=true;g.step(in,.016f);assert(g.bombs==2);in.start=true;g.step(in,.016f);assert(g.state==Game::PAUSE);in.start=false;g.step(in,.016f);in.start=true;g.step(in,.016f);assert(g.state==Game::PLAY);
 in.start=false;in.bomb=false;for(int i=0;i<36000;++i){in.move=V(cosf(i*.008f),sinf(i*.008f));g.step(in,1.f/60);if(g.state==Game::OVER)g.reset();assert(g.enemies.size()<=100&&g.shots.size()<=250&&g.particles.size()<=1200);if(i%600==0)checkDraw(g);}
 Game c;c.begin(Game::CAMPAIGN);for(int level=1;level<=100;level++){assert(c.wave==level&&c.state==Game::PLAY);c.remaining=0;c.enemies.clear();ticks(c,1);assert(c.notice==Game::LEVEL_COMPLETE);for(int i=0;i<65&&c.state==Game::PLAY&&c.wave==level;i++)ticks(c,1);}assert(c.state==Game::WIN&&c.wave==100&&c.unlocked==100&&c.notice==Game::PLAYER_WIN);checkDraw(c);ticks(c,160);checkDraw(c);
 Game t;t.best=765432;t.unlocked=17;t.selectedLevel=5;t.begin(Game::TRIP);for(int i=0;i<12000;i++){Input x;x.bomb=i%100==0;x.move=V(cosf(i*.006f),sinf(i*.006f));t.step(x,.05f);assert(t.state==Game::PLAY&&t.lives==3&&t.bombs==3&&t.unlocked==17&&t.best==765432&&t.wave==1&&t.notice==Game::NONE);}assert(t.score>0);checkDraw(t);
 Game o;o.begin(Game::CAMPAIGN);o.lives=1;o.invul=0;e.p=o.p;o.enemies.push_back(e);ticks(o,1);assert(o.state==Game::OVER&&o.notice==Game::GAME_OVER);checkDraw(o);Input retry;retry.dash=true;o.step(retry,.016f);assert(o.state==Game::PLAY&&o.lives==3);
 Game r;r.unlocked=8;r.selectedLevel=8;r.begin(Game::CAMPAIGN);assert(r.wave==8&&!r.ranked);r.enemies.push_back(e);r.hit(0);assert(r.score>0&&r.best==0);
 Game m;m.unlocked=3;Input right;right.right=true;m.step(right,.016f);assert(m.selectedLevel==2);m.step(right,.016f);assert(m.selectedLevel==2);ticks(m,1);m.step(right,.016f);assert(m.selectedLevel==3);checkDraw(m);
 assert(c.clearedCount()==100);assert(t.clearedCount()==0);
 Game b;b.begin(Game::BOSS_RUSH);for(int k=1;k<=20;k++){assert(b.wave==5*k);b.addEnemy();assert(b.enemies.size()==1&&b.enemies[0].type==COMMON_COUNT+k-1);b.bossAttack(b.enemies[0]);assert(!b.hazards.empty()&&b.hazards.size()<=90);checkDraw(b);b.enemies.clear();b.remaining=0;ticks(b,65);}assert(b.state==Game::WIN&&b.unlocked==1&&b.clearedCount()==0&&b.best==0);
 Game a;a.begin(Game::TRIP);bool seen[COMMON_COUNT]={false};for(int k=0;k<1000;k++){a.addEnemy();seen[a.enemies[0].type]=true;a.enemies.clear();}for(int k=0;k<COMMON_COUNT;k++)assert(seen[k]);for(int k=0;k<TRACK_COUNT;k++){Input z;z.track=true;a.step(z,.016f);assert(a.trackId==(k+1)%TRACK_COUNT);ticks(a,1);}
 puts("PASS: 20 boss rush stages and hazard patterns, all 30 common variants, 10 music slots, 100 completion badges, isolation of boss rush and trip.");
 puts("PASS: 36000 arcade ticks; 100 forced wave completions; victory and credits; 12000 Trip ticks with score/progress isolation; defeat/retry; checkpoint selection; geometry.");
}
