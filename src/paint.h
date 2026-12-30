// Coordinates use logical pixels. Primitive drawing and host services live in each platform adapter.
str weekday(int d){int i=(d+2)%7;return i==0?"一":i==1?"二":i==2?"三":i==3?"四":i==4?"五":i==5?"六":"日";}
str hm(int mins){return fmt("@:@",divi(mins,60),mins%60,0);}
str dateLabel(int t){
 int delta=divi(t,86400)-day();
 int v=divi(t%86400,60);
 if(delta==0 && t%60)return fmt("@:@:@",divi(v,60),v%60,t%60);
 if(delta==0)return hm(v);
 if(delta==1 && t%60)return fmt("明天 @:@:@",divi(v,60),v%60,t%60);
 if(delta==1)return fmt("明天 @:@",divi(v,60),v%60,0);
 return dateStr(divi(t,86400),v);
}
str duration(int n){
 if(n<60)return fmt("# 秒",n,0,0);
 if(n%60==0)return fmt("# 分钟",divi(n,60),0,0);
 return fmt("# 分 @ 秒",divi(n,60),n%60,0);
}
str intervalText(){
 int n=intervalSec();
 if(n<60)return fmt("每 # 秒来电",n,0,0);
 if(n%60==0)return fmt("每 # 分钟来电",divi(n,60),0,0);
 return fmt("每 # 分 @ 秒来电",divi(n,60),n%60,0);
}
str digits(int n){
 if(n<6000)return fmt("@:@",divi(n,60),n%60,0);
 return fmt("@:@:@",divi(n,3600),divi(n%3600,60),n%60);
}
void rr(int x,int y,int w,int h,int r,int c){rect(x,y,w,h,r,c,-1,0);}
void oval(int x,int y,int w,int h,int c){ellipse(x,y,w,h,c,-1,0);}
void circle(int x,int y,int r,int c){oval(x-r,y-r,r*2,r*2,c);}
void edge(int x,int y,int w,int h,int r,int c){rect(x,y,w,h,r,c,INK,2);}
void card(int x,int y,int w,int h,int r,int c){
 rr(x+4,y+5,w,h,r,INK);
 edge(x,y,w,h,r,c);
}
void left(int x,int y,int h,int c,int b,str s){label(x,y,h,c,b,0,s);}
void mid(int x,int y,int h,int c,int b,str s){label(x,y,h,c,b,1,s);}
void right(int x,int y,int h,int c,int b,str s){label(x,y,h,c,b,2,s);}
void cross(int x,int y,int r,int c,int k){
 line(x-r,y,x+r,y,c,k);line(x,y-r,x,y+r,c,k);
}
void corner(int x,int y,int s,int d,int c){
 line(x-d*s,y-s,x,y,c,2);line(x-d*s,y+s,x,y,c,2);
}
void sparkle(int x,int y,int s,int c){
 for(int i=0;i<2;i++){
  int n=s-i*4;
  int ink=i?c:INK;
  int m=hi(1,divi(n*27,100));
  tri(x,y-n,x-m,y,x+m,y,ink);
  tri(x,y+n,x-m,y,x+m,y,ink);
  tri(x-n,y,x,y-m,x,y+m,ink);
  tri(x+n,y,x,y-m,x,y+m,ink);
 }
}
void icon(int id,int x,int y,int c){
 if(id==PLAY)tri(x-6,y-9,x+9,y,x-6,y+9,c);
 if(id==PAUSE){rr(x-6,y-7,4,14,1,c);rr(x+2,y-7,4,14,1,c);}
 if(id==PLUS)cross(x,y,6,c,2);
 if(id==MINUS)line(x-6,y,x+6,y,c,2);
 if(id==RIGHT || id==LEFT)corner(x+(id==RIGHT?2:-2),y,5,id==RIGHT?1:-1,c);
 if(id==UPICON || id==DOWN){int d=id==UPICON?1:-1;line(x-6,y+4*d,x,y-3*d,c,2);line(x,y-3*d,x+6,y+4*d,c,2);}
 if(id==CLOSE){line(x-5,y-5,x+5,y+5,c,2);line(x+5,y-5,x-5,y+5,c,2);}
 if(id==ARROW){line(x-6,y+6,x+5,y-5,c,2);line(x-4,y-5,x+5,y-5,c,2);line(x+5,y-5,x+5,y+4,c,2);}
 if(id==STOPICON)rr(x-6,y-6,12,12,2,c);
 if(id==VOL || id==SILENT){
  rr(x-10,y-3,6,7,1,c);tri(x-8,y,x-1,y-8,x-1,y+8,c);
  if(id==VOL){corner(x+5,y,3,1,c);line(x+7,y-7,x+10,y-3,c,2);line(x+10,y-3,x+10,y+3,c,2);line(x+10,y+3,x+7,y+7,c,2);}
  else{line(x+4,y-3,x+10,y+3,c,2);line(x+10,y-3,x+4,y+3,c,2);}
 }
 if(id==CHECK){line(x-6,y,x-2,y+4,c,2);line(x-2,y+4,x+6,y-4,c,2);}
 if(id==CLOCK || id==INFOICON || id==TARGET){
  ellipse(x-9,y-9,18,18,-1,c,2);
  if(id==CLOCK){line(x,y-5,x,y,c,2);line(x,y,x+4,y+2,c,2);}
  if(id==INFOICON){circle(x,y-4,1,c);line(x,y,x,y+4,c,2);}
  if(id==TARGET){ellipse(x-5,y-5,10,10,-1,c,2);circle(x,y,2,c);}
 }
 if(id==BELL){
  ellipse(x-6,y-7,12,13,-1,c,2);
  rr(x-7,y-1,14,6,1,c);rr(x-9,y+3,18,3,1,c);
  circle(x,y+8,2,c);circle(x,y-8,2,c);
 }
 if(id==GEAR){
  ellipse(x-8,y-8,16,16,-1,c,3);
  circle(x,y,3,c);
  line(x-10,y,x-8,y,c,3);line(x+8,y,x+10,y,c,3);
  line(x,y-10,x,y-8,c,3);line(x,y+8,x,y+10,c,3);
  for(int a=-1;a<=1;a+=2)for(int b=-1;b<=1;b+=2)line(x+5*a,y+b*5,x+7*a,y+b*7,c,3);
 }
 if(id==SLIDERS){
  line(x-8,y-5,x+8,y-5,c,2);line(x-8,y+5,x+8,y+5,c,2);
  rr(x-5,y-9,4,8,2,c);rr(x+1,y+1,4,8,2,c);
 }
 if(id==CALENDAR){
  rect(x-9,y-7,18,16,3,-1,c,2);line(x-8,y-2,x+8,y-2,c,2);
  line(x-5,y-9,x-5,y-5,c,2);line(x+5,y-9,x+5,y-5,c,2);
  for(int i=0;i<3;i++)circle(x-4+4*i,y+3,1,c);
 }
 if(id==DUMB){
  line(x-8,y,x+8,y,c,3);for(int i=-1;i<=1;i+=2){rr(x+i*6-2,y-7,4,14,2,c);rr(x+i*10-1,y-4,2,8,1,c);}
 }
 if(id==POWER){ellipse(x-8,y-8,16,16,-1,c,2);rr(x-4,y-10,8,8,0,PAPER);line(x,y-9,x,y-1,c,2);}
}
int over(int id){return id && (id==hover || id==hot);}
void button(int id,int x,int y,int w,int h,int bg,int ic,int sz,str text){
 int sh=hot==id?0:3;
 y+=3-sh;
 int fill=over(id)?(bg==INK?0x3e3d47:bg==YELLOW?0xffce2f:bg==LILAC?0xb599ff:0xfff3bb):bg;
 int col=bg==INK?WHITE:INK;
 rr(x+sh,y+sh,w,h,13,INK);
 edge(x,y,w,h,13,fill);
 int len=measure(text,sz,1);
 int offset=ic?14:0;
 int cx=x+divi(w,2);
 if(ic)icon(ic,cx-divi(len,2)-5,y+divi(h,2),col);
 mid(cx+offset,y+divi(h,2),sz,col,1,text);
 area(id,x,y-3,w+4,h+6,text);
}
void textKey(int id,int x,int y,int w,int ic,str text){
 int h=over(id);
 if(h)rr(x-5,y-16,w+10,33,9,0xf1eee6);
 if(ic)icon(ic,x+10,y,INK);
 left(x+(ic?26:0),y,14,INK,1,text);area(id,x-6,y-18,w+12,36,text);
}
void mini(int id,int x,int y,int ic,int border,str hint){
 if(border)edge(x-18,y-18,36,36,11,over(id)?YELLOW:CHALK);
 else if(over(id))rr(x-17,y-17,34,34,10,ic==CLOSE?0xffb7a8:GRAY);
 icon(ic,x,y,INK);area(id,x-18,y-18,36,36,hint);
}
void linkKey(int id,int x,int y,int w,str text){
 if(over(id))rr(x-7,y-16,w+12,32,9,GRAY);
 left(x,y,14,INK,1,text);icon(RIGHT,x+w-6,y,INK);area(id,x-6,y-17,w+12,34,text);
}
void header(){
 rr(0,0,960,680,0,PAPER);
 edge(30,18,43,41,13,YELLOW);
 pic(4,32,19,39,39);rect(30,18,43,41,13,-1,INK,2);
 left(84,37,26,INK,1,"肛铁侠");
 if(!p[PRIVATE]){line(180,29,180,47,0xc8c6bc,1);left(195,39,14,SOFT,0,"桌面提肛提醒器");}
 if(page==HOME || page==SESSION || page==FINISH)mini(SOUNDKEY,onPC()?744:862,38,(p[SOUND] || (page==HOME && p[RING]))?VOL:SILENT,1,(p[SOUND] || (page==HOME && p[RING]))?"关闭声音":"开启声音");
 if(page==HOME)textKey(TOSET,onPC()?585:697,38,112,CLOCK,"设置来电时间");
 if(page==HOME)mini(TOSET,onPC()?794:912,38,GEAR,1,"来电设置");
 if(onPC()){
  line(835,26,835,50,0xcecdc3,1);
  mini(MINIMIZE,863,38,MINUS,0,"最小化");mini(HIDE,914,38,CLOSE,0,"隐藏到托盘");
 }
}
void bubble(int x,int y,int w,str t){
 rr(x+2,y+3,w,45,21,INK);edge(x,y,w,45,21,WHITE);
 tri(x+29,y+43,x+51,y+43,x+21,y+62,INK);
 tri(x+30,y+41,x+48,y+41,x+25,y+57,WHITE);
 mid(x+divi(w,2),y+22,16,INK,1,t);
}
void cartoon(int x,int y,int s,int n){
 int w=divi(s*65,100);
 if(n==2 || n==3)w=divi(s*55,100);
 oval(x-divi(w,2),y+divi(s*45,100)-6,w,15,0xd4ac40);
 pic(n,x-divi(s,2),y-divi(s,2),s,s);
}
void heroArt(){
 for(int j=0;j<12;j++)for(int i=0;i<12;i++){
  int r=i-j-2;
  if(r>0)circle(754+i*13,104+j*13,1+divi(r,3),0xf4bf3f);
  if(r>0)circle(605-i*13,392-j*13,1+divi(r,3),0xf4bf3f);
 }
 ellipse(553,122,277,267,LILAC,INK,2);
 oval(568,143,233,221,0xcebaff);
 int n=poseEnd>now?pose:0;
 cartoon(677,246,329,n);
 str msg=muted()?"先歇着，我站岗。":enough()?"今天收工啦！":"别卷了，提一下！";
 if(poseEnd>now)msg=joke==1?"心静，臀也静。":joke==2?"下班！起飞！":joke==3?"悄悄提，惊艳我。":joke==4?"工位上的武林高手":"这个班非上不可？";
 bubble(723,100,177,msg);
 sparkle(520,191,19,WHITE);sparkle(841,299,22,WHITE);sparkle(872,277,10,WHITE);
 cross(497,215,5,INK,2);cross(555,325,6,INK,2);
 line(550,133,560,146,INK,3);line(536,150,551,156,INK,3);line(569,125,571,139,INK,3);
 area(PET,535,104,329,291,"戳戳小黄");
}
void summary(){
 int done=sets();int goal=p[GOAL];
 card(28,437,438,178,21,CHALK);
 edge(50,457,34,34,11,MINT);icon(TARGET,67,474,INK);
 left(95,474,19,INK,1,"今日进度");linkKey(RECORD,357,474,85,"练习记录");
 str a=fmt("#",done,0,0);
 left(51,527,45,INK,2,a);
 left(59+measure(a,45,2),531,19,SOFT,1,fmt("/ # 组",goal,0,0));
 right(442,531,14,SOFT,0,fmt("共 # 次",count(day(),2),0,0));
 int gap=7;
 int w=divi(391-(goal-1)*gap,goal);
 for(int i=0;i<goal;i++)rect(51+i*(w+gap),562,w,20,8,i<done?GREEN:GRAY,INK,2);
 card(487,437,441,178,21,CHALK);
 edge(509,457,34,34,11,LAV);icon(DUMB,526,474,INK);
 left(555,474,19,INK,1,p[SYNC]?"肛铁侠节奏":"练习方案");
 right(765,475,14,SOFT,0,fmt("每组 # 秒",totalTime(),0,0));
 linkKey(EDIT,851,474,52,"调整");
 for(int i=0;i<3;i++){
  int x=509+i*136;
  rr(x,506,124,87,13,i==0?LAV:i==1?MINT:BLUSH);
  if(p[SYNC]){
   mid(x+62,529,14,INK,1,i==0?"匀速唤醒":i==1?"变速接力":"长短组合");
   mid(x+49,563,30,INK,2,i==0?"10":i==1?"21":"26");
   left(x+74,567,15,INK,1,"拍");
   continue;
  }
  mid(x+62,529,14,INK,1,i==0?"收缩":i==1?"放松":"每组");
  str n=fmt("#",i==0?p[HOLD]:i==1?p[REST]:p[REPS],0,0);
  mid(x+52,563,31,INK,2,n);
  left(x+56+divi(measure(n,31,2),2),567,14,INK,1,i==2?"次":"秒");
 }
}
void dashboard(){
 int delay=hi(0,p[WHEN]-now);
 int pause=muted();int met=enough();
 card(28,77,900,338,24,YELLOW);
 heroArt();
 int normal=!pause && !met && windowOK(now);
 str status=pause?"已暂停":met?"今日达标":normal?(p[SNOOZE]?"稍后来电":p[FIXED]?"定时来电":"间隔来电"):"休息时段";
 int sw=measure(status,14,1)+46;
 edge(66,113,sw,32,16,CHALK);
 ellipse(80,124,11,11,pause?ORANGE:normal?GREEN:LILAC,INK,1);
 left(99,129,14,INK,1,status);
 left(83+sw,129,14,INK,0,p[FIXED]?fmt("已设 # 个来电时间",p[TIMES],0,0):intervalText());
 area(TOSET,64,109,300,40,"设置时间");
 str timer=pause?(p[MUTE]<0?"--:--":digits(hi(0,p[MUTE]-now))):digits(delay);
 int ts=measure(timer,96,2)>418?80:96;
 while(ts>38 && measure(timer,ts,2)>422)ts-=3;
 left(60,208,ts,INK,2,timer);
 icon(CLOCK,76,276,INK);
 if(pause && p[MUTE]==-1)left(96,276,16,INK,1,"提醒已暂停，可随时手动开始");
 else{
  str t=pause?"恢复提醒":"下次来电";
  left(96,276,16,INK,0,t);
  left(173,276,17,INK,1,dateLabel(pause?p[MUTE]:p[WHEN]));
 }
 if(!pause){
  edge(318,258,109,36,11,over(ONCEEDIT)?LAV:CHALK);
  mid(372,276,14,INK,1,"改倒计时");area(ONCEEDIT,315,256,115,40,"改倒计时");
  area(ONCEEDIT,59,162,415,87,"自定义倒计时");
 }
 button(TRAIN,66,320,192,56,INK,PLAY,19,"开始跟练");
 button(pause?RESUME:TOMUTE,275,320,150,56,CHALK,pause?BELL:PAUSE,16,pause?"恢复提醒":"暂停提醒");
 summary();
 circle(38,649,5,wasSaved?0x5caa86:0xe97957);
 left(53,649,13,SOFT,0,!wasSaved?"无法保存本机数据":onPC()?"关闭窗口后，将在系统托盘继续提醒":"体验版需保持页面打开，后台计时可能延迟");
 textKey(TEST,692,649,90,BELL,"模拟来电");line(801,641,801,656,LINE,1);
 textKey(INFO,831,649,93,INFOICON,"练习说明");
}
void sheet(str name,int canSave){
 card(28,77,900,551,24,CHALK);
 mini(BACK,75,124,LEFT,1,"返回");
 left(109,123,24,INK,1,name);
 if(canSave)button(SAVE,768,102,127,42,YELLOW,CHECK,16,"保存");
 line(58,165,898,165,LINE,1);
}
void spinner(int idx,int x,int y,int w,str text){
 int clockField=idx==START || idx==END || idx==QSTART || idx==QEND;
 edge(x,y-19,w,38,11,clockField && over(TIMEFIELD+idx)?LAV:WHITE);
 if(clockField)area(TIMEFIELD+idx,x+39,y-20,w-78,40,idx==START?"有效开始时间":idx==END?"有效结束时间":idx==QSTART?"免打扰开始时间":"免打扰结束时间");
 int a=CHANGE+idx*2;
 if(over(a))rr(x+2,y-17,34,34,9,YELLOW);
 if(over(a+1))rr(x+w-36,y-17,34,34,9,YELLOW);
 icon(MINUS,x+19,y,INK);icon(PLUS,x+w-19,y,INK);
 mid(x+divi(w,2),y,15,INK,1,text);
 area(a,x,y-20,39,40,"减少");area(a+1,x+w-39,y-20,39,40,"增加");
}
void toggle(int id,int x,int y,int state,str title){
 edge(x,y-13,50,26,13,state?GREEN:GRAY);
 circle(x+(state?36:14),y,9,INK);
 if(over(id))circle(x+(state?36:14),y,3,WHITE);
 area(id,x-6,y-20,62,40,title);
}
void choice(int id,int x,int y,int w,int h,str t,int on){
 edge(x,y,w,h,12,over(id)?LAV:on?YELLOW:WHITE);
 mid(x+divi(w,2),y+divi(h,2),16,INK,1,t);area(id,x,y,w,h,t);
}
void settings(){
 sheet("来电设置",1);
 choice(FIXEDBTN,62,187,202,42,"指定时间",p[FIXED]);
 choice(EVERYBTN,277,187,202,42,"间隔提醒",!p[FIXED]);
 if(p[FIXED]){
  left(62,259,15,INK,1,"来电时间");
  right(477,259,13,SOFT,0,"点击时间可修改或删除");
  for(int i=0;i<6;i++){
   int x=62+i%3*142;
   int y=281+divi(i,3)*53;
   if(i<p[TIMES]){
    int key=PICK+i;
    edge(x,y,131,43,11,over(key)?YELLOW:LAV);
    mid(x+56,y+22,20,INK,2,hm(p[FIRSTTIME+i]));icon(RIGHT,x+110,y+21,INK);
    area(key,x,y,131,43,hm(p[FIRSTTIME+i]));
   }else if(i==p[TIMES]){
    edge(x,y,131,43,11,over(ADDTIME)?YELLOW:CHALK);icon(PLUS,x+31,y+21,INK);
    left(x+52,y+21,15,INK,1,"添加");area(ADDTIME,x,y,131,43,"添加时间");
   }else rr(x,y,131,43,11,0xf6f5f0);
  }
 }else{
  left(62,273,16,INK,1,"来电间隔");
  edge(187,250,291,46,12,over(INTERVALEDIT)?YELLOW:LAV);
  mini(CHANGE+INTERVAL*2,211,273,MINUS,0,"减少一分钟");
  mini(CHANGE+INTERVAL*2+1,452,273,PLUS,0,"增加一分钟");
  mid(332,273,16,INK,1,duration(intervalSec()));
  area(INTERVALEDIT,231,250,201,46,"自定义来电间隔");
  left(62,298,12,SOFT,0,"点数字直接输入");
  left(62,320,15,INK,1,"有效时段");right(477,320,13,SOFT,0,"点时间可修改，起止相同表示全天");
  spinner(START,62,360,181,hm(p[START]));mid(271,360,14,SOFT,0,"至");spinner(END,298,360,180,hm(p[END]));
 }
 left(62,409,16,INK,1,"重复日期");
 for(int i=0;i<7;i++){
  int x=62+i*61;
  int on=p[DAYS]&(1<<i);
  edge(x,431,50,38,11,over(WEEK+i)?LILAC:on?YELLOW:WHITE);
  mid(x+25,450,15,INK,1,weekday(i+5));area(WEEK+i,x,431,50,38,weekday(i+5));
 }
 left(62,507,16,INK,1,"免打扰时段");toggle(QUIETKEY,428,507,p[QUIET],"免打扰");
 if(p[QUIET]){
  spinner(QSTART,62,560,181,hm(p[QSTART]));mid(271,560,14,SOFT,0,"至");spinner(QEND,298,560,180,hm(p[QEND]));
 }else left(62,552,14,SOFT,0,"开启后，午休等时段内不会收到来电。");
 line(505,196,505,588,LINE,1);
 left(538,209,17,INK,1,"来电铃声");toggle(RINGKEY,841,209,p[RING],"来电铃声");
 left(538,263,16,INK,1,"默认延后");
 edge(674,244,217,38,11,over(DELAYEDIT)?YELLOW:LAV);
 mid(771,263,15,INK,1,duration(p[DELAYSEC]));icon(RIGHT,870,263,INK);
 area(DELAYEDIT,668,242,226,42,"默认延后");
 left(538,315,17,INK,1,"跟练声音");toggle(SOUNDKEY,841,315,p[SOUND],"跟练声音");

 left(538,367,17,INK,1,"低调模式");toggle(PRIV,841,367,p[PRIVATE],"低调模式");
 left(538,401,14,SOFT,0,"来电时隐藏角色和练习内容。");
 left(538,448,17,INK,1,"达标后当天停提醒");toggle(CAPKEY,841,448,p[CAP],"达标后停提醒");
 if(onPC()){
  left(538,509,17,INK,1,"开机自启");toggle(AUTO,841,509,boot,"开机自启");
  left(538,542,14,SOFT,0,"登录后在托盘启动，此项立即生效。");
  textKey(APPQUIT,788,591,99,POWER,"退出程序");
 }else{
  rr(536,487,354,98,14,LAV);
  left(554,518,16,INK,1,"浏览器体验版");
  left(554,553,14,INK,0,"请保持页面打开，后台来电可能延迟。");
 }
}
str editLabel(){
 if(!digitsIn)return hm(timeVal);
 if(digitsIn==1)return fmt("#_:__",typed,0,0);
 if(digitsIn==2)return fmt("@:__",typed,0,0);
 if(digitsIn==3)return fmt("@:#_",divi(typed,10),typed%10,0);
 return fmt("@:@",divi(typed,100),typed%100,0);
}
void timeEditor(){
 sheet(timeIndex==TIMEFIELD+START?"有效时段 · 开始时间":timeIndex==TIMEFIELD+END?"有效时段 · 结束时间":timeIndex==TIMEFIELD+QSTART?"免打扰 · 开始时间":timeIndex==TIMEFIELD+QEND?"免打扰 · 结束时间":timeIndex==p[TIMES]?"添加来电时间":"修改来电时间",0);
 left(62,213,17,INK,1,"24 小时制");
 rr(62,252,408,196,19,LAV);
 mini(HOURUP,186,288,UPICON,1,"增加小时");mini(MINUP,343,288,UPICON,1,"增加分钟");
 mini(HOURDOWN,186,411,DOWN,1,"减少小时");mini(MINDOWN,343,411,DOWN,1,"减少分钟");
 mid(266,350,87,INK,2,editLabel());
 left(62,488,15,SOFT,0,"用键盘或右侧数字键输入 4 位时间。");
 left(62,522,15,SOFT,0,"例如，输入 0905 表示早上 9 点 05 分。");
 if(timeIndex<p[TIMES] && p[TIMES]>1)textKey(DELTIME,64,579,139,MINUS,"删除这个时间");
 for(int i=0;i<12;i++){
  int x=535+i%3*123;int y=201+divi(i,3)*70;
  int k=i==9?EMPTYTIME:i==10?NUMKEY:i==11?DIGBACK:NUMKEY+i+1;
  choice(k,x,y,111,56,i==9?"清空":i==11?"退格":fmt("#",i==10?0:i+1,0,0),0);
 }
 button(PUTTIME,535,504,354,59,YELLOW,CHECK,19,"确定时间");
 mid(712,594,13,SOFT,0,"返回来电设置后，点右上角保存生效");
}
void plan(){
 sheet("练习方案",1);
 choice(TRACKBTN,63,190,211,46,"肛铁侠 · 57 拍",p[SYNC]);
 choice(CUSTOMBTN,288,190,211,46,"自定义秒数",!p[SYNC]);
 if(p[SYNC]){
  for(int i=0;i<3;i++){
   int y=281+i*66;
   rr(63,y-19,50,38,10,i==0?MINT:i==1?LAV:BLUSH);
   mid(88,y,17,INK,2,fmt("@",i+1,0,0));
   left(130,y,17,INK,1,i==0?"匀速唤醒":i==1?"变速接力":"长短组合");
   right(496,y,15,INK,0,i==0?"10 拍  /  10 秒":i==1?"21 拍  /  20 秒":"26 拍  /  25 秒");
  }
  left(64,457,14,SOFT,0,"绿条到线时轻提，金条期间保持，粉色提示放松。");
 }else{
  for(int i=0;i<3;i++){
   int x=63+i*150;int chosen=p[HOLD]==(i==0?2:i==1?3:5) && p[REST]==(i==0?4:i==1?5:8) && p[REPS]==4+2*i;
   choice(LITE+i,x,255,136,39,i==0?"轻松入门":i==1?"日常节奏":"慢速节奏",chosen);
  }
  for(int i=0;i<3;i++){
   int y=331+i*59;int idx=HOLD+i;
   left(64,y,17,INK,1,i==0?"收缩时长":i==1?"放松时长":"每组次数");
   spinner(idx,303,y,194,fmt(i<2?"# 秒":"# 次",p[idx],0,0));
  }
 }
 line(63,483,496,483,LINE,1);
 left(64,522,17,INK,1,"每日目标");spinner(GOAL,303,522,194,fmt("# 组",p[GOAL],0,0));
 rr(537,190,358,353,19,LAV);pic(6,552,206,328,182);
 mid(716,436,23,INK,1,fmt("每组 # 秒",totalTime(),0,0));
 mid(716,487,15,INK,0,p[SYNC]?"另有 3 秒准备，接听后自动跟练":"收缩时握拳，放松时双手落回桌面");
 left(64,586,14,SOFT,0,"按舒适程度选择节奏。不用勉强跟上每拍，来不及放松时可以跳过。");
}
void history(){
 sheet("练习记录",0);
 if(historyOffset<357)mini(OLDER,694,124,LEFT,1,"前七天");
 if(historyOffset>0)mini(NEWER,873,124,RIGHT,1,"后七天");
 mid(783,124,15,INK,1,historyOffset?fmt("# 到 # 天前",historyOffset+6,historyOffset,0):"最近 7 天");
 int all=0;int sec=0;int reps=0;int maxSets=1;
 for(int i=0;i<7;i++){
  int d=day()-historyOffset-i;
  all+=count(d,1);sec+=count(d,3);reps+=count(d,2);maxSets=hi(maxSets,count(d,1));
 }
 for(int i=0;i<3;i++){
  int x=65+i*279;
  rr(x,190,267,98,14,i==0?YELLOW:i==1?LAV:MINT);
  left(x+23,215,14,INK,1,i==0?"完成组数":i==1?"收缩次数":"总练习时长");
  left(x+23,255,24,INK,1,i==0?fmt("# 组",all,0,0):i==1?fmt("# 次",reps,0,0):duration(sec));
 }
 if(!all)mid(480,366,16,SOFT,0,"这七天还没有打卡记录");
 line(68,483,886,483,LINE,1);
 for(int i=0;i<7;i++){
  int d=day()-historyOffset-6+i;
  int n=count(d,1);
  int h=divi(122*n,maxSets);
  int cx=127+i*117;
  if(n)edge(cx-26,482-h,52,h,lo(9,divi(h,2)),d==day()?YELLOW:LILAC);
  else rr(cx-26,477,52,5,3,GRAY);
  mid(cx,458-h,16,n?INK:SOFT,1,fmt("# 组",n,0,0));
  mid(cx,510,15,INK,1,d==day()?"今天":dateStr(d,-1));
  mid(cx,536,13,SOFT,0,weekday(d));
 }
 left(66,590,14,SOFT,0,"可查看本机最近 52 周的记录，时长包含放松时间。");
 textKey(CLEAR,819,590,69,0,"清空记录");
}
void guide(){
 sheet("练习说明",0);
 for(int i=0;i<3;i++){
  int y=216+i*93;
  edge(66,y-14,37,36,12,i==0?YELLOW:i==1?LILAC:GREEN);
  mid(84,y+4,18,INK,1,fmt("#",i+1,0,0));
  left(122,y,18,INK,1,i==0?"找个舒服的姿势":i==1?"绿条轻提，金条保持":"粉色提示，慢慢放松");
  left(122,y+38,15,SOFT,0,i==0?"坐稳或躺下，自然呼吸。提示动作只为方便跟拍。":i==1?"像忍住排气一样轻轻收紧肛门周围的肌肉，别憋气。":"放开用力的肌肉，充分休息，再跟随提示进入下一次。");
 }
 pic(9,641,200,214,214);
 rr(65,477,824,111,15,BLUSH);
 left(86,508,16,INK,1,"感觉不舒服就停下来，无需勉强达标。");
 left(86,541,14,INK,0,"若有盆底疼痛、持续紧绷或正在术后恢复，请先咨询医生或盆底康复治疗师。");
 left(86,566,13,SOFT,0,"参考资料：美国 NIDDK「Kegel Exercises」及英国 NHS 盆底肌练习指引。");
}
void choosePause(){
 sheet("暂停提醒",0);
 pic(2,344,160,270,270);
 mid(480,459,22,INK,1,"今天想让小黄休息多久？");
 textKey(PAUSEEDIT,409,597,165,CLOCK,"自定义暂停时长");
 for(int i=0;i<4;i++)button(i==0?HALF:i==1?HOUR:i==2?TODAY:FOREVER,90+i*198,514,181,53,i==0?YELLOW:CHALK,0,16,i==0?"30 分钟":i==1?"1 小时":i==2?"今天不再提醒":"直到手动恢复");
}
void confirmClear(){
 sheet("清空记录",0);pic(4,410,212,140,140);
 mid(480,397,22,INK,1,"确认清空这台电脑上的全部练习记录？");
 mid(480,439,15,SOFT,0,"清空后无法恢复，提醒设置和练习方案会保留。");
 button(CANCEL,295,497,169,53,YELLOW,0,16,"取消");button(ERASE,492,497,169,53,BLUSH,0,16,"确认清空");
}
void tempoBoard(int x,int y,int t,int active,int accent){
 int cx=x+171;
 rect(x,y,342,265,14,0x1b1b24,0x46434b,1);
 int top=y+15;
 int floorY=y+224;
 int shade=0x302e3d;
 rr(cx-72,top,144,230,0,shade);
 tri(cx-72,top,cx-72,top+230,cx-153,top+230,shade);
 tri(cx+72,top,cx+72,top+230,cx+153,top+230,shade);
 line(cx-72,top,cx-153,top+230,0x73658a,2);
 line(cx+72,top,cx+153,top+230,0x73658a,2);
 line(cx,top,cx,top+230,0x73658a,1);
 for(int i=0;i<6;i++){
  int v=(i*38+divi(t+6000,7))%228;
  int w=70+divi(v*80,230);line(cx-w,top+v,cx+w,top+v,0x413d4c,1);
 }
 for(int i=-1;i<=1;i+=2){
  int hit=cx+i*75;
  rr(hit-66,floorY-13,132,26,10,active?accent:0x716578);
  rr(hit-60,floorY-8,120,16,7,active?WHITE:0x24212b);
 }
 for(int j=56;j>=0;j--){
  int dt=beatAt[j]-t;
  int d=beatLen[j];
  int longNote=d>=1000;
  if(dt>1700 || dt<-(longNote?d:65))continue;
  int off=limit(dt,0,1700);int endOff=limit(dt+d,0,1700);
  int yy=floorY-divi(off*203,1700);
  int ey=floorY-divi(endOff*203,1700);
  int w=135-divi(off*71,1700);int ew=135-divi(endOff*71,1700);
  int c=longNote?YELLOW:GREEN;
  for(int k=-1;k<=1;k+=2){
   int edgeX=cx+7*k;
   if(longNote){
    rr(k<0?edgeX-ew:edgeX,ey,ew,hi(1,yy-ey),1,0xd9ab47);
    tri(edgeX+k*ew,ey,edgeX+k*ew,yy,edgeX+k*w,yy,0xd9ab47);
    line(edgeX+divi(k*w,2),yy,edgeX+divi(k*ew,2),ey,0xffec9d,5);
   }
   int leftX= k<0?edgeX-w:edgeX;
   rr(leftX,yy-7,w,17,8,0x16151b);
   rr(leftX,yy-9,w,16,8,c);
   rr(leftX+6,yy-6,w-12,4,2,0xf7ffe8);
  }
 }
 if(active){cross(cx-147,floorY-12,6,accent,2);cross(cx+147,floorY-12,6,accent,2);}
}
void practice(){
 int finish=page==FINISH;
 int live=!paused && stage>0;
 int holding=live && (stage==3 || (!p[SYNC] && stage==1 && p[HOLD]*1000-remain>=500));
 int active=live && (stage==1 || stage==3);
 int col=paused?LILAC:stage==0?YELLOW:holding?YELLOW:stage==1?GREEN:0xff9dbd;
 int frame=finish?8:paused || stage==0 || stage==2?5:holding?7:6;
 int bg=0x1a191f;int mutedText=0xc4bdcb;
 card(28,77,900,543,24,bg);
 if(finish){
  pic(8,360,143,535,296);
  left(69,176,16,GREEN,1,"通话结束  /  已自动打卡");
  left(66,242,33,YELLOW,1,sets()>=p[GOAL]?"今日目标达成！":"一组完成！");
  left(68,305,19,WHITE,1,fmt("本组 # 次  ·  # 秒",repsPerSet(),totalTime(),0));
  left(68,350,16,mutedText,0,fmt("今天已完成 # / # 组",sets(),p[GOAL],0));
  left(68,409,15,mutedText,0,"放松一下，小黄也要下班了。");
  button(BACK,351,502,254,59,YELLOW,CHECK,18,"已打卡，返回");
  return;
 }
 circle(67,116,6,paused?ORANGE:GREEN);
 left(83,116,17,WHITE,1,p[SYNC]?"肛铁侠  /  节奏跟练":"肛铁侠  /  自定义跟练");
 int elapsed=p[SYNC]?beatMs:((rep-1)*(p[HOLD]+p[REST])+(stage==1?p[HOLD]:stage==2?p[HOLD]+p[REST]:0))*1000-(stage?remain:0);
 elapsed=limit(elapsed,0,totalTime()*1000);
 right(892,116,16,mutedText,1,paused?"已暂停":stage==0?"已接通  ·  准备中":fmt("通话中    @:@",divi(elapsed,60000),divi(elapsed,1000)%60,0));
 int lastFrame=frame;
 int since=100;
 if(p[SYNC] && live && rep>0){
  since=beatMs-beatAt[rep-1];
  if(active)lastFrame=5;
  else{since-=beatLen[rep-1];lastFrame=beatLen[rep-1]>=1000?7:6;}
 }
 if(since>=0 && since<70 && frame!=lastFrame){
  pic(lastFrame,56,151,483,267);
  blendPic(frame,56,151,483,267,limit(55+divi(since*200,70),0,255));
 }else pic(frame,56,151,483,267);
 rect(56,151,483,267,3,-1,0x675538,2);
 str cmd=paused?"已暂停":stage==0?"准备":holding?"保持":stage==1?"轻提":"放松";
 left(79,214,36,col,1,cmd);
 if(paused)left(82,269,17,WHITE,1,"歇一歇");
 else if(stage==0 || !p[SYNC])left(81,278,46,WHITE,2,fmt("#",divi(remain+999,1000),0,0));
 else if(holding)left(81,270,17,WHITE,1,fmt("还剩 #.# 秒",divi(remain+99,1000),divi(remain+99,100)%10,0));
 else left(81,270,16,WHITE,1,active?"向上轻提":"自然呼吸");
 if(active){sparkle(476,187,15,col);sparkle(497,212,10,WHITE);}
 if(p[SYNC]){
  tempoBoard(554,151,stage==0?beatMs-remain:beatMs,active,col);
  left(59,457,18,WHITE,1,beatMs<10000?"01   匀速唤醒":beatMs<30000?"02   变速接力":"03   长短组合");
  right(535,457,17,WHITE,1,fmt("# / 57 拍    ·    剩余 # 秒",rep,divi(55999-beatMs,1000),0));
  for(int i=0;i<3;i++){
   int x=554+117*i;int c=i==0?GREEN:i==1?YELLOW:0xff9dbd;
   int on=i==0?active && !holding:i==1?holding:live && stage==2;
   rect(x,440,108,44,13,on?c:0x292830,c,1);
   mid(x+54,462,17,on?INK:c,1,i==0?"轻提":i==1?"保持":"放松");
  }
 }else{
  rr(554,151,342,267,16,0x302e3d);
  mid(725,207,18,mutedText,1,"本组进度");mid(725,279,40,col,1,fmt("第 # / # 次",rep,p[REPS],0));
  mid(725,360,17,WHITE,1,fmt("收缩 # 秒  ·  放松 # 秒",p[HOLD],p[REST],0));
  left(59,457,17,WHITE,1,active?"轻轻收紧，保持呼吸。":"放松身体，自然呼吸。");
  right(892,458,16,mutedText,1,fmt("剩余 # 秒",divi(totalTime()*1000-elapsed+999,1000),0,0));
 }
 int maxw=p[SYNC]?479:831;
 rr(58,481,maxw,8,4,0x48444d);
 int done=divi(maxw*elapsed,totalTime()*1000);
 if(done>0)rr(58,481,done,8,4,GREEN);
 left(58,552,15,mutedText,0,paused?"暂停超过 10 分钟将结束本次练习。":p[SYNC]?"绿条到线轻提，金条保持，粉色时放松。":"跟随小黄的手势和倒计时练习。");
 button(BREAK,503,523,174,55,YELLOW,paused?PLAY:PAUSE,17,paused?"继续跟练":"暂停");
 int fill=over(STOP)?0xe14242:0xf04c46;
 rr(695,523,198,56,14,fill);pic(10,724,534,31,31);
 left(767,551,17,WHITE,1,"结束通话");area(STOP,695,523,198,56,"结束通话");
 left(45,649,14,SOFT,0,"空格键暂停或继续。来不及放松可跳过，感到不适请停止。");
}
void durationForm(){
 rr(0,0,506,500,0,CHALK);
 rect(1,1,504,498,15,-1,INK,2);
 str title=durMode==INTERVALEDIT?"来电间隔":durMode==DELAYEDIT?"默认延后":durMode==ONCEEDIT?"下次来电倒计时":durMode==PAUSEEDIT?"暂停多久？":"多久后再响？";
 edge(22,18,36,36,12,YELLOW);icon(CLOCK,40,36,INK);
 left(72,36,21,INK,1,title);
 mini(DURCANCEL,467,36,CLOSE,0,"取消");
 int val=durValue();
 str mins=fmt("#",durMin,0,0);
 int size=40;while(size>22 && measure(mins,size,2)>155)size-=2;
 edge(22,73,235,77,14,!durFocus?LAV:WHITE);
 mid(115,111,size,INK,2,mins);left(202,116,15,INK,1,"分钟");
 edge(270,73,141,77,14,durFocus?LAV:WHITE);
 mid(327,111,40,INK,2,fmt("@",durSec,0,0));left(376,116,15,INK,1,"秒");
 area(MINFIELD,22,73,235,77,"分钟");area(SECFIELD,270,73,141,77,"秒");
 mini(DURPLUS,458,90,PLUS,1,"加一");mini(DURMINUS,458,133,MINUS,1,"减一");
 for(int i=0;i<4;i++){
  int id=QUICKA+i;
  int sec=i==0?30:i==1?60:i==2?600:1800;
  int x=23+i*118;
  rr(x,165,106,35,10,val==sec?MINT:over(id)?YELLOW:GRAY);
  mid(x+53,182,14,INK,1,duration(sec));area(id,x,165,106,35,duration(sec));
 }
 for(int i=0;i<12;i++){
  int x=24+i%3*157;int y=216+divi(i,3)*46;
  int id=i==9?EMPTYTIME:i==10?NUMKEY:i==11?DIGBACK:NUMKEY+i+1;
  choice(id,x,y,144,38,i==9?"清空":i==11?"退格":fmt("#",i==10?0:i+1,0,0),0);
 }
 str msg=durMode==CUSTOMDEFER && preview?"模拟来电仅供预览，不改变实际日程":durMode==INTERVALEDIT || durMode==DELAYEDIT?"确定后，点来电设置右上角的「保存」生效":durMode==PAUSEEDIT?"从现在起暂停，之后恢复原有计划":"仅调整下一次来电，之后按原有计划提醒";
 if(durError || val<=0)msg=durError==2 || durSec>59?"秒数应在 0 到 59 之间":val==0?"请输入至少 1 秒的时长":"时长超过系统可计时范围，请缩短";
 else if(durMode==ONCEEDIT || (durMode==CUSTOMDEFER && !preview)){
  if(edited)swapDraft();
  int actual=nextAllowed(now+val);
  if(edited)swapDraft();
  if(actual!=now+val)msg="已避开非提醒时段，将顺延到下个可用时间";
 }
 mid(253,411,14,durError || val<=0?0xb73e24:SOFT,0,msg);
 button(DURAPPLY,24,436,455,45,YELLOW,CHECK,17,durMode==ONCEEDIT?"开始倒计时":durMode==CUSTOMDEFER?"确认延后":durMode==PAUSEEDIT?"开始暂停":"确定时长");
}
void popup(){
 if(durMode){durationForm();return;}
 if(edited)swapDraft();
 rr(0,0,506,144,0,0x35333b);
 int pulse=divi(absolute(moveMs%1200-600),140);
 circle(59,72,41+pulse,0x524f5e);
 if(!p[PRIVATE])pic(9,20,33,78,78);
 else{circle(59,72,38,0x585463);icon(CLOCK,59,72,WHITE);}
 left(116,40,23,WHITE,1,p[PRIVATE]?"休息一下":"肛铁侠");
 if(preview){rr(219,28,52,24,7,0x595663);mid(245,40,13,WHITE,1,"预览");}
 left(116,75,15,0xe6e2ec,0,p[PRIVATE]?"正在呼叫…":p[SYNC]?"邀请你跟练 57 拍":fmt("邀请你跟练 # 次",p[REPS],0,0));
 str label=p[DELAYSEC]<60?fmt("# 秒后",p[DELAYSEC],0,0):p[DELAYSEC]%60?fmt("# 分 @ 秒后",divi(p[DELAYSEC],60),p[DELAYSEC]%60,0):fmt("# 分钟后",divi(p[DELAYSEC],60),0,0);
 if(measure(label,14,1)>99)label="默认延后";
 left(116,111,14,over(DEFER)?YELLOW:0xeeeaf6,1,label);area(DEFER,108,92,104,39,"按默认时长延后");
 rr(217,96,70,31,10,over(CUSTOMDEFER)?WHITE:YELLOW);
 mid(252,111,14,INK,1,"自定义");area(CUSTOMDEFER,214,91,77,42,"自定义延后");
 for(int i=0;i<2;i++){
  int x=345+100*i;
  int id=i?TRAIN:SKIP;
  int colour=i?0x3acb6e:0xff514c;
  if(i)circle(x,58,33+pulse,0x3c634d);
  circle(x,58,over(id)?35:32,colour);
  pic(10+i,x-18,39,36,36);
  mid(x,112,15,WHITE,1,i?"接听":"挂断");
  area(id,x-41,16,82,116,i?"接听":"挂断");
 }
 if(edited)swapDraft();
}

void paint(){
 header();
 if(page==HOME)dashboard();
 if(page==SESSION || page==FINISH)practice();
 if(page==SETTINGS)settings();
 if(page==CLOCKEDIT)timeEditor();
 if(page==PLAN)plan();
 if(page==HISTORY)history();
 if(page==HELP)guide();
 if(page==PAUSEBOX)choosePause();
 if(page==CLEARBOX)confirmClear();
 if(toastEnd>now){
  int w=measure(toastText,15,1)+54;
  rr(480-divi(w,2),580,w,43,19,INK);
  mid(480,601,15,WHITE,1,toastText);
 }
 rect(0,0,960,680,0,-1,0xbebdb6,1);
}
