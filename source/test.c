#include <assert.h>
#include <setjmp.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
typedef unsigned int DWORD;
typedef long long HKEY;
typedef const __WCHAR_TYPE__ *LPCWSTR;
typedef unsigned char BYTE;
#define MS __attribute__((ms_abi))
extern void MS entry(void);
static jmp_buf done;
static unsigned values[2][2];
static int allow, writes, exitcode, error;
static int MS box(void*a,LPCWSTR b,LPCWSTR c,DWORD flags) {return (flags&4)?(allow?6:7):1;}
static int MS openkey(HKEY r,LPCWSTR p,DWORD a,DWORD access,HKEY*h){*h=(r==(HKEY)0xffffffff80000001ULL)?1:2;assert(access==0x103);return 0;}
static int idx(LPCWSTR name) {return name[2]=='D'?0:1;}
static int MS query(HKEY k,LPCWSTR n,void*a,DWORD*t,BYTE*v,DWORD*l){*t=4;*l=4;memcpy(v,&values[k-1][idx(n)],4);return 0;}
static int MS set(HKEY k,LPCWSTR n,DWORD r,DWORD t,const BYTE*v,DWORD l){if(error)return 5;memcpy(&values[k-1][idx(n)],v,4);writes++;return 0;}
static int MS closekey(HKEY h){return 0;}
static void MS end(DWORD n){exitcode=n;longjmp(done,1);}
int (MS *pMessageBoxW)(void*,LPCWSTR,LPCWSTR,DWORD)=box;
int (MS *pRegOpenKeyExW)(HKEY,LPCWSTR,DWORD,DWORD,HKEY*)=openkey;
int (MS *pRegQueryValueExW)(HKEY,LPCWSTR,void*,DWORD*,BYTE*,DWORD*)=query;
int (MS *pRegSetValueExW)(HKEY,LPCWSTR,DWORD,DWORD,const BYTE*,DWORD)=set;
int (MS *pRegCloseKey)(HKEY)=closekey;
void (MS *pExitProcess)(DWORD)=end;
static void run(void){if(!setjmp(done))entry();}
int main(void){values[0][0]=7;values[0][1]=5;values[1][0]=12;values[1][1]=2;allow=0;run();assert(!writes&&values[0][0]==7);allow=1;run();assert(writes==3&&values[0][0]==3&&values[0][1]==1&&values[1][0]==8&&values[1][1]==2&&exitcode==0);values[0][0]=4;error=1;run();assert(exitcode==1&&values[0][0]==4);puts("PASS: cancel, clear C only, preserve other bits, report errors");}
