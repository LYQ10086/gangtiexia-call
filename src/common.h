// Shared portable reminder and exercise state. Times are local civil seconds from 2020-01-01.
enum {VER, INTERVAL, START, END, DAYS, QUIET, QSTART, QEND, SOUND, PRIVATE, HOLD, REST, REPS, GOAL, WHEN, MUTE, SNOOZE, FIXED, SYNC, TIMES, FIRSTTIME, ALARMEND=26, CAP, RING, DELAYSEC, EXTRA, LOG=32, SIZE=1496};
enum {HOME, PLAN, SETTINGS, HISTORY, HELP, PAUSEBOX, CLEARBOX, SESSION, FINISH, CLOCKEDIT};
enum {NONE, TRAIN, TOMUTE, RESUME, TOSET, SOUNDKEY, MINIMIZE, HIDE, RECORD, EDIT, TEST, INFO, PET, BACK, BREAK, STOP, DEFER, SKIP, FOREVER, TODAY, HALF, HOUR, RESET, CANCEL, CLEAR, ERASE, AUTO, PRIV, QUIETKEY, LITE, CLASSIC, LONGER, OLDER, NEWER, SAVE, APPQUIT, LATER, FIXEDBTN, EVERYBTN, ADDTIME, DELTIME, PUTTIME, QUITTIME, DIGBACK, EMPTYTIME, CAPKEY, RINGKEY, TRACKBTN, CUSTOMBTN, HOURUP, HOURDOWN, MINUP, MINDOWN, INTERVALEDIT, DELAYEDIT, CUSTOMDEFER, ONCEEDIT, PAUSEEDIT, MINFIELD, SECFIELD, DURAPPLY, DURCANCEL, QUICKA, QUICKB, QUICKC, QUICKD, DURPLUS, DURMINUS, TIMEFIELD=80, CHANGE=100, WEEK=200, PICK=220, NUMKEY=240};
enum {INK=0x212127, CHALK=0xfffef9, PAPER=0xf7f6ef, YELLOW=0xffdf55, LILAC=0xc4afff, LAV=0xe8e0ff, GREEN=0x85e3ba, MINT=0xd1f5df, ORANGE=0xffaa76, BLUSH=0xffe1c5, SOFT=0x6b6b73, GRAY=0xecebe6, LINE=0xdddbd3, WHITE=0xffffff};
enum {PLAY=1, PAUSE, BELL, GEAR, VOL, SILENT, CLOSE, MINUS, RIGHT, LEFT, UPICON, CHECK, STAR, CLOCK, CALENDAR, TARGET, CHART, PLUS, STOPICON, INFOICON, MOON, EYE, ARROW, REPLAY, WAIT, SLIDERS, DUMB, DOWN, POWER};
int beatAt[57]={0,1000,2000,3000,4000,5000,6000,7000,8000,9000,10000,10750,11500,12250,13000,13750,14500,15750,17000,18250,19500,20250,21000,21750,22500,23250,24000,25250,26500,27750,29000,30000,30750,31500,32250,33000,33750,34500,35250,36000,38000,40000,40750,41500,42250,43000,44000,44750,45500,46250,47000,47750,48500,49250,50000,50750,51500};
int beatLen[57]={420,420,420,420,420,420,420,420,420,420,310,310,310,310,310,310,500,500,500,500,310,310,310,310,310,310,500,500,500,500,420,290,290,290,290,290,290,290,290,1100,1100,300,300,300,300,400,290,290,290,290,290,290,290,290,290,290,1500};
int timeIndex,digitsIn,timeVal,typed,beatMs;
int relativeStart,relativeMs;
int durMode,durMin,durSec,durFocus,durFresh,durError,durExpiry;
int p[SIZE];
int copyplan[LOG];
int page,now,moveMs,pausedAt,dead,alerting,preview,historyOffset,hover,hot,pose,poseEnd,joke;
int stage,rep,remain,paused,freeze,prevMono,toastEnd,edited,frozenPhase,stamp,wasSaved,boot;
str toastText="";
int lo(int a,int b){return a<b?a:b;}
int hi(int a,int b){return a>b?a:b;}
int limit(int a,int minval,int maxval){return hi(minval,lo(a,maxval));}
int day(){return divi(now,86400);}
int slot(int date){return LOG+(date%366)*4;}
int count(int date,int n){int at=slot(date);return p[at]==date?p[at+n]:0;}
int sets(){return count(day(),1);}
int cfg(int i){return (i>=INTERVAL && i<=GOAL) || (i>=FIXED && i<=EXTRA);}
int enough(){return p[CAP] && sets()>=p[GOAL];}
int quiet(int minOfDay,int from,int to){return from==to || (from<to?(minOfDay>=from && minOfDay<to):(minOfDay>=from || minOfDay<to));}
int windowOK(int sec){
 int d=divi(sec,86400);
 int m=divi(sec%86400,60);
 return (p[DAYS]&(1<<((d+2)%7))) && (p[FIXED] || quiet(m,p[START],p[END])) && !(p[QUIET] && quiet(m,p[QSTART],p[QEND]));
}
int nextAllowed(int t){
 if(t<0)return 0;
 if(enough()) t=hi(t,(day()+1)*86400);
 if(windowOK(t))return t;
 t=t-t%60+60;
 for(int i=0;i<8*1440;i++){
  if(windowOK(t))return t;
  t+=60;
 }
 return 0;
}
int nextAlarm(int t){
 if(enough())t=hi(t,(day()+1)*86400);
 int start=divi(t,86400);
 for(int i=0;i<=7;i++){
  int best=0;
  for(int j=0;j<p[TIMES];j++){
   int at=(start+i)*86400+p[FIRSTTIME+j]*60;
   if(at>=t && (!best || at<best) && windowOK(at))best=at;
  }
  if(best)return best;
 }
 return 0;
}
int totalTime(){return p[SYNC]?55:(p[HOLD]+p[REST])*p[REPS];}
int repsPerSet(){return p[SYNC]?57:p[REPS];}
int muted(){return p[MUTE]==-1 || p[MUTE]>now;}
void tip(str t){toastText=t;toastEnd=now+3;}
void save(){wasSaved=storeData();if(!wasSaved)tip("无法保存，当前更改仅在本次运行有效");}
int horizon(){return 2147483647-now-9*86400;}
int intervalSec(){
 if(p[INTERVAL]<0 || p[INTERVAL]>35791393 || p[EXTRA]<0 || p[EXTRA]>59)return 0;
 return p[INTERVAL]*60+p[EXTRA];
}
// Keep a short relative timer from ringing early at a wall-clock second boundary.
int remainingRelative(int mono){
 if(!relativeMs)return 0;
 int elapsed=mono-relativeStart;
 if(elapsed<0)return 0;
 return hi(0,relativeMs-elapsed);
}
void schedule(int delta){
 p[SNOOZE]=delta>0;
 // An explicit delay takes precedence over earlier recurring slots.
 int delay=limit(delta>0?delta:intervalSec(),1,horizon());
 p[WHEN]=(!delta && p[FIXED])?nextAlarm(now+1):nextAllowed(now+delay);
 relativeStart=monotonic();
 relativeMs=(delta || !p[FIXED]) && delay<=86400 && p[WHEN]==now+delay?delay*1000:0;
}
void callDefaults(){
 p[VER]=231;p[DELAYSEC]=300;p[EXTRA]=0;p[FIXED]=1;p[SYNC]=1;p[TIMES]=3;p[FIRSTTIME]=570;p[FIRSTTIME+1]=870;p[FIRSTTIME+2]=1230;
 p[CAP]=0;p[RING]=p[SOUND];
}
void defaults(){
 p[VER]=130; p[INTERVAL]=60;p[START]=480;p[END]=1320;p[DAYS]=127;
 p[QUIET]=0;p[QSTART]=720;p[QEND]=840;p[SOUND]=1;p[PRIVATE]=0;
 p[HOLD]=3;p[REST]=5;p[REPS]=6;p[GOAL]=3;p[MUTE]=0;callDefaults();
}
int valid(){
 if(p[TIMES]<1 || p[TIMES]>6)return 0;
 for(int i=0;i<p[TIMES];i++)if(p[FIRSTTIME+i]<0 || p[FIRSTTIME+i]>1439)return 0;
 return p[VER]==231 && intervalSec()>0 && p[DELAYSEC]>0 && p[DAYS]>=1 && p[DAYS]<128 &&
 p[START]>=0 && p[START]<1440 && p[END]>=0 && p[END]<1440 && p[QSTART]>=0 && p[QSTART]<1440 &&
 p[QEND]>=0 && p[QEND]<1440 && p[HOLD]>=1 && p[HOLD]<=10 && p[REST]>=1 && p[REST]<=20 &&
 p[REPS]>=1 && p[REPS]<=15 && p[GOAL]>=1 && p[GOAL]<=8 && p[WHEN]>=0;
}
void initApp(int clockNow,int mono){
 now=clockNow;relativeMs=0;prevMono=mono;stamp=day();wasSaved=1;
 int upgrade=p[VER]==130;
 if(upgrade){callDefaults();p[WHEN]=0;}
 if(p[VER]==230){p[VER]=231;p[EXTRA]=0;p[DELAYSEC]=300;upgrade=1;}
 if(!valid()){
  for(int i=0;i<SIZE;i++)p[i]=0;
  defaults();schedule(0);save();
 }else{
  if(p[QUIET] && !(p[FIXED]?nextAlarm(now+1):nextAllowed(now))){p[FIXED]=0;p[CAP]=1;p[WHEN]=0;}
  if(!p[WHEN] || p[WHEN]<now-60 || p[WHEN]>2147483647-86400 || !windowOK(p[WHEN])){schedule(0);save();}
 }
 if(upgrade)save();
 boot=bootValue();
}
void closeNotice(){durMode=0;stopSound();alerting=0;preview=0;nativePopup(0);}
void clearNotice(){
 if(alerting && !preview){schedule(0);save();}
 if(alerting)closeNotice();
}
void changePage(int to){page=to;hover=0;hot=0;toastEnd=0;poseEnd=0;}
void beginEdit(int to){
 for(int i=0;i<LOG;i++)copyplan[i]=p[i];
 edited=1;changePage(to);
}
void cancelEdit(){
 if(!edited)return;
 for(int i=INTERVAL;i<LOG;i++)if(cfg(i))p[i]=copyplan[i];
 edited=0;
}
void goHome(){cancelEdit();changePage(HOME);}
void confirmEdit(){
 if(alerting)clearNotice();
 if(p[QUIET] && (p[QSTART]==p[QEND] || !(p[FIXED]?nextAlarm(now+1):nextAllowed(now)))){tip("免打扰覆盖了全部提醒时间，请调整时段");return;}
 int recalc=0;
 for(int i=INTERVAL;i<=QEND;i++)if(copyplan[i]!=p[i])recalc=1;
 if(p[EXTRA]!=copyplan[EXTRA] || p[GOAL]!=copyplan[GOAL] || p[FIXED]!=copyplan[FIXED])recalc=1;
 for(int i=TIMES;i<=CAP;i++)if(p[i]!=copyplan[i])recalc=1;
 edited=0;
 if(recalc)schedule(0);
 changePage(HOME);tip("已保存设置");save();
}
void ring(int fake){
 if(alerting || durMode || page==SESSION)return;
 alerting=1;preview=fake;dead=now+30;
 nativePopup(1);
 if(p[RING])startRing();
}
void finishSet(){
 stopSound();
 int a=slot(day());
 if(p[a]!=day()){p[a]=day();p[a+1]=0;p[a+2]=0;p[a+3]=0;}
 p[a+1]++;p[a+2]+=repsPerSet();p[a+3]+=totalTime();
 remain=0;
 if(p[MUTE]>0 && p[MUTE]<=now)p[MUTE]=0;
 schedule(0);changePage(FINISH);save();
 if(p[SOUND])chime(3);
}
void nextStep(){
 if(stage==0 && frozenPhase){stage=frozenPhase;remain=freeze;frozenPhase=0;}
 else if(stage==0){stage=1;remain=p[HOLD]*1000;}
 else if(stage==1){stage=2;remain=p[REST]*1000;}
 else if(++rep<=p[REPS]){stage=1;remain=p[HOLD]*1000;}
 else{finishSet();return;}
 if(p[SOUND])chime(stage);
}
void syncPlay(){
 stopSound();
 if(page==SESSION && !paused && p[SYNC] && p[SOUND])startTrack(stage==0?remain:0,beatMs);
}
void pausePractice(){
 if(paused){
  paused=0;stage=0;remain=3000;prevMono=monotonic();syncPlay();
 }else{
  stopSound();paused=1;pausedAt=now;
  if(!p[SYNC] && stage){frozenPhase=stage;freeze=remain;}
 }
}
void followBeat(int gap){
 if(stage==0){
  remain-=gap;
  if(remain>0)return;
  gap=-remain;
 }
 beatMs+=gap;
 if(beatMs>=55000){beatMs=55000;finishSet();return;}
 int i=hi(0,rep-1);
 while(i<56 && beatAt[i+1]<=beatMs)i++;
 rep=i+1;
 int until=beatAt[i]+beatLen[i];
 if(beatMs<until){
  stage=beatLen[i]>=1000?3:1;remain=until-beatMs;
 }else{stage=2;remain=(i==56?55000:beatAt[i+1])-beatMs;}
}
void tickClock(int current,int mono){
 int gap=mono-prevMono;
 int jump=current-now;
 now=current;prevMono=mono;
 if(durMode){
  if(alerting && now>=durExpiry){clearNotice();}
  // Let the user finish editing. A recently due reminder can ring on close.
  return;
 }
 if(page==SESSION || alerting)moveMs=(moveMs+limit(gap,0,250))%60000;
 if(page==SESSION && paused && now-pausedAt>600){schedule(0);changePage(HOME);tip("已暂停超过 10 分钟，本次练习结束");save();}
 if(page==SESSION && !paused){
  if(gap>1400 || gap<0 || jump>3){pausePractice();}
  else if(p[SYNC])followBeat(gap);
  else{
   remain-=gap;
   if(remain<=0){int extra=-remain;nextStep();if(page==SESSION)remain=hi(100,remain-lo(extra,100));}
  }
 }
 if(alerting && (now>=dead || jump< -5 || (!preview && !windowOK(now))))clearNotice();
 if(page==SESSION || alerting)return;
 if(p[MUTE]>0 && now>=p[MUTE]){
  int start=p[MUTE];p[MUTE]=0;relativeMs=0;
  if(start>now-60)p[WHEN]=p[FIXED]?nextAlarm(now):nextAllowed(now);else schedule(0);
  save();
 }
 if(stamp!=day() || jump< -5 || jump>90){
  stamp=day();
  if(!p[WHEN] || p[WHEN]<now-60 || p[WHEN]>2147483647-86400 || jump< -5 || (enough() && p[WHEN]<(day()+1)*86400)){schedule(0);save();}
 }
 if(muted())return;
 if(!p[WHEN]){schedule(0);return;}
 if(now>=p[WHEN]){
  int remainingMs=remainingRelative(mono);
  if(remainingMs && remainingMs<2000 && now-p[WHEN]<=1)return;
  if(now-p[WHEN]>60 || !windowOK(now) || enough()){schedule(0);save();}
  else ring(0);
 }
}
// Keep the last saved schedule running while the user edits a draft.
void swapDraft(){
 for(int i=INTERVAL;i<LOG;i++)if(cfg(i)){int n=p[i];p[i]=copyplan[i];copyplan[i]=n;}
}
void tick(int current,int mono){
 int draft=edited;
 if(draft){swapDraft();edited=0;}
 tickClock(current,mono);
 if(draft){swapDraft();edited=1;}
}
void stepOption(int idx,int inc){
 int n=p[idx];
 if(idx==INTERVAL)n=limit(n+inc,p[EXTRA]?0:1,divi(horizon()-p[EXTRA],60));
 if(idx==START || idx==END || idx==QSTART || idx==QEND)n=(n+1440+inc*15)%1440;
 if(idx==HOLD)n=limit(n+inc,1,10);
 if(idx==REST)n=limit(n+inc,1,20);
 if(idx==REPS)n=limit(n+inc,1,15);
 if(idx==GOAL)n=limit(n+inc,1,8);
 p[idx]=n;
}
void editTime(int index){
 if(index>=6){tip("最多可设 6 个来电时间");return;}
 timeIndex=index;digitsIn=0;typed=0;
 timeVal=index<p[TIMES]?p[FIRSTTIME+index]:(divi(now,60)+5)%1440;
 changePage(CLOCKEDIT);
}
int typedTime(){return divi(typed,100)*60+typed%100;}
void clockAction(int id){
 if(id>=NUMKEY && id<NUMKEY+10){
  if(digitsIn>=4){digitsIn=0;typed=0;}
  typed=10*typed+id-NUMKEY;digitsIn++;return;
 }
 if(id==DIGBACK){typed=divi(typed,10);digitsIn=hi(digitsIn-1,0);return;}
 if(id==EMPTYTIME){typed=0;digitsIn=0;return;}
 if(id==QUITTIME || id==BACK){changePage(SETTINGS);return;}
 if(id==DELTIME && timeIndex<p[TIMES]){
  if(p[TIMES]<=1){tip("请至少保留一个时间");return;}
  for(int i=timeIndex;i<p[TIMES]-1;i++)p[FIRSTTIME+i]=p[FIRSTTIME+i+1];
  p[TIMES]--;changePage(SETTINGS);return;
 }
 if(id==PUTTIME || id==SAVE || id==HOURUP || id==HOURDOWN || id==MINUP || id==MINDOWN){
  if(digitsIn && (digitsIn!=4 || typed>2359 || typed%100>=60)){tip("请输入 4 位有效时间，例如 0905");return;}
  if(digitsIn){timeVal=typedTime();digitsIn=0;typed=0;}
  if(id!=PUTTIME && id!=SAVE){
   timeVal=(timeVal+1440+(id==HOURUP?60:id==HOURDOWN?-60:id==MINUP?1:-1))%1440;return;
  }
  if(timeIndex>=TIMEFIELD){p[timeIndex-TIMEFIELD]=timeVal;changePage(SETTINGS);return;}
  for(int i=0;i<p[TIMES];i++)if(i!=timeIndex && p[FIRSTTIME+i]==timeVal){tip("这个时间已经添加过了");return;}
  p[FIRSTTIME+timeIndex]=timeVal;
  if(timeIndex==p[TIMES])p[TIMES]++;
  for(int i=0;i<p[TIMES];i++)for(int j=i+1;j<p[TIMES];j++)if(p[FIRSTTIME+j]<p[FIRSTTIME+i]){
   int a=p[FIRSTTIME+i];p[FIRSTTIME+i]=p[FIRSTTIME+j];p[FIRSTTIME+j]=a;
  }
  changePage(SETTINGS);return;
 }
}
int durValue(){
 if(durSec>59 || durMin>divi(horizon(),60))return -1;
 int n=durMin*60+durSec;
 return n>horizon()?-1:n;
}
void setDur(int value){
 durMin=divi(value,60);durSec=value%60;
 durFocus=0;durFresh=1;durError=0;
}
void openDuration(int kind){
 int value=kind==INTERVALEDIT?intervalSec():kind==PAUSEEDIT?1800:p[DELAYSEC];
 if(kind==CUSTOMDEFER && edited)value=copyplan[DELAYSEC];
 if(alerting)stopSound();
 setDur(value);
 durMode=kind;durExpiry=now+180;
 nativePopup(2);
}
void closeDuration(){
 durMode=0;hover=0;hot=0;
 if(alerting){dead=now+30;nativePopup(1);}
 else nativePopup(0);
}
void durationAction(int id){
 durExpiry=now+180;
 if((id==DURAPPLY || id==PUTTIME) && durError)return;
 durError=0;
 if(id==DURCANCEL || id==BACK){closeDuration();return;}
 if(id==MINFIELD || id==SECFIELD){durFocus=id==SECFIELD;durFresh=1;return;}
 if(id>=QUICKA && id<=QUICKD){setDur(id==QUICKA?30:id==QUICKB?60:id==QUICKC?600:1800);return;}
 if(id==EMPTYTIME){setDur(0);return;}
 int v=durFocus?durSec:durMin;
 if(id>=NUMKEY && id<NUMKEY+10){
  if(durFresh)v=0;
  if(v>(durFocus?9:9999999)){durError=durFocus?2:3;return;}
  v=v*10+id-NUMKEY;
  durFresh=0;
 }else if(id==DIGBACK){
  v=divi(v,10);durFresh=0;
 }else if(id==DURPLUS || id==DURMINUS){
  v=limit(v+(id==DURPLUS?1:-1),0,durFocus?59:divi(horizon(),60));durFresh=1;
 }else if(id==DURAPPLY || id==PUTTIME){
  int n=durValue();
  if(n<=0){durError=durSec>59?2:n==0?1:3;return;}
  int kind=durMode;
  if(kind==INTERVALEDIT || kind==DELAYEDIT){
   if(kind==INTERVALEDIT){p[INTERVAL]=durMin;p[EXTRA]=durSec;}
   else p[DELAYSEC]=n;
   closeDuration();return;
  }
  if(kind==CUSTOMDEFER){
   if(!alerting){closeDuration();return;}
   int fake=preview;
   closeNotice();
   if(!fake){
    if(edited)swapDraft();
    schedule(n);
    if(edited)swapDraft();
    save();
   }else tip("模拟结束，实际来电时间不变");
   return;
  }
  closeDuration();
  if(kind==PAUSEEDIT){p[MUTE]=now+n;schedule(0);changePage(HOME);}
  else if(kind==ONCEEDIT){
   schedule(n);
   if(p[WHEN]!=now+n)tip("已避开非提醒时段，请查看下次来电时间");
   else tip("已更新本次倒计时");
  }
  save();return;
 }else return;
 if(durFocus)durSec=v;else durMin=v;
}
void act(int id){
 if(id==0)return;
 int fake=preview;
 toastEnd=0;hot=0;hover=0;
 if(durMode){
  if(id==APPQUIT){cancelEdit();save();quitApp();return;}
  if(id==SKIP && alerting){clearNotice();return;}
  durationAction(id);return;
 }
 if(id==CUSTOMDEFER && alerting){openDuration(id);return;}
 if((page==SETTINGS && (id==INTERVALEDIT || id==DELAYEDIT)) || (page==HOME && id==ONCEEDIT && !muted()) || (page==PAUSEBOX && id==PAUSEEDIT)){
  if(!alerting)openDuration(id);
  return;
 }
 if(id==HIDE || id==MINIMIZE){if(page==SESSION && !paused)pausePractice();hideApp(id==HIDE);return;}
 if(id==APPQUIT){cancelEdit();save();quitApp();return;}
 if(id==TRAIN){
  if(page==SESSION){if(alerting)closeNotice();showApp();return;}
  cancelEdit();if(alerting)closeNotice();showApp();
  changePage(SESSION);frozenPhase=0;stage=0;rep=p[SYNC]?0:1;paused=0;remain=3000;moveMs=0;beatMs=0;prevMono=monotonic();syncPlay();
  return;
 }
 if(id==BREAK && page==SESSION){pausePractice();return;}
 if(id==STOP && page==SESSION){stopSound();schedule(0);changePage(HOME);tip("已结束，本次未计入打卡");save();return;}
 if(id==DEFER || id==SKIP || id==LATER){
  if(!alerting)return;
  closeNotice();
  if(!fake){if(edited)swapDraft();schedule(id==DEFER?p[DELAYSEC]:id==LATER?600:0);if(edited)swapDraft();save();}
  if(fake)tip("预览结束，原提醒时间不变");
  return;
 }
 if(id==SOUNDKEY){
  if(!edited && page==HOME){int nextSound=!(p[SOUND] || p[RING]);p[RING]=nextSound;p[SOUND]=nextSound;}else p[SOUND]=!p[SOUND];
  if(alerting && !edited && page==HOME){stopSound();if(p[RING])startRing();}
  else if(page==SESSION && p[SYNC])syncPlay();
  else if(!alerting){if(p[SOUND])chime(0);else stopSound();}
  if(!edited){save();}return;
 }
 if(id==RINGKEY){p[RING]=!p[RING];if(p[RING])chime(0);return;}
 if(id==CAPKEY){p[CAP]=!p[CAP];return;}
 if(id==FIXEDBTN || id==EVERYBTN){p[FIXED]=id==FIXEDBTN?1:0;return;}
 if(id==TRACKBTN || id==CUSTOMBTN){p[SYNC]=id==TRACKBTN?1:0;return;}
 if(page==SETTINGS && (id==TIMEFIELD+START || id==TIMEFIELD+END || id==TIMEFIELD+QSTART || id==TIMEFIELD+QEND)){
  timeIndex=id;digitsIn=0;typed=0;timeVal=p[id-TIMEFIELD];changePage(CLOCKEDIT);return;
 }
 if(id==ADDTIME){editTime(p[TIMES]);return;}
 if(id>=PICK && id<PICK+6){editTime(id-PICK);return;}
 if(id==TOMUTE){clearNotice();cancelEdit();changePage(PAUSEBOX);return;}
 if(id==FOREVER || id==TODAY || id==HALF || id==HOUR || id==RESUME){
  clearNotice();cancelEdit();
  p[MUTE]=id==FOREVER?-1:id==TODAY?(day()+1)*86400:id==HALF?now+1800:id==HOUR?now+3600:0;
  schedule(0);changePage(HOME);save();return;
 }
 if(page==CLOCKEDIT){clockAction(id);return;}
 if(id==BACK || id==CANCEL){if(page==CLEARBOX){changePage(HISTORY);return;}goHome();return;}
 if(id==TOSET || id==EDIT){clearNotice();beginEdit(id==TOSET?SETTINGS:PLAN);return;}
 if(id==RECORD){historyOffset=0;changePage(HISTORY);return;}
 if(id==INFO){changePage(HELP);return;}
 if(id==TEST){ring(1);return;}
 if(id==PET){joke=(joke+1)%5;pose=1+(joke%3);poseEnd=now+4;return;}
 if(id==SAVE){confirmEdit();return;}
 if(id==OLDER){historyOffset=lo(historyOffset+7,357);return;}
 if(id==NEWER){historyOffset=hi(historyOffset-7,0);return;}
 if(id==CLEAR){changePage(CLEARBOX);return;}
 if(id==ERASE){
  for(int i=LOG;i<SIZE;i++)p[i]=0;
  schedule(0);changePage(HISTORY);tip("本机练习记录已清空");save();return;
 }
 if(id==AUTO){boot=setBoot(!boot);if(boot<0){boot=bootValue();tip("未能更改启动设置");}else tip(boot?"已开启登录后自动运行":"已关闭登录后自动运行");return;}
 if(id==PRIV){p[PRIVATE]=!p[PRIVATE];return;}
 if(id==QUIETKEY){p[QUIET]=!p[QUIET];return;}
 if(id>=WEEK && id<WEEK+7){int mask=p[DAYS]^(1<<(id-WEEK));if(mask)p[DAYS]=mask;else tip("至少选择一天");return;}
 if(id>=CHANGE && id<WEEK){stepOption(divi(id-CHANGE,2),(id-CHANGE)%2?1:-1);return;}
 if(id==LITE || id==CLASSIC || id==LONGER){
  p[HOLD]=id==LITE?2:id==CLASSIC?3:5;p[REST]=id==LITE?4:id==CLASSIC?5:8;p[REPS]=id==LITE?4:id==CLASSIC?6:8;return;
 }
}
