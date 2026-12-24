# Writes compat.cpp: the start-up guard, the names of Windows' parts, small helpers.
import re,sys
s=open(sys.argv[1],encoding='utf-8',newline='').read().replace('\r\n','\n')
def fn(sig,t=s): i=t.index(sig); return t[i:t.index('\n}\n',i)+3]
def part(a,b): i=s.index(a); return s[i:s.index(b,i)]
guard=part('struct StartRecord {','// Notes this start.')
open('compat.cpp','w',encoding='utf-8').write('''#include <windows.h>
#include <wtsapi32.h>
#include <unknwn.h>
#include <wincodec.h>
#include <shlobj.h>
#include <array>
#include <algorithm>
#include <ranges>
#include <string>
#include <string_view>
#include <cstdio>
#include <cstdint>
#include <map>
static std::map<std::wstring,std::wstring> store;
static void Wh_GetStringValue(const wchar_t*k,wchar_t*b,size_t n){ wcsncpy(b,store[k].c_str(),n-1); b[n-1]=0; }
static void Wh_SetStringValue(const wchar_t*k,const wchar_t*v){ store[k]=v; }
#define Wh_Log(...) (void)0
static int notices=0; static void ShowNotice(const std::wstring&){ notices++; }
static std::wstring Loc(const std::wstring&s){return s;}
static std::wstring ver=L"1.7.1/26300.1"; static std::wstring VersionPair(){return ver;}
static bool shell=true; static bool IsShellProcess(){return shell;}
static uint64_t fakeCreated,fakeNow;
static void put(FILETIME*f,uint64_t v){f->dwLowDateTime=(DWORD)v;f->dwHighDateTime=(DWORD)(v>>32);}
static BOOL FakeTimes(HANDLE,FILETIME*c,FILETIME*,FILETIME*,FILETIME*){put(c,fakeCreated);return TRUE;}
static void FakeNow(FILETIME*f){put(f,fakeNow);}
'''+fn('static bool IsReadableMemoryRange(')+fn('static bool LooksLikeComObject(')+guard
+fn('static bool StayOffAfterCrashes(').replace('GetProcessTimes(','FakeTimes(').replace('GetSystemTimeAsFileTime(','FakeNow(')
+part('enum class WinPart {','static bool IsWinPart(')+fn('static bool IsSearchClass(')+r'''
static int bad=0;
static void ok(const char*w,bool v){ printf("%s %s\n",v?"ok  ":"FAIL",w); bad+=!v; }
static bool start(double created,double now){ const uint64_t B=134000000000000000ull; fakeCreated=B+(uint64_t)(created*1e7); fakeNow=B+(uint64_t)(now*1e7); return StayOffAfterCrashes(); }
int main(){
  // a crash loop: 5 s after each start Explorer dies and comes back 1 s later
  ok("1st start runs",!start(0,2)); ok("after 1 crash it runs",!start(8,10)); ok("after 2 crashes it stays off",start(16,18)); ok("told once",notices==1);
  ok("still off at the next sign-in",start(90000,90003)); ok("not told again",notices==1);
  ok("off and on in the same Explorer: runs",!start(90000,90100)); ok("runs at the sign-in after",!start(180000,180003));
  store.clear(); start(0,2); start(8,10); ok("off again",start(16,18)); ver=L"1.7.2/26300.1"; ok("a mod update tries again",!start(100,102));
  store.clear(); start(0,2); start(8,10); start(16,18); ver=L"1.7.2/26400.1"; ok("a Windows update tries again",!start(100,102));
  store.clear(); start(0,2); ok("one crash",!start(8,10)); ok("then a good hour resets",!start(3600,3602)); ok("so a later crash is the first",!start(3610,3612));
  store.clear(); start(0,2); for(int i=1;i<20;i++) if(start(0,2+i)){ok("recompiling the mod never trips it",false);} ok("recompiling 19 times in one Explorer",!start(0,40));
  store.clear(); start(0,2); shell=false; for(int i=0;i<9;i++) start(3+i,3.5+i); shell=true; ok("folder windows' explorers don't count",!start(20,22));
  store[L"LastStart"]=L"garbage"; ok("unreadable record runs",!start(0,2));
  // COM check
  CoInitialize(nullptr); IUnknown*u=nullptr; CoCreateInstance(CLSID_ShellLink,nullptr,CLSCTX_INPROC_SERVER,IID_IUnknown,(void**)&u);
  ok("a real object passes",u&&LooksLikeComObject(u)); void* z[4]{}; ok("zeros refused",!LooksLikeComObject(z)); ok("null refused",!LooksLikeComObject(nullptr));
  ok("a wild pointer refused",!LooksLikeComObject((void*)0xDEADBEEF1230ull)); void*heap[4]={heap,heap,heap,heap}; ok("data pointing at data refused",!LooksLikeComObject(heap));
  wchar_t text[]=L"some text here, not an object"; ok("text refused",!LooksLikeComObject(text)); void* mod=GetModuleHandleW(nullptr); void* m2[1]={mod}; ok("module data, not functions, refused",!LooksLikeComObject(m2));
  // names
  ok("names",HasNameOf(L"ClockButton",WinPart::Clock)&&HasNameOf(L"NotificationCenterButton",WinPart::Clock)&&HasNameOf(L"LaunchListButton",WinPart::Start)&&!HasNameOf(L"",WinPart::Search)&&!HasNameOf(L"RootGrid",WinPart::Clock)&&!HasClassOf(L"",WinPart::Clock)&&IsSearchClass(L"Taskbar.SearchBoxButton"));
  // the real message box, for 2 s
  wchar_t t[]=L"Taskbar Fluent Media Player",b[]=L"Test of the mod's message. It closes by itself."; DWORD r=0; BOOL sent=WTSSendMessageW(WTS_CURRENT_SERVER_HANDLE,WTS_CURRENT_SESSION,t,sizeof(t)-2,b,sizeof(b)-2,MB_OK|MB_ICONWARNING,2,&r,TRUE);
  printf("message box: sent %d answer %lu (32000 = shown, timed out)\n",sent,r); ok("Windows shows the message",sent&&(r==32000||r==IDOK));
  printf("%d failed\n",bad); return bad; }''')
