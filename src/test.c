// Deterministic adapter for checking the timer on other platforms.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef const char* str;
static int clockMs,pops,lastPop,plays,stores,lastTone;
static int divi(int a,int b){return a/b;}
static int storeData(void){stores++;return 1;}
static int monotonic(void){return clockMs;}
static int bootValue(void){return 0;}
static int setBoot(int x){return x;}
static void quitApp(void){}
static void hideApp(int x){(void)x;}
static void showApp(void){}
static void nativePopup(int x){lastPop=x;pops+=!!x;}
static void chime(int x){plays++;lastTone=x;}
static int lastPre,offset,song,loops;
static void stopSound(void){song=0;loops=0;}
static void startRing(void){plays++;loops=1;}
static void startTrack(int pre,int elapsed){lastPre=pre;offset=elapsed;song=1;}
#include "common.h"
static int checks;
#define T(expr) do{checks++;if(!(expr)){printf("FAIL %d %s\n",__LINE__,#expr);exit(1);}}while(0)
static void reset2(void){
 stopSound();
 memset(p,0,sizeof(p));clockMs=0;page=HOME;durMode=alerting=paused=preview=edited=0;lastPop=pops=plays=stores=0;
 initApp(2555*86400+9*3600,0);
}
static void reset(void){reset2();p[FIXED]=0;p[SYNC]=0;p[CAP]=1;schedule(0);}
static void enter(int value){
 act(NUMKEY+value/1000);act(NUMKEY+value/100%10);act(NUMKEY+value/10%10);act(NUMKEY+value%10);act(PUTTIME);
}
static void step(int n){clockMs+=n*1000;tick(now+n,clockMs);}
static void play(int n){for(int i=0;i<n;i++){for(int j=0;j<10;j++){clockMs+=100;tick(now+(j==9),clockMs);}}}
int main(void){
 reset();T(valid());T(p[WHEN]==now+3600);T(day()==2555);T(stores==1);
 act(TEST);T(preview && lastPop && plays);act(DEFER);T(!alerting && !lastPop && p[WHEN]==now+3600);
 step(3599);T(!alerting);step(1);T(alerting && !preview && pops==2);
 act(DEFER);T(!alerting && p[WHEN]==now+300);step(300);T(alerting);act(SKIP);T(p[WHEN]==now+3600);
 step(3600);T(alerting);step(60);T(!alerting && !lastPop && p[WHEN]==now+3600);
 act(HALF);T(muted());step(1799);T(!alerting);step(1);T(alerting && !muted());act(SKIP);
 act(TODAY);T(p[MUTE]==(day()+1)*86400);step(p[MUTE]-now);T(!muted() && p[WHEN]==day()*86400+8*3600);
 step(8*3600);T(alerting);act(FOREVER);step(24*3600);T(muted() && !alerting);act(RESUME);T(p[WHEN]==now+3600);
 reset();act(TOSET);act(QUIETKEY);act(SAVE);step(2*3600);T(p[WHEN]==day()*86400+14*3600);
 step(3*3600);T(alerting);act(TRAIN);T(!lastPop && page==SESSION && stage==0);
 play(3);T(stage==1 && remain==3000 && lastTone==1);play(3);T(stage==2 && remain==5000 && lastTone==2);
 play(2);act(BREAK);T(paused && rep==1 && freeze==3000);play(10);T(paused && remain==3000);
 act(BREAK);play(3);T(!paused && stage==2 && rep==1 && remain==3000);
 play(3);T(rep==2 && stage==1);play(40);T(sets()==1 && page==FINISH && count(day(),3)==48 && count(day(),2)==6);
 act(BACK);act(TRAIN);play(8);act(STOP);T(sets()==1 && page==HOME);
 act(TRAIN);play(51);T(sets()==2 && count(day(),3)==96);
 act(BACK);act(TRAIN);play(51);T(sets()==3 && p[WHEN]==(day()+1)*86400+8*3600);
 step(3600);T(!alerting);int oldday=day();step(p[WHEN]-now);T(sets()==0 && count(oldday,1)==3 && alerting);
 act(SKIP);act(RECORD);act(CLEAR);act(BACK);T(count(oldday,1)==3);act(CLEAR);act(ERASE);T(!count(oldday,1));
 reset();int t=now;act(TOSET);act(CHANGE+INTERVAL*2+1);T(p[INTERVAL]==61);act(BACK);T(p[INTERVAL]==60);
 act(TOSET);act(CHANGE+INTERVAL*2+1);step(3600);T(edited && alerting && p[INTERVAL]==61);
 act(SKIP);T(p[WHEN]==now+3600);act(SAVE);T(p[WHEN]==now+3660);
 act(TOSET);p[QSTART]=p[START];p[QEND]=p[END];p[QUIET]=1;act(SAVE);T(edited);act(BACK);T(!p[QUIET]);
 act(TOSET);p[START]=1320;p[END]=420;p[DAYS]=127;act(SAVE);T(windowOK(t+14*3600) && windowOK(t-4*3600) && !windowOK(t));
 act(TOSET);p[DAYS]=1;act(SAVE);T(((p[WHEN]/86400+2)%7)==0);T(windowOK(p[WHEN]));
 reset();step(4320);T(!alerting && p[WHEN]==now+3600);act(TRAIN);play(2);step(360);T(paused && !sets());step(601);T(page==HOME && !sets());
 act(EDIT);act(LITE);act(SAVE);T(totalTime()==24);act(TRAIN);play(27);T(page==FINISH && sets()==1 && count(day(),2)==4);
 reset();act(EDIT);p[REPS]=1;p[HOLD]=1;p[REST]=1;act(SAVE);act(TRAIN);play(5);T(sets()==1);act(BACK);
 act(SOUNDKEY);int prev=plays;act(TEST);T(plays==prev);act(SKIP);
 for(int i=0;i<7;i++){act(WEEK+i);}T(p[DAYS]!=0);
 for(int i=0;i<8;i++){stepOption(HOLD,-1);stepOption(REST,-1);stepOption(REPS,-1);}T(p[HOLD]==1 && p[REST]==1 && p[REPS]==1);
 for(int i=0;i<30;i++){stepOption(HOLD,1);stepOption(REST,1);stepOption(REPS,1);}T(p[HOLD]==10 && p[REST]==20 && p[REPS]==15);
 reset();act(TOSET);act(PRIV);act(SAVE);T(p[PRIVATE]);act(TOSET);act(PRIV);act(BACK);T(p[PRIVATE]);
 reset2();T(valid() && p[SYNC] && p[FIXED] && p[TIMES]==3 && p[WHEN]==now+1800);
 act(TOSET);act(ADDTIME);enter(9001);T(page==CLOCKEDIT && p[TIMES]==3);
 enter(930);T(page==CLOCKEDIT && p[TIMES]==3);
 enter(901);T(page==SETTINGS && p[TIMES]==4 && p[FIRSTTIME]==541);act(SAVE);
 T(page==HOME && p[WHEN]==now+60);
 step(59);T(!alerting);step(1);T(alerting && loops && !preview && !song);
 act(DEFER);T(!alerting && !loops && p[WHEN]==now+300);
 step(300);T(alerting && loops);act(SKIP);T(!loops && !alerting && p[WHEN]==day()*86400+570*60 && !sets());
 step(p[WHEN]-now);T(alerting);act(TRAIN);T(!alerting && !loops && song && offset==0 && lastPre==3000 && page==SESSION);
 play(3);T(beatMs==0 && stage==1 && remain==420 && rep==1);
 for(int i=0;i<57;i++){
  int at=beatAt[i];int end=at+beatLen[i];
  while(beatMs<at){int gap=lo(250,at-beatMs);clockMs+=gap;tick(now,clockMs);}
  T(beatMs==at && rep==i+1 && stage==(beatLen[i]>=1000?3:1));
  T(remain==beatLen[i] && !sets());
  while(beatMs<end){int gap=lo(250,end-beatMs);clockMs+=gap;tick(now,clockMs);}
  T(stage==2 && rep==i+1 && !sets() && remain==(i==56?55000:beatAt[i+1])-end);
 }
 T(beatMs==53000 && page==SESSION);play(2);T(page==FINISH && !song && sets()==1 && count(day(),2)==57 && count(day(),3)==55);
 act(BACK);T(p[WHEN]==day()*86400+870*60);
 act(TRAIN);play(41);T(stage==3 && beatMs==38000);act(BREAK);T(paused && !song);
 play(4);T(beatMs==38000);act(BREAK);T(song && offset==38000 && lastPre==3000);
 play(3);T(stage==3 && beatMs==38000);act(SOUNDKEY);T(!song);act(SOUNDKEY);T(song && offset==38000 && lastPre==0);
 act(STOP);T(sets()==1 && !song && page==HOME);
 reset2();act(TOSET);act(RINGKEY);act(SAVE);step(1800);T(alerting && !loops);
 act(TRAIN);T(song && page==SESSION && !loops);act(STOP);
 act(TOSET);act(PICK);act(DELTIME);T(p[TIMES]==2 && p[FIRSTTIME]==870);
 act(PICK);act(DELTIME);T(p[TIMES]==1 && p[FIRSTTIME]==1230);
 act(PICK);act(DELTIME);T(p[TIMES]==1);act(BACK);act(BACK);T(p[TIMES]==3 && p[FIRSTTIME]==570);
 act(TOSET);act(ADDTIME);enter(1212);act(ADDTIME);enter(1444);act(ADDTIME);enter(1414);T(p[TIMES]==6);act(ADDTIME);T(page==SETTINGS && p[TIMES]==6);
 act(SAVE);T(p[FIRSTTIME+2]==854 && p[FIRSTTIME+4]==884);
 reset2();act(TOSET);p[QUIET]=1;p[QSTART]=540;p[QEND]=1200;act(SAVE);T(p[WHEN]==day()*86400+1230*60);
 act(TOSET);p[QEND]=1300;act(SAVE);T(edited && page==SETTINGS);act(BACK);
 act(TOSET);p[DAYS]=1;act(SAVE);T((p[WHEN]/86400+2)%7==0 && p[WHEN]%86400==1230*60);
 reset2();act(TOSET);act(PICK);enter(0);act(SAVE);T(p[FIRSTTIME]==0 && p[WHEN]==day()*86400+870*60);
 step(p[WHEN]-now);T(alerting && loops);step(30);T(!alerting && !loops && p[WHEN]==day()*86400+1230*60);
 step(p[WHEN]-now);T(alerting);act(SKIP);T(p[WHEN]==(day()+1)*86400);step(p[WHEN]-now);T(alerting);
 act(SKIP);act(TODAY);step(p[MUTE]-now);T(!muted() && alerting);act(SKIP);
 reset2();p[CAP]=1;p[GOAL]=1;act(TRAIN);play(58);T(enough() && p[WHEN]==(day()+1)*86400+570*60);
 act(BACK);act(TOSET);act(CAPKEY);act(SAVE);T(!enough() && p[WHEN]==day()*86400+570*60);
 act(TOSET);act(PICK);enter(902);step(p[WHEN]-now);T(alerting && loops && edited);act(SKIP);act(BACK);T(p[FIRSTTIME]==570 && !edited);
 reset2();p[VER]=130;p[TIMES]=0;p[SYNC]=0;p[slot(day())]=day();p[slot(day())+1]=2;initApp(now,clockMs);T(p[VER]==231 && p[SYNC] && p[TIMES]==3 && sets()==2);
 // Free-duration controls, scheduling, interruption and migration.
 reset();act(TOSET);act(INTERVALEDIT);T(durMode==INTERVALEDIT && lastPop==2);
 act(NUMKEY+7);act(SECFIELD);act(NUMKEY+3);act(NUMKEY);act(DURAPPLY);T(!durMode && intervalSec()==450);
 act(DELAYEDIT);act(NUMKEY+1);act(NUMKEY+3);act(DURAPPLY);act(SAVE);T(p[WHEN]==now+450 && p[DELAYSEC]==780);
 step(449);T(!alerting);step(1);T(alerting && loops);act(CUSTOMDEFER);T(!loops && alerting);
 act(NUMKEY+1);act(NUMKEY+7);act(DURAPPLY);T(!alerting && p[WHEN]==now+1020);
 step(1020);T(alerting);act(DEFER);T(p[WHEN]==now+780);step(780);act(SKIP);T(p[WHEN]==now+450);
 act(ONCEEDIT);act(EMPTYTIME);act(DURAPPLY);T(durError==1 && durMode==ONCEEDIT);
 act(SECFIELD);act(NUMKEY+6);act(NUMKEY);act(DURAPPLY);T(durMode && durError==2);
 act(EMPTYTIME);act(SECFIELD);act(NUMKEY+1);act(DURAPPLY);T(!durMode && p[WHEN]==now+1);step(1);T(alerting);
 act(CUSTOMDEFER);act(DURCANCEL);T(alerting && !durMode);act(SKIP);T(p[WHEN]==now+450);
 act(TEST);act(CUSTOMDEFER);act(QUICKA);act(DURAPPLY);T(!alerting && p[WHEN]==now+450);
 act(TOMUTE);act(PAUSEEDIT);act(NUMKEY+3);act(NUMKEY+7);act(DURAPPLY);T(muted() && p[MUTE]==now+2220);
 step(2219);T(muted() && !alerting);step(1);T(alerting && !muted());act(SKIP);
 act(TOSET);act(INTERVALEDIT);act(EMPTYTIME);act(SECFIELD);act(NUMKEY+1);act(DURAPPLY);act(SAVE);
 T(intervalSec()==1 && p[WHEN]==now+1);act(ONCEEDIT);act(NUMKEY+7);step(2);T(!alerting && durMode && durMin==7);
 act(DURAPPLY);T(p[WHEN]==now+420);step(420);T(alerting);act(SKIP);T(p[WHEN]==now+1);
 reset();act(TOSET);act(TIMEFIELD+START);enter(817);act(TIMEFIELD+END);enter(2223);act(TIMEFIELD+QSTART);enter(1229);act(TIMEFIELD+QEND);enter(1337);act(SAVE);
 T(p[START]==497 && p[END]==1343 && p[QSTART]==749 && p[QEND]==817 && p[TIMES]==3);
 act(TOSET);act(INTERVALEDIT);act(NUMKEY+2);for(int i=0;i<4;i++)act(NUMKEY);act(DURAPPLY);p[START]=p[END]=0;act(SAVE);
 T(p[WHEN]==now+1200000 && valid());initApp(now,clockMs);T(p[WHEN]==now+1200000);
 step(1200000);T(alerting);act(SKIP);
 reset2();p[VER]=230;p[DELAYSEC]=0;p[INTERVAL]=45;p[slot(day())]=day();p[slot(day())+1]=1;initApp(now,clockMs);
 T(p[VER]==231 && intervalSec()==2700 && p[DELAYSEC]==300 && sets()==1 && p[WHEN]==now+1800);
 act(ONCEEDIT);act(NUMKEY+4);act(NUMKEY+1);act(DURAPPLY);T(p[WHEN]==now+2460);step(2460);T(alerting);act(SKIP);T(p[WHEN]==day()*86400+870*60);
 reset();p[QUIET]=1;p[QSTART]=541;p[QEND]=600;act(ONCEEDIT);act(NUMKEY+7);act(DURAPPLY);T(p[WHEN]==now+3600);
 reset2();act(ONCEEDIT);act(EMPTYTIME);act(SECFIELD);act(NUMKEY+1);act(DURAPPLY);
 clockMs=100;tick(now+1,clockMs);T(!alerting);clockMs=999;tick(now,clockMs);T(!alerting);clockMs=1000;tick(now,clockMs);T(alerting);
 printf("PASS %d checks\n",checks);
}
