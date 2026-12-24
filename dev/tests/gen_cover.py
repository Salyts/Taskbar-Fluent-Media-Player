# Writes cover.cpp: which cover shows while the next one is still on its way.
import sys
s=open(sys.argv[1],encoding='utf-8',newline='').read().replace('\r\n','\n')
def fn(sig): i=s.index(sig); return s[i:s.index('\n}\n',i)+3]
def part(a,b): i=s.index(a); return s[i:s.index(b,i)]
body=(part('struct CoverWait {','static void LookForCoverIn(')+'static void LookForCoverIn(int ms);\n'+fn('static void KeepCoverWhileWaiting(')).replace('GetTickCount64()','T').replace('ULONGLONG','uint64_t').replace('BYTE','uint8_t')
open('cover.cpp','w',encoding='utf-8').write('''#include <string>
#include <vector>
#include <mutex>
#include <cstdint>
#include <cstdio>
#include <iterator>
static uint64_t T=1000000; static std::vector<int> looks;
#define Wh_Log(...) (void)0
'''+body+r'''
static void LookForCoverIn(int ms){ if(ms>0) looks.push_back(ms); }
static int bad=0; static void ok(const char*w,bool v){printf("%s %s\n",v?"ok  ":"FAIL",w);bad+=!v;}
using B=std::vector<uint8_t>;
static B fetch(const wchar_t*app,const wchar_t*song,B b,bool whole){ uint64_t h=b.size(); KeepCoverWhileWaiting(app,song,whole,b,h); return b; }
int main(){
  const B c1{1,1,1},c2{2,2},cut{2}; 
  ok("first song shows its cover",fetch(L"sp",L"a",c1,true)==c1&&looks.empty());
  T+=180000; ok("3 min later, details first: last cover stays",fetch(L"sp",L"b",{},false)==c1); ok("and it looks again soon",looks==std::vector<int>{800});
  T+=100; fetch(L"sp",L"b",{},false); ok("a burst doesn't queue more",looks.size()==1);
  T+=700; ok("cover there at the second look",fetch(L"sp",L"b",c2,true)==c2&&looks.size()==1);
  T+=5000; ok("app drops it for the same song: kept",fetch(L"sp",L"b",{},false)==c2); looks.clear();
  T+=180000; int n=0; B last; for(;;){ size_t k=looks.size(); last=fetch(L"sp",L"no cover",{},false); if(looks.size()==k) break; T+=looks.back(); if(++n>50) break; }
  ok("a song without one: 4 looks, then stops",n==4&&looks==std::vector<int>({800,2000,5000,15000})); ok("and shows none, not the old one",last.empty());
  looks.clear(); T+=1000; ok("other app: never the first app's cover",fetch(L"yt",L"v",{},false).empty()&&looks.size()==1);
  T+=800; ok("a cut-off image shows but looks again",fetch(L"yt",L"v",cut,false)==cut&&looks.size()==2); T+=2000; ok("whole one replaces it",fetch(L"yt",L"v",c2,true)==c2);
  T+=100; ok("a cut-off read never replaces a whole one",fetch(L"yt",L"v",cut,false)==c2);
  printf("%d failed\n",bad); return bad; }''')
