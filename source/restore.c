/* Windows x64, UTF-16 strings, no external runtime. */
typedef unsigned int DWORD;
typedef long long HKEY;
typedef const __WCHAR_TYPE__ *LPCWSTR;
typedef unsigned char BYTE;
extern int (*pMessageBoxW)(void*, LPCWSTR, LPCWSTR, DWORD);
extern int (*pRegOpenKeyExW)(HKEY,LPCWSTR,DWORD,DWORD,HKEY*);
extern int (*pRegQueryValueExW)(HKEY,LPCWSTR,void*,DWORD*,BYTE*,DWORD*);
extern int (*pRegSetValueExW)(HKEY,LPCWSTR,DWORD,DWORD,const BYTE*,DWORD);
extern int (*pRegCloseKey)(HKEY);
extern void (*pExitProcess)(DWORD) __attribute__((noreturn));
static const __WCHAR_TYPE__ title[] = L"החזרת כונן C";
static const __WCHAR_TYPE__ path[] = L"Software\\Microsoft\\Windows\\CurrentVersion\\Policies\\Explorer";
static int changed, errors;
static void clear(HKEY key, LPCWSTR name) {
    DWORD value=0, size=4, type=0;
    int r=pRegQueryValueExW(key,name,0,&type,(BYTE*)&value,&size);
    if (r==2) return;
    if (r || type!=4 || size!=4) { errors++; return; }
    if (!(value & 4)) return;
    value &= ~4u;
    if (pRegSetValueExW(key,name,0,4,(BYTE*)&value,4)) errors++;
    else changed++;
}
static void restore(HKEY root) {
    HKEY h=0;
    int r=pRegOpenKeyExW(root,path,0,0x0103,&h);
    if (r==2 || r==3) return;
    if (r) {errors++;return;}
    clear(h,L"NoDrives"); clear(h,L"NoViewOnDrive"); pRegCloseKey(h);
}
void entry(void) {
    const DWORD rtl=0x00180000;
    int answer=pMessageBoxW(0,L"האם להחזיר את כונן C לתצוגה ולגישה בסייר הקבצים?\nהגבלות של כוננים אחרים לא ישתנו.",title,rtl|0x124);
    if(answer!=6) pExitProcess(0);
    restore((HKEY)0xffffffff80000001ULL);
    restore((HKEY)0xffffffff80000002ULL);
    if(errors) pMessageBoxW(0,L"חלק מההגדרות לא ניתנו לשינוי. בדוק הרשאות ומדיניות מערכת.",title,rtl|0x30);
    else if(changed) pMessageBoxW(0,L"התיקון הסתיים. צא מהחשבון והיכנס מחדש, או הפעל מחדש את המחשב.",title,rtl|0x40);
    else pMessageBoxW(0,L"לא נמצאה הגדרה שמסתירה את כונן C ברג׳יסטרי שנבדק. ייתכן שההסתרה נובעת ממדיניות אחרת.",title,rtl|0x40);
    pExitProcess(errors?1:0);
}
