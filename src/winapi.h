// Minimal x64 declarations used by this application, Unicode Win32.
typedef void* H;
typedef long long IP;
typedef unsigned long long UP;
typedef unsigned int U;
typedef unsigned short W;
typedef unsigned char B;
typedef const W *WS;
typedef const char *str;
typedef struct {int x,y;} Pt;
typedef struct {int l,t,r,b;} Rect;
typedef struct { W year,month,week,day,hour,minute,second,msec; } Civil;
typedef struct { H h;U msg;UP w;IP l;U time;Pt pt;U more; } Msg;
typedef struct { H hdc;int erase;Rect dirty;int restore,update;B data[32]; } Paint;
typedef struct { U byteSize,style;IP(*proc)(H,U,UP,IP);int cls,win;H module,icon,cursor,bg; WS menu,name;H iconSmall; } Class;
typedef struct { U bytes;H h; U id,flags,callback; H icon;W tip[128];U state,mask;W info[256];U ms;W title[64];U flags2;B guid[16];H balloon; } Tray;
typedef struct { U ver;H fn;int thread,codec;} GdiInput;
typedef struct {U len,flags;H win;U hover;} Track;
_Static_assert(sizeof(W)==2 && sizeof(H)==8 && sizeof(Tray)==976 && sizeof(Class)==80 && sizeof(Paint)==72 && sizeof(Msg)==48,"Win64 layout");
// KERNEL32
extern H GetModuleHandleW(WS);
extern U GetModuleFileNameW(H,W*,U);
extern WS GetCommandLineW(void);
extern H CreateMutexW(H,int,WS);
extern U GetLastError(void);
extern void ExitProcess(U);
extern void GetLocalTime(Civil*);
extern int SystemTimeToFileTime(Civil*,UP*);
extern int FileTimeToSystemTime(UP*,Civil*);
extern UP GetTickCount64(void);
extern int MultiByteToWideChar(U,U,str,int,W*,int);
// USER32
extern int SetProcessDPIAware(void);
extern H LoadIconW(H,WS);
extern H LoadCursorW(H,WS);
extern H SetCursor(H);
extern W RegisterClassExW(Class*);
extern H CreateWindowExW(U,WS,WS,U,int,int,int,int,H,H,H,H);
extern H FindWindowW(WS,WS);
extern int ShowWindow(H,int);
extern int IsWindowVisible(H);
extern int IsIconic(H);
extern int SetForegroundWindow(H);
extern int SetWindowPos(H,H,int,int,int,int,U);
extern int EnableWindow(H,int);
extern int GetWindowRect(H,Rect*);
extern int GetClientRect(H,Rect*);
extern int SystemParametersInfoW(U,U,H,U);
extern IP DefWindowProcW(H,U,UP,IP);
extern U RegisterWindowMessageW(WS);
extern int GetMessageW(Msg*,H,U,U);
extern int TranslateMessage(Msg*);
extern IP DispatchMessageW(Msg*);
extern int PostMessageW(H,U,UP,IP);
extern IP SendMessageW(H,U,UP,IP);
extern void PostQuitMessage(int);
extern UP SetTimer(H,UP,U,H);
extern int InvalidateRect(H,Rect*,int);
extern H GetDC(H);
extern int ReleaseDC(H,H);
extern H BeginPaint(H,Paint*);
extern int EndPaint(H,Paint*);
extern H SetCapture(H);
extern int ReleaseCapture(void);
extern int TrackMouseEvent(Track*);
extern int GetCursorPos(Pt*);
extern H CreatePopupMenu(void);
extern int DestroyMenu(H);
extern int AppendMenuW(H,U,UP,WS);
extern int TrackPopupMenu(H,U,int,int,int,H,Rect*);
extern int DrawTextW(H,WS,int,Rect*,U);
extern int MessageBoxW(H,WS,WS,U);
extern int SetWindowRgn(H,H,int);
// GDI32
extern H CreateRoundRectRgn(int,int,int,int,int,int);
extern int GetDeviceCaps(H,int);
extern H CreateCompatibleDC(H);
extern H CreateCompatibleBitmap(H,int,int);
extern H SelectObject(H,H);
extern int DeleteObject(H);
extern int DeleteDC(H);
extern H GetStockObject(int);
extern H CreatePen(int,int,U);
extern H CreateSolidBrush(U);
extern int RoundRect(H,int,int,int,int,int,int);
extern int Rectangle(H,int,int,int,int);
extern int Ellipse(H,int,int,int,int);
extern int MoveToEx(H,int,int,Pt*);
extern int LineTo(H,int,int);
extern int Polygon(H,Pt*,int);
extern U SetTextColor(H,U);
extern int SetBkMode(H,int);
extern H CreateFontW(int,int,int,int,int,U,U,U,U,U,U,U,U,WS);
extern int GetTextExtentPoint32W(H,WS,int,Pt*);
extern int SetStretchBltMode(H,int);
extern int SetBrushOrgEx(H,int,int,Pt*);
extern int StretchBlt(H,int,int,int,int,H,int,int,int,int,U);
// SHELL32
extern int Shell_NotifyIconW(U,Tray*);
// SHLWAPI
extern H SHCreateMemStream(const B*,U);
// OLE32
extern int CoInitializeEx(H,U);
// GDIPLUS
extern int GdiplusStartup(UP*,GdiInput*,H);
extern int GdipLoadImageFromStream(H,H*);
extern int GdipCreateFromHDC(H,H*);
extern int GdipSetInterpolationMode(H,int);
extern int GdipDrawImageRectI(H,H,int,int,int,int);
extern int GdipDeleteGraphics(H);
// MSIMG32
extern int AlphaBlend(H,int,int,int,int,H,int,int,int,int,U);
// WINMM
extern int PlaySoundW(WS,H,U);
// ADVAPI32
extern int RegGetValueW(H,WS,WS,U,U*,H,U*);
extern int RegSetKeyValueW(H,WS,WS,U,const void*,U);
extern int RegDeleteKeyValueW(H,WS,WS);
