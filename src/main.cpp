#define NOMINMAX
#include <windows.h>
#include <d2d1.h>
#include <dwrite.h>
#include <xinput.h>
#include <wrl/client.h>
#include <string>
#include <cmath>
#include <algorithm>
using Microsoft::WRL::ComPtr;
#include "browser.h"
#include <cwchar>
#include <vector>
ComPtr<ID2D1Factory> f; ComPtr<ID2D1HwndRenderTarget> rt; ComPtr<ID2D1SolidColorBrush> b; ComPtr<IDWriteFactory> dw;
ComPtr<IDWriteTextFormat> font,large,smallFont;
HWND win; bool dark=false, sound=true; int zone=1,game=0,app=-1,row=0,sub=0; int lastScreen=-1,lastSetting=-1; float settingsScroll=0,settingsHighlight=0; DWORD screenChanged=0,settingChanged=0; int bottomPrev=0; float bottomX=390, bottomFade=1; float fx=0,fy=0,fw=0,fh=0,scroll=0; DWORD start; std::wstring user=L"Player"; std::vector<std::wstring> users{L"Player"}; int account=0, pick=0; bool editing=false; std::wstring draft;
const wchar_t* games[]={L"Neon Runner",L"Pixel Adventure",L"massChess",L"Game Library",L"Arcade",L"Puzzle"};
const wchar_t* apps[]={L"News",L"Nintendo eShop",L"Album",L"Controllers",L"System Settings",L"Sleep Mode"};
const wchar_t* cats[]={L"Support",L"Airplane Mode",L"Screen Brightness",L"Screen Lock",L"Parental Controls",L"Internet",L"Data Management",L"Users",L"Mii",L"amiibo",L"Themes",L"Notifications",L"Sleep Mode",L"Controllers and Sensors",L"TV Settings",L"System"};
D2D1_COLOR_F c(unsigned v,float a=1){return D2D1::ColorF(v,a);}
unsigned ink(){return dark?0xffffff:0x333333;} unsigned bg(){return dark?0x2d2d2d:0xebebeb;}
void color(unsigned v,float a=1){b->SetColor(c(v,a));}
void rect(float x,float y,float w,float h,unsigned v){color(v);rt->FillRectangle(D2D1::RectF(x,y,x+w,y+h),b.Get());}
void circle(float x,float y,float r,unsigned v){color(v);rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(x,y),r,r),b.Get());}
void line(float x,float y,float X,float Y,unsigned v,float w=3){color(v);rt->DrawLine(D2D1::Point2F(x,y),D2D1::Point2F(X,Y),b.Get(),w);}
void label(std::wstring s,float x,float y,float w,float h,IDWriteTextFormat* ft=nullptr,unsigned v=0xffffffff){color(v==0xffffffff?ink():v);rt->DrawText(s.c_str(),(UINT32)s.size(),ft?ft:font.Get(),D2D1::RectF(x,y,x+w,y+h),b.Get());}
void outline(float x,float y,float w,float h,unsigned v,float thick=4){color(v);rt->DrawRectangle(D2D1::RectF(x,y,x+w,y+h),b.Get(),thick);}
void icon(int i,float x,float y){unsigned v=i==0?0xe64c43:i==1?0xe99b29:i==2?0x359ecb:ink();circle(x,y,42,dark?0x414141:0xf7f7f7);
if(i==0){rect(x-19,y-15,38,29,v);for(int j=0;j<3;j++)line(x-12,y-8+j*7,x+12,y-8+j*7,bg(),2);line(x-10,y+12,x-16,y+22,v,5);}
if(i==1){rect(x-19,y-8,38,29,v);color(v);rt->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(x,y-10),10,11),b.Get(),3);}
if(i==2){rect(x-22,y-16,44,32,v);circle(x-11,y-6,4,0xffffff);line(x-18,y+11,x-4,y-1,0xffffff);line(x-4,y-1,x+4,y+7,0xffffff);line(x+4,y+7,x+14,y-4,0xffffff);}
if(i==3){for(int j=0;j<2;j++){float a=x-19+j*22; color(v);rt->DrawRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(a,y-24,a+16,y+24),7,7),b.Get(),3);circle(a+8,y+(j?9:-9),4,v);}}
if(i==4){circle(x,y,18,v);for(int j=0;j<8;j++){float a=j*0.785398f;line(x+cosf(a)*15,y+sinf(a)*15,x+cosf(a)*24,y+sinf(a)*24,v,8);}circle(x,y,8,dark?0x414141:0xf7f7f7);}
if(i==5){color(v);rt->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(x,y+2),19,19),b.Get(),4);rect(x-7,y-23,14,13,dark?0x414141:0xf7f7f7);line(x,y-24,x,y-2,v,4);}}
void save(){HKEY k;if(RegCreateKeyExW(HKEY_CURRENT_USER,L"Software\\massSwitch",0,nullptr,0,KEY_WRITE,nullptr,&k,nullptr)==ERROR_SUCCESS){DWORD d=dark;RegSetValueExW(k,L"Dark",0,REG_DWORD,(BYTE*)&d,4);RegCloseKey(k);}}
void saveUsers(){HKEY k;if(RegCreateKeyExW(HKEY_CURRENT_USER,L"Software\\massSwitch",0,nullptr,0,KEY_WRITE,nullptr,&k,nullptr)==ERROR_SUCCESS){DWORD n=(DWORD)users.size();RegSetValueExW(k,L"Count",0,REG_DWORD,(BYTE*)&n,4);for(DWORD i=0;i<n;i++){auto key=L"User"+std::to_wstring(i);RegSetValueExW(k,key.c_str(),0,REG_SZ,(BYTE*)users[i].c_str(),(DWORD)(users[i].size()+1)*2);}RegCloseKey(k);}}
void loadUsers(){HKEY k;if(RegOpenKeyExW(HKEY_CURRENT_USER,L"Software\\massSwitch",0,KEY_READ,&k)==ERROR_SUCCESS){DWORD n=0,z=4;RegQueryValueExW(k,L"Count",nullptr,nullptr,(BYTE*)&n,&z);if(n>0&&n<=8){users.clear();for(DWORD i=0;i<n;i++){wchar_t name[32]=L"Player";z=sizeof(name);RegQueryValueExW(k,(L"User"+std::to_wstring(i)).c_str(),nullptr,nullptr,(BYTE*)name,&z);name[31]=0;users.push_back(name);}}RegCloseKey(k);}user=users[0];}
void focus(float x,float y,float w,float h){fx+=(x-fx)*.25f;fy+=(y-fy)*.25f;fw+=(w-fw)*.25f;fh+=(h-fh)*.25f;outline(fx,fy,fw,fh,dark?0x53e7df:0x00b7b5,4);}
void draw(){if(!rt)return;rt->BeginDraw();auto sz=rt->GetSize();rt->SetTransform(D2D1::Matrix3x2F::Scale(sz.width/1280,sz.height/720));rt->Clear(c(bg())); DWORD now=GetTickCount(); if(lastScreen!=app){lastScreen=app;screenChanged=now;lastSetting=-1;if(app==4){settingsScroll=(float)std::max(0,row-8);settingsHighlight=(float)row;}}
SYSTEMTIME t;GetLocalTime(&t);wchar_t time[32];swprintf_s(time,L"%02d:%02d",t.wHour,t.wMinute);
if(GetTickCount()-start<3500){float t=(GetTickCount()-start)/1000.f;rt->Clear(c(0xe60012));float a=std::min(1.f,t*2);float y=270+std::max(0.f,1.2f-t)*48; color(0xffffff,a);rt->DrawRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(560,y,630,y+105),24,24),b.Get(),7);rt->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(644,270,714,375),24,24),b.Get());circle(595,y+30,12,0xffffff);circle(679,345,12,0xe60012);label(L"NINTENDO",545,400,300,45,large.Get(),0xffffff);label(L"SWITCH",570,443,300,45,large.Get(),0xffffff);}
else if(app==-1){for(int i=0;i<(int)users.size();i++){circle(76+i*70,62,30,0x52a7c8);circle(76+i*70,54,10,0xffffff);circle(76+i*70,76,16,0xffffff);}label(time,1000,42,100,40);for(int i=0;i<3;i++)line(1095+i*7,66,1095+i*7,60-i*6,ink(),4);outline(1155,49,40,20,ink(),2);rect(1159,53,30,12,ink());rect(1197,55,4,8,ink());
scroll+=(std::max(0,game-3)*258.f-scroll)*.2f;
rt->PushAxisAlignedClip(D2D1::RectF(64,160,1216,445),D2D1_ANTIALIAS_MODE_ALIASED);
unsigned cols[]={0x245b78,0xa64c42,0x607b45,0x536c88,0x76538c,0xc28d42};
for(int i=0;i<6;i++){float x=80+i*258-scroll;rect(x,184,244,244,cols[i]);circle(x+122,270,48,0xffffff);circle(x+122,270,39,cols[i]);label(games[i],x+12,363,220,55,font.Get(),0xffffff);}
if(zone==1)focus(76+game*258-scroll,180,252,252);rt->PopAxisAlignedClip();
if(zone==1)label(games[game],80,133,1100,40,large.Get());
for(int i=0;i<6;i++)icon(i,390+i*100,535); bottomX+=(390+row*100-bottomX)*.22f; if(bottomPrev!=row){bottomPrev=row;bottomFade=0;} bottomFade=std::min(1.f,bottomFade+.12f);
if(zone==2){float x=bottomX; color(dark?0x53e7df:0x00b7b5);rt->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(x,535),47,47),b.Get(),4);label(apps[row],x-80,586+(1-bottomFade)*8,250,40);}
if(zone==0)outline(41+account*70,27,70,70,0x00b7b5);
line(64,650,1216,650,ink(),1);label(L"Y  Internet Browser",68,665,300,40,smallFont.Get());label(L"A  OK     +  Options",965,665,260,40,smallFont.Get());}
else {label(app==6?L"User Page":app==7?L"Select a user":app==8?L"Add User":app==9?L"Software":apps[app],70,32,1100,70,large.Get());line(64,104,1216,104,ink(),1);
if(app==4){if(lastSetting!=row){lastSetting=row;settingChanged=now;} settingsScroll+=(std::max(0,row-8)-settingsScroll)*.22f;settingsHighlight+=(row-settingsHighlight)*.28f;rt->PushAxisAlignedClip(D2D1::RectF(60,120,435,632),D2D1_ANTIALIAS_MODE_ALIASED);float hy=126+(settingsHighlight-settingsScroll)*56;rect(65,hy,360,52,dark?0x454545:0xffffff);outline(65,hy,360,52,0x00b7b5,3);for(int i=0;i<16;i++){float y=126+(i-settingsScroll)*56;label(cats[i],84,y+9,330,45);}rt->PopAxisAlignedClip();
line(450,122,450,630,ink(),1);float transition=std::min(1.f,(now-settingChanged)/180.f);float shift=18*(1-transition)*(1-transition);rt->PushAxisAlignedClip(D2D1::RectF(460,120,1216,635),D2D1_ANTIALIAS_MODE_ALIASED);auto base=D2D1::Matrix3x2F::Scale(sz.width/1280,sz.height/720);rt->SetTransform(D2D1::Matrix3x2F::Translation(shift,0)*base);label(cats[row],490,140,700,55,large.Get());
if(row==10){label(L"Basic White",510,230,600,60);label(L"Basic Black",510,310,600,60);outline(490,dark?300:220,680,66,0x00b7b5,3);label(L"Press A to change theme",510,400,600,50);}
else if(row==15){label(L"Current version: massSwitch Build 1",510,230,680,60);}
else if(row==7){for(int i=0;i<(int)users.size();i++)label(users[i],510,190+i*43,680,40);label(L"A  Add User",510,580,680,45);}
else label(L"Local preview - setting unavailable",510,230,680,60);rt->SetTransform(base);color(bg(),1-transition);rt->FillRectangle(D2D1::RectF(460,120,1216,635),b.Get());rt->PopAxisAlignedClip();float entry=std::min(1.f,(now-screenChanged)/220.f);color(bg(),1-entry);rt->FillRectangle(D2D1::RectF(0,0,1280,650),b.Get());}
else if(app==7){for(int i=0;i<(int)users.size();i++){float x=100+i*135;rect(x,250,115,115,0x52a7c8);label(users[i],x,380,130,50);if(i==pick)outline(x-4,246,123,123,0x00b7b5);} }else if(app==8){label(L"Enter a nickname (up to 10 characters)",100,200,1000,60);rect(100,280,800,65,dark?0x444444:0xffffff);label(draft+L"|",120,290,760,50);label(L"Enter to save",100,380,900,50);}else if(app==9){label(games[game],100,220,1000,60,large.Get());label(L"Selected user: "+user,100,300,1000,60);label(L"Software preview - not installed",100,380,1000,60);}else if(app==6){circle(190,230,65,0x52a7c8);label(user,300,190,600,70,large.Get());label(L"Profile",300,270,600,50);label(L"Friend List",300,340,600,50);label(L"Play Activity - No activity",300,410,800,50);label(L"User Settings",300,480,600,50);}
else if(app==3){XINPUT_STATE st{};label(XInputGetState(0,&st)==ERROR_SUCCESS?L"Controller connected":L"No controller connected",100,180,1000,70);}
else if(app==5){label(L"Sleep Mode",480,250,500,60,large.Get());label(L"A  Return to HOME",480,340,500,60);}
else label(app==2?L"No screenshots":app==0?L"Welcome to massSwitch":L"Offline catalog",100,180,1000,70);
line(64,650,1216,650,ink(),1);label(L"B  Back     A  OK",970,665,250,40,smallFont.Get());}
if(rt->EndDraw()==D2DERR_RECREATE_TARGET){b.Reset();rt.Reset();}}
void key(WPARAM k){if(webWindow){if(k==VK_ESCAPE)DestroyWindow(webWindow);return;}if(k=='Y'){openWeb(win,L"https://www.google.com");return;}if(k==VK_ESCAPE){editing=false;app=-1;return;}if(app==8){if(k==VK_RETURN&&!draft.empty()&&users.size()<8){users.push_back(draft);saveUsers();editing=false;app=4;row=7;}return;}if(app==7){if(k==VK_LEFT)pick=std::max(0,pick-1);if(k==VK_RIGHT)pick=std::min((int)users.size()-1,pick+1);if(k==VK_RETURN){account=pick;user=users[account];app=9;}return;}if(k==VK_F11){dark=!dark;save();return;}if(app==4){if(k==VK_UP)row=std::max(0,row-1);if(k==VK_DOWN)row=std::min(15,row+1);if(k==VK_RETURN&&row==10){dark=!dark;save();}if(k==VK_RETURN&&row==7&&users.size()<8){draft.clear();editing=true;app=8;}return;}if(app>=0){if(k==VK_RETURN&&app==5)app=-1;return;}if(k==VK_UP)zone=std::max(0,zone-1);if(k==VK_DOWN){zone=std::min(2,zone+1);if(zone==2)row=std::min(5,row);}if(k==VK_LEFT){if(zone==0)account=std::max(0,account-1);if(zone==1)game=std::max(0,game-1);if(zone==2)row=std::max(0,row-1);}if(k==VK_RIGHT){if(zone==0)account=std::min((int)users.size()-1,account+1);if(zone==1)game=std::min(5,game+1);if(zone==2)row=std::min(5,row+1);}if(k==VK_RETURN){if(zone==0){user=users[account];app=6;}if(zone==1){pick=account;user=users[account];app=users.size()>1?7:9;}if(zone==2){app=row;row=0;}}}
void target(){if(rt)return;RECT r;GetClientRect(win,&r);if(SUCCEEDED(f->CreateHwndRenderTarget(D2D1::RenderTargetProperties(),D2D1::HwndRenderTargetProperties(win,D2D1::SizeU(r.right,r.bottom)),rt.GetAddressOf())))rt->CreateSolidColorBrush(c(0),b.GetAddressOf());}
LRESULT CALLBACK proc(HWND h,UINT m,WPARAM w,LPARAM l){switch(m){case WM_SIZE:if(webWindow)MoveWindow(webWindow,0,0,LOWORD(l),HIWORD(l),TRUE);if(rt)rt->Resize(D2D1::SizeU(LOWORD(l),HIWORD(l)));return 0;case WM_CHAR:if(editing){if(w==8&&!draft.empty())draft.pop_back();else if(w>=32&&w!=127&&draft.size()<10)draft+=(wchar_t)w;}return 0;case WM_KEYDOWN:key(w);return 0;case WM_TIMER:{static WORD prev=0;XINPUT_STATE st{};if(XInputGetState(0,&st)==ERROR_SUCCESS){WORD n=st.Gamepad.wButtons,p=n&~prev;const WORD bs[]={XINPUT_GAMEPAD_DPAD_UP,XINPUT_GAMEPAD_DPAD_DOWN,XINPUT_GAMEPAD_DPAD_LEFT,XINPUT_GAMEPAD_DPAD_RIGHT,XINPUT_GAMEPAD_A,XINPUT_GAMEPAD_B,XINPUT_GAMEPAD_Y};const WPARAM ks[]={VK_UP,VK_DOWN,VK_LEFT,VK_RIGHT,VK_RETURN,VK_ESCAPE,'Y'};for(int i=0;i<7;i++)if(p&bs[i])key(ks[i]);prev=n;}InvalidateRect(h,nullptr,FALSE);return 0;}case WM_PAINT:{PAINTSTRUCT p;BeginPaint(h,&p);if(!webWindow){target();draw();}EndPaint(h,&p);return 0;}case WM_ERASEBKGND:return 1;case WM_DESTROY:PostQuitMessage(0);return 0;}return DefWindowProcW(h,m,w,l);}
int WINAPI wWinMain(HINSTANCE h,HINSTANCE,LPWSTR,int n){CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED);if(FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,f.GetAddressOf())))return 1;if(FAILED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED,__uuidof(IDWriteFactory),reinterpret_cast<IUnknown**>(dw.GetAddressOf()))))return 2;
auto fmt=[&](float size,IDWriteTextFormat** out){return dw->CreateTextFormat(L"Segoe UI",nullptr,DWRITE_FONT_WEIGHT_NORMAL,DWRITE_FONT_STYLE_NORMAL,DWRITE_FONT_STRETCH_NORMAL,size,L"en-US",out);};if(FAILED(fmt(24,font.GetAddressOf()))||FAILED(fmt(32,large.GetAddressOf()))||FAILED(fmt(19,smallFont.GetAddressOf())))return 3;
DWORD d=0,s=4;HKEY k;if(RegOpenKeyExW(HKEY_CURRENT_USER,L"Software\\massSwitch",0,KEY_READ,&k)==ERROR_SUCCESS){RegQueryValueExW(k,L"Dark",nullptr,nullptr,(BYTE*)&d,&s);RegCloseKey(k);}dark=d!=0;loadUsers();WNDCLASSW wc{};wc.hInstance=h;wc.lpfnWndProc=proc;wc.lpszClassName=L"massSwitch";wc.hCursor=LoadCursor(nullptr,IDC_ARROW);wc.hIcon=LoadIconW(h,MAKEINTRESOURCEW(101));RegisterClassW(&wc);start=GetTickCount();win=CreateWindowW(wc.lpszClassName,L"massSwitch - Build 1",WS_OVERLAPPEDWINDOW,CW_USEDEFAULT,CW_USEDEFAULT,1296,759,nullptr,nullptr,h,nullptr);if(!win)return 4;ShowWindow(win,n);SetTimer(win,1,16,nullptr);MSG msg;while(GetMessageW(&msg,nullptr,0,0)>0){if(webWindow&&msg.message==WM_KEYDOWN&&msg.wParam==VK_ESCAPE){DestroyWindow(webWindow);continue;}TranslateMessage(&msg);DispatchMessageW(&msg);}return 0;}
