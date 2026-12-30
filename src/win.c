#include "winapi.h"
static int storeData(void),monotonic(void),bootValue(void),setBoot(int);
static void quitApp(void),hideApp(int),showApp(void),nativePopup(int),chime(int);
static void startRing(void),stopSound(void),startTrack(int,int);
static int divi(int x,int y){return x/y;}
static int absolute(int a){return a<0?-a:a;}
static int onPC(void){return 1;}
#include "common.h"

#define ROOT ((H)(IP)(int)0x80000001)
#define RUNPATH L"Software\\Microsoft\\Windows\\CurrentVersion\\Run"
#define DATAPATH L"Software\\TiYiTiDesktop"
#define APPNAME L"肛铁侠"
#define CLASSNAME L"TiYiTiWindow231"
#define RESTOREMSG 0x8012
#define TRAYMSG 0x8013
#define OFFSET 13222310400ULL
static H homeWin,popWin,instance,preclude,ico,arrow,hand,dc,images[12],streams[12],fonts[3][128];
static U taskbar;
static int scale=100,hasTray,exitNow;
static UP gdipToken;
static Tray tray;
static W runCmd[1200],readRun[1200];
static int commandLength;
typedef struct {int id,x,y,w,h;} Region;
typedef struct {Region hit[70];int n,w,h;} Layout;
static Layout homeLayout,popLayout,*current;
static int focusId,mouseId,mouseOn;
static int clockSeconds(void){
 Civil c;UP ft=0;GetLocalTime(&c);SystemTimeToFileTime(&c,&ft);
 return (int)(ft/10000000ULL-OFFSET);
}
static int monotonic(void){return (int)(GetTickCount64()%1800000000);}
static int storeData(void){
 static int persist[SIZE];
 for(int i=0;i<SIZE;i++)persist[i]=p[i];
 if(edited)for(int i=INTERVAL;i<LOG;i++)if(cfg(i))persist[i]=copyplan[i];
 return !RegSetKeyValueW(ROOT,DATAPATH,L"State21",3,persist,sizeof(persist));
}
static int bootValue(void){
 if(!commandLength)return 0;
 U bytes=sizeof(readRun);
 if(RegGetValueW(ROOT,RUNPATH,L"TiYiTiDesktop",2,0,readRun,&bytes))return 0;
 if(bytes!=2u*(commandLength+1))return 0;
 for(int i=0;i<commandLength;i++)if(readRun[i]!=runCmd[i])return 0;
 return 1;
}
static int setBoot(int on){
 if(on){
  if(!commandLength || RegSetKeyValueW(ROOT,RUNPATH,L"TiYiTiDesktop",1,runCmd,2*(commandLength+1)))return -1;
 }else if(RegDeleteKeyValueW(ROOT,RUNPATH,L"TiYiTiDesktop"))return -1;
 return bootValue();
}
static void prepareRun(void){
 U n=GetModuleFileNameW(0,runCmd+1,1100);
 if(n && n<1100){
  runCmd[0]='"';WS tail=L"\" /tray";int i=0;
  while(tail[i]){runCmd[n+1+i]=tail[i];i++;}
  commandLength=n+1+i;runCmd[commandLength]=0;
 }
}
static int hiddenStart(void){
 WS a=GetCommandLineW();int n=0;while(a[n])n++;
 if(n<6)return 0;
 for(int i=0;i<6;i++)if(a[n-6+i]!=L" /tray"[i])return 0;
 return 1;
}
static str fmt(str pattern,int a,int b,int c){
 static char buffer[32][160];static U ix;
 char* out=buffer[(ix++)&31];int at=0;int values[3]={a,b,c};int k=0;
 while(*pattern && at<140){
  char t=*pattern++;
  if((t=='#'||t=='@')&&k<3){
   char num[14];int n=0,value=values[k++];
   if(value<0){out[at++]='-';value= -value;}
   do{num[n++]=(char)('0'+value%10);value/=10;}while(value>0);
   if(t=='@' && n<2)out[at++]='0';
   while(n)out[at++]=num[--n];
  }else out[at++]=t;
 }
 out[at]=0;return out;
}
static str dateStr(int d,int m){
 UP ft=((UP)d*86400+OFFSET)*10000000ULL;
 Civil c;FileTimeToSystemTime(&ft,&c);
 if(m<0)return fmt("@/@",c.month,c.day,0);
 static char join[50];str a=fmt("@/@",c.month,c.day,0);str b=fmt("@:@",m/60,m%60,0);
 int i=0;while(*a)join[i++]=*a++;join[i++]=' ';while(*b)join[i++]=*b++;join[i]=0;return join;
}
static int wide(str s,W *out,int sz){
 int z=MultiByteToWideChar(65001,0,s,-1,out,sz);return z?z-1:0;
}
static U rgb(int c){return (c&0xff00)|((c>>16)&255)|((c&255)<<16);}
static H getFont(int size,int weight){
 if(size<1||size>127)size=16;
 H *font=&fonts[weight][size];
 if(!*font)*font=CreateFontW(-size*2,0,0,0,weight?700:400,0,0,0,1,0,0,4,0,weight==2?L"Arial":L"Microsoft YaHei UI");
 return *font;
}
static int measure(str s,int size,int weight){
 W text[300];int n=wide(s,text,300);Pt extent={0,0};
 H old=SelectObject(dc,getFont(size,weight));
 GetTextExtentPoint32W(dc,text,n,&extent);SelectObject(dc,old);
 return (extent.x+1)/2;
}
static void label(int x,int y,int size,int c,int b,int align,str s){
 W text[300];int n=wide(s,text,300);
 int xs=align==0?x:align==1?x-550:x-1100;
 Rect box={xs*2,y*2-200,(xs+1100)*2,y*2+200};
 H old=SelectObject(dc,getFont(size,b));SetTextColor(dc,rgb(c));
 DrawTextW(dc,text,n,&box,0x824|align);SelectObject(dc,old);
}
static void shape(int t,int x,int y,int w,int h,int r,int color,int edge,int k){
 H pen=edge<0?GetStockObject(8):CreatePen(0,k*2,rgb(edge));
 H brush=color<0?GetStockObject(5):CreateSolidBrush(rgb(color));
 H oldP=SelectObject(dc,pen),oldB=SelectObject(dc,brush);
 int l=x*2,top=y*2,rt=(x+w)*2,bt=(y+h)*2;
 if(t)Ellipse(dc,l,top,rt,bt);
 else if(r>0)RoundRect(dc,l,top,rt,bt,r*4,r*4);
 else Rectangle(dc,l,top,rt,bt);
 SelectObject(dc,oldP);SelectObject(dc,oldB);
 if(edge>=0)DeleteObject(pen);
 if(color>=0)DeleteObject(brush);
}
static void rect(int x,int y,int w,int h,int r,int color,int edge,int k){shape(0,x,y,w,h,r,color,edge,k);}
static void ellipse(int x,int y,int w,int h,int color,int edge,int k){shape(1,x,y,w,h,0,color,edge,k);}
static void line(int x,int y,int x2,int y2,int c,int k){
 H pen=CreatePen(0,k*2,rgb(c));H old=SelectObject(dc,pen);
 MoveToEx(dc,x*2,y*2,0);LineTo(dc,x2*2,y2*2);SelectObject(dc,old);DeleteObject(pen);
}
static void tri(int x,int y,int x2,int y2,int x3,int y3,int c){
 H br=CreateSolidBrush(rgb(c));H oldB=SelectObject(dc,br);H oldP=SelectObject(dc,GetStockObject(8));
 Pt pts[3]={{x*2,y*2},{x2*2,y2*2},{x3*2,y3*2}};
 Polygon(dc,pts,3);SelectObject(dc,oldP);SelectObject(dc,oldB);DeleteObject(br);
}
static void pic(int n,int x,int y,int w,int h){
 H graph=0;
 if(images[n] && !GdipCreateFromHDC(dc,&graph)){
  GdipSetInterpolationMode(graph,7);GdipDrawImageRectI(graph,images[n],x*2,y*2,w*2,h*2);GdipDeleteGraphics(graph);
 }
}
static void blendPic(int n,int x,int y,int w,int h,int opacity){
 H parent=dc;H layer=CreateCompatibleDC(parent);H bitmap=CreateCompatibleBitmap(parent,w*2,h*2);
 if(layer && bitmap){
  H old=SelectObject(layer,bitmap);dc=layer;pic(n,0,0,w,h);dc=parent;
  AlphaBlend(dc,x*2,y*2,w*2,h*2,layer,0,0,w*2,h*2,((U)opacity)<<16);
  SelectObject(layer,old);
 }else pic(n,x,y,w,h);
 if(layer)DeleteDC(layer);
 if(bitmap)DeleteObject(bitmap);
}
static void area(int id,int x,int y,int w,int h,str hint){
 (void)hint;
 if(current->n<70)current->hit[current->n++]=(Region){id,x,y,w,h};
}
#include "paint.h"

extern const B sessionWav[],ringWav[];
static void stopSound(void){PlaySoundW(0,0,0);}
static void startRing(void){PlaySoundW((WS)ringWav,0,15);}
static void writeLE(B* a,U n){for(int i=0;i<4;i++)a[i]=(B)(n>>(i*8));}
static void startTrack(int pre,int elapsed){
 static B slice[2784044];
 pre=limit(pre,0,3000);elapsed=limit(elapsed,0,55000);
 int n1=pre*48,n2=(55000-elapsed)*48;
 if(n1+n2==0)return;
 if(pre==3000 && elapsed==0){PlaySoundW((WS)sessionWav,0,7);return;}
 for(int i=0;i<44;i++)slice[i]=sessionWav[i];
 writeLE(slice+4,36+n1+n2);writeLE(slice+40,n1+n2);
 for(int i=0;i<n1;i++)slice[44+i]=sessionWav[44+(3000-pre)*48+i];
 for(int i=0;i<n2;i++)slice[44+n1+i]=sessionWav[44+(3000+elapsed)*48+i];
 PlaySoundW((WS)slice,0,7);
}
static void chime(int n){
 // A short decaying triangle-wave cue, 22050 Hz mono PCM.
 static B wave[4][4454];
 B *b=wave[n];
 if(!b[0]){
  const B head[44]={'R','I','F','F',94,17,0,0,'W','A','V','E','f','m','t',' ',16,0,0,0,1,0,1,0,34,86,0,0,68,172,0,0,2,0,16,0,'d','a','t','a',58,17,0,0};
  for(int i=0;i<44;i++)b[i]=head[i];
  int hz=n==0?740:n==1?645:n==2?412:990;
  for(int i=0;i<2205;i++){
   int x=(i*hz)%22050;
   int sample=((absolute(x-11025)-5512)*lo(2205-i,i*22))/2205;
   b[i*2+44]=(B)sample;b[i*2+45]=(B)(sample>>8);
  }
 }
 PlaySoundW((WS)b,0,7);
}
static void repaint(H win){
 if(win && IsWindowVisible(win) && !IsIconic(win))InvalidateRect(win,0,0);
}
static void draw(H win){
 Paint ps;H display=BeginPaint(win,&ps);
 current=win==homeWin?&homeLayout:&popLayout;
 int w=current->w,h=current->h;
 dc=CreateCompatibleDC(display);H bmp=CreateCompatibleBitmap(display,w*2,h*2);
 if(dc && bmp){
  H old=SelectObject(dc,bmp);SetBkMode(dc,1);current->n=0;
  if(win==homeWin)paint();else popup();
  if(win==homeWin && focusId){
   for(int j=0;j<current->n;j++){
    Region a=current->hit[j];
    if(a.id==focusId)rect(a.x-2,a.y-2,a.w+4,a.h+4,10,-1,0x7355be,2);
   }
  }
  Rect r;GetClientRect(win,&r);
  SetStretchBltMode(display,4);SetBrushOrgEx(display,0,0,0);
  StretchBlt(display,0,0,r.r,r.b,dc,0,0,w*2,h*2,0x00cc0020);
  SelectObject(dc,old);
 }
 if(bmp)DeleteObject(bmp);
 if(dc)DeleteDC(dc);
 dc=0;EndPaint(win,&ps);
}
static int at(H win,IP coords){
 Layout *l=win==homeWin?&homeLayout:&popLayout;
 Rect r;GetClientRect(win,&r);if(!r.r || !r.b)return 0;
 int x=(short)(coords&65535)*l->w/r.r,y=(short)((coords>>16)&65535)*l->h/r.b;
 for(int i=l->n-1;i>=0;i--){
  Region a=l->hit[i];if(x>=a.x && x<a.x+a.w && y>=a.y && y<a.y+a.h)return a.id;
 }
 return 0;
}
static Rect workArea(void){
 Rect r={0,0,1280,720};SystemParametersInfoW(48,0,&r,0);return r;
}
static void placeHome(void){
 Rect r=workArea();H screen=GetDC(0);int dpi=GetDeviceCaps(screen,88);ReleaseDC(0,screen);
 int sz=dpi*100/96;
 scale=hi(50,lo(sz,lo((r.r-r.l-12)*100/960,(r.b-r.t-12)*100/680)));
 int w=960*scale/100,h=680*scale/100;
 SetWindowPos(homeWin,0,(r.r+r.l-w)/2,(r.t+r.b-h)/2,w,h,0x14);
}
static void nativePopup(int on){
 static int form;
 int last=form;form=on==2;
 if(form && !last)EnableWindow(homeWin,0);
 if(last && !form)EnableWindow(homeWin,1);
 popLayout.h=form?500:144;
 popLayout.n=0;
 if(on){
  Rect r=workArea();int w=506*scale/100,h=popLayout.h*scale/100;
  int radius=scale*32/100;
  H clip=CreateRoundRectRgn(0,0,w+1,h+1,radius,radius);
  if(clip && !SetWindowRgn(popWin,clip,0))DeleteObject(clip);
  int x=r.r-w-16,y=r.b-h-16;
  if(form && !alerting){
   Rect base=r;GetWindowRect(homeWin,&base);
   x=limit((base.l+base.r-w)/2,r.l,r.r-w);y=limit((base.t+base.b-h)/2,r.t,r.b-h);
  }
  SetWindowPos(popWin,(H)-1,x,y,w,h,form?0x40:0x50);
  if(form)SetForegroundWindow(popWin);
  repaint(popWin);
 }else{
  ShowWindow(popWin,0);
  if(last && IsWindowVisible(homeWin) && !IsIconic(homeWin))SetForegroundWindow(homeWin);
 }
}
static void hideApp(int trayOnly){
 if(trayOnly){cancelEdit();if(page!=SESSION && page!=FINISH)changePage(HOME);}
 ShowWindow(homeWin,trayOnly && hasTray?0:6);
}
static void showApp(void){
 if(durMode){SetForegroundWindow(popWin);return;}
 ShowWindow(homeWin,IsIconic(homeWin)?9:5);SetForegroundWindow(homeWin);repaint(homeWin);
}
static void quitApp(void){exitNow=1;PostQuitMessage(0);}
static void addTray(void){
 tray.bytes=sizeof(tray);tray.h=homeWin;tray.id=1;tray.flags=7;tray.callback=TRAYMSG;tray.icon=ico;
 wide("肛铁侠 · 点击打开，右键显示菜单",tray.tip,128);
 hasTray=Shell_NotifyIconW(0,&tray) || Shell_NotifyIconW(1,&tray);
}
static void adjustTimer(void){
 static int interval=0;
 int desired=page==SESSION && !paused?36:alerting?85:!durMode && !muted() && p[WHEN]-now<=2?50:500;
 if(desired!=interval && SetTimer(homeWin,1,desired,0))interval=desired;
}
static void menu(void){
 if(durMode){SetForegroundWindow(popWin);return;}
 H m=CreatePopupMenu();Pt pt;GetCursorPos(&pt);
 AppendMenuW(m,0,1,L"打开肛铁侠");
 if(page!=SESSION){
  AppendMenuW(m,0,2,L"开始练习");
  AppendMenuW(m,0,3,muted()?L"恢复提醒":L"暂停一小时");
 }
 AppendMenuW(m,0x800,0,0);
 AppendMenuW(m,0,4,L"退出程序");
 SetForegroundWindow(homeWin);
 int n=TrackPopupMenu(m,0x102,pt.x,pt.y,0,homeWin,0);PostMessageW(homeWin,0,0,0);DestroyMenu(m);
 if(n==1)showApp();
 if(n==2)act(TRAIN);
 if(n==3)act(muted()?RESUME:HOUR);
 if(n==4)act(APPQUIT);
 adjustTimer();
 repaint(homeWin);
}
static void runAction(int id){
 focusId=0;mouseId=0;act(id);
 if(!exitNow){adjustTimer();repaint(homeWin);if(alerting || durMode)repaint(popWin);}
}
static IP procedure(H win,U msg,UP wp,IP lp){
 if(taskbar && msg==taskbar && win==homeWin){addTray();if(!hasTray)showApp();return 0;}
 if(msg==RESTOREMSG){showApp();return 0;}
 if(msg==TRAYMSG){
  if(lp==0x202)showApp();
  if(lp==0x205)menu();
  return 0;
 }
 if(msg==0x11 || msg==0x16){if(msg==0x11){save();return 1;}return 0;}
 if(msg==0x14)return 1;
 if(msg==0x0f && (win==homeWin || win==popWin)){draw(win);return 0;}
 if(msg==0x7e && win==homeWin){placeHome();return 0;}
 if(msg==0x10){
  if(win==popWin)runAction(durMode?DURCANCEL:SKIP);
  else if(!hasTray)runAction(APPQUIT);
  else runAction(HIDE);
  return 0;
 }
 if(msg==0x113 && win==homeWin){
  int old=now,wasAlert=alerting,oldpage=page,oldPaused=paused;
  tick(clockSeconds(),monotonic());adjustTimer();
  if(alerting || durMode)repaint(popWin);
  if(oldpage!=page)focusId=0;
  if((page==SESSION && !paused) || oldPaused!=paused || oldpage!=page || old!=now || wasAlert!=alerting)repaint(homeWin);
  return 0;
 }
 if(msg==0x05 && wp==1 && win==homeWin && page==SESSION && !paused)pausePractice();
 if(msg==0x100 && !(lp&0x40000000)){
  if(durMode){
   if(wp>=48 && wp<=57)runAction(NUMKEY+(int)wp-48);
   else if(wp>=96 && wp<=105)runAction(NUMKEY+(int)wp-96);
   else if(wp==8)runAction(DIGBACK);
   else if(wp==46)runAction(EMPTYTIME);
   else if(wp==13)runAction(DURAPPLY);
   else if(wp==27)runAction(DURCANCEL);
   else if(wp==38)runAction(DURPLUS);
   else if(wp==40)runAction(DURMINUS);
   else if(wp==9)runAction(durFocus?MINFIELD:SECFIELD);
   else if(wp==37)runAction(MINFIELD);
   else if(wp==39 || wp==190 || wp==110 || wp==186)runAction(SECFIELD);
   return 0;
  }
  if(wp==27){if(alerting)runAction(SKIP);else if(page==SESSION){if(!paused)runAction(BREAK);}else if(page!=HOME)runAction(BACK);else runAction(HIDE);return 0;}
  if(page==CLOCKEDIT && !alerting){
   if(wp>=48 && wp<=57){runAction(NUMKEY+(int)wp-48);return 0;}
   if(wp>=96 && wp<=105){runAction(NUMKEY+(int)wp-96);return 0;}
   if(wp==8){runAction(DIGBACK);return 0;}
   if(wp==13 && !focusId){runAction(PUTTIME);return 0;}
  }
  if(wp==13 && page==SETTINGS && !focusId && !alerting){runAction(SAVE);return 0;}
  if(wp==9 && homeLayout.n){
   int i=0;while(i<homeLayout.n && homeLayout.hit[i].id!=focusId)i++;
   focusId=homeLayout.hit[i==homeLayout.n?0:(i+1)%homeLayout.n].id;repaint(homeWin);return 0;
  }
  if(wp==13 || wp==32){
   if(wp==32 && page==SESSION)runAction(BREAK);
   else if(alerting)runAction(TRAIN);
   else if(focusId)runAction(focusId);
   else if(page==HOME)runAction(TRAIN);
   else if(page==FINISH)runAction(BACK);
   return 0;
  }
 }
 if(msg==0x200){
  int h=at(win,lp);
  SetCursor(h?hand:arrow);
  if(!mouseOn){Track t={sizeof(Track),2,win,0};TrackMouseEvent(&t);mouseOn=1;}
  if(h!=hover){hover=h;repaint(win);}
  return 0;
 }
 if(msg==0x2a3){hover=0;mouseOn=0;repaint(win);return 0;}
 if(msg==0x201){
  int h=at(win,lp);focusId=0;
  if(!h && win==homeWin && (short)(lp>>16)<75*scale/100){
   ReleaseCapture();SendMessageW(win,0xA1,2,0);return 0;
  }
  hot=mouseId=h;SetCapture(win);repaint(win);return 0;
 }
 if(msg==0x202){
  int id=mouseId;mouseId=0;hot=0;ReleaseCapture();
  if(id && id==at(win,lp))runAction(id);else repaint(win);
  return 0;
 }
 if(msg==0x215){mouseId=0;hot=0;repaint(win);}
 return DefWindowProcW(win,msg,wp,lp);
}
#define IMG(num) extern const B img##num[], end##num[]; streams[num]=SHCreateMemStream(img##num,(U)(end##num-img##num)); if(!streams[num] || GdipLoadImageFromStream(streams[num],&images[num]))return 0;
static int initImages(void){
 GdiInput g={1,0,0,0};
 if(GdiplusStartup(&gdipToken,&g,0))return 0;
 IMG(0) IMG(1) IMG(2) IMG(3) IMG(4) IMG(5) IMG(6) IMG(7) IMG(8) IMG(9) IMG(10) IMG(11)
 return 1;
}
static void fail(WS err){MessageBoxW(0,err,APPNAME,0x10);ExitProcess(1);}
void entry(void){
 if(FindWindowW(L"TiYiTiWindow130",L"提一提") || FindWindowW(L"TiYiTiWindow230",L"提一提"))fail(L"请先右键托盘里的旧版小黄，选择“退出程序”，再打开来电版。");
 preclude=CreateMutexW(0,0,L"Local\\TiYiTi.231.Main");
 if(preclude && GetLastError()==183){
  H main=FindWindowW(CLASSNAME,APPNAME);if(!main)main=FindWindowW(CLASSNAME,L"提一提");if(main)PostMessageW(main,RESTOREMSG,0,0);
  ExitProcess(0);
 }
 SetProcessDPIAware();
 instance=GetModuleHandleW(0);
 ico=LoadIconW(instance,(WS)101);if(!ico)ico=LoadIconW(0,(WS)32512);
 arrow=LoadCursorW(0,(WS)32512);hand=LoadCursorW(0,(WS)32649);
 CoInitializeEx(0,2);
 if(!initImages())fail(L"无法读取角色资源。请使用离线体验版。");
 prepareRun();
 U bytes=sizeof(p);
 if(RegGetValueW(ROOT,DATAPATH,L"State21",8,0,p,&bytes) || bytes!=sizeof(p)){
  bytes=sizeof(p);
  if(RegGetValueW(ROOT,DATAPATH,L"State2",8,0,p,&bytes) || bytes!=sizeof(p)){
   bytes=sizeof(p);if(RegGetValueW(ROOT,DATAPATH,L"State",8,0,p,&bytes) || bytes!=sizeof(p))p[0]=0;
  }
 }
 initApp(clockSeconds(),monotonic());
 homeLayout.w=960;homeLayout.h=680;popLayout.w=506;popLayout.h=144;
 Class cls={sizeof(Class),3,procedure,0,0,instance,ico,arrow,0,0,CLASSNAME,ico};
 if(!RegisterClassExW(&cls))fail(L"无法注册窗口。");
 homeWin=CreateWindowExW(0x40000,CLASSNAME,APPNAME,0x800a0000u,0,0,960,680,0,0,instance,0);
 popWin=CreateWindowExW(0x88,CLASSNAME,L"休息一下",0x80000000u,0,0,506,144,0,0,instance,0);
 if(!homeWin || !popWin)fail(L"窗口未能启动。");
 placeHome();
 taskbar=RegisterWindowMessageW(L"TaskbarCreated");
 addTray();
 if(!hasTray || !hiddenStart())showApp();
 if(!SetTimer(homeWin,1,500,0))fail(L"系统计时器未能启动。");
 Msg msg;
 while(GetMessageW(&msg,0,0,0)>0){TranslateMessage(&msg);DispatchMessageW(&msg);}
 Shell_NotifyIconW(2,&tray);ExitProcess(0);
}
