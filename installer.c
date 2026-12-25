// ARTEFLEX PRO per-user installer/launcher. Microsoft Win32 ABI; no downloads.
typedef unsigned short WCHAR;
typedef unsigned int DWORD;
typedef int BOOL;
typedef int HRESULT;
typedef void *HANDLE;
typedef void *HKEY;
typedef unsigned long long UPTR;
typedef struct { DWORD a; unsigned short b,c; unsigned char d[8]; } GUID;
#define NULL ((void*)0)
#define MAXP 1024
#define INVALID_FILE_ATTRIBUTES 0xffffffffu
#define INVALID_HANDLE_VALUE ((HANDLE)(UPTR)-1)
#define HKCU ((HKEY)(UPTR)0xffffffff80000001ULL)
#define MB_OK 0
#define MB_OKCANCEL 1
#define MB_ICONERROR 0x10
#define MB_ICONQUESTION 0x20
#define MB_ICONINFO 0x40
#define MB_DEFBUTTON2 0x100
#define IDOK 1
#define SW_SHOWNORMAL 1
#define KEY_SET_VALUE 2u
#define REG_SZ 1u
#define REG_DWORD 4u
#define HR_OK(x) ((x)>=0)
extern void ExitProcess(DWORD);
extern DWORD GetModuleFileNameW(HANDLE,WCHAR*,DWORD);
extern WCHAR *GetCommandLineW(void);
extern WCHAR **CommandLineToArgvW(const WCHAR*,int*);
extern HANDLE LocalFree(HANDLE);
extern BOOL CopyFileW(const WCHAR*,const WCHAR*,BOOL);
extern BOOL CreateDirectoryW(const WCHAR*,void*);
extern DWORD GetFileAttributesW(const WCHAR*);
extern BOOL DeleteFileW(const WCHAR*);
extern BOOL RemoveDirectoryW(const WCHAR*);
extern DWORD GetTempPathW(DWORD,WCHAR*);
extern unsigned int GetTempFileNameW(const WCHAR*,const WCHAR*,unsigned int,WCHAR*);
extern void Sleep(DWORD);
extern HANDLE CreateFileW(const WCHAR*,DWORD,DWORD,void*,DWORD,DWORD,HANDLE);
extern BOOL WriteFile(HANDLE,const void*,DWORD,DWORD*,void*);
extern BOOL CloseHandle(HANDLE);
extern int lstrcmpiW(const WCHAR*,const WCHAR*);
extern int MessageBoxW(HANDLE,const WCHAR*,const WCHAR*,unsigned int);
extern HANDLE ShellExecuteW(HANDLE,const WCHAR*,const WCHAR*,const WCHAR*,const WCHAR*,int);
extern HRESULT SHGetFolderPathW(HANDLE,int,HANDLE,DWORD,WCHAR*);
extern HRESULT CoInitializeEx(void*,DWORD);
extern void CoUninitialize(void);
extern HRESULT CoCreateInstance(const GUID*,void*,DWORD,const GUID*,void**);
extern int RegCreateKeyExW(HKEY,const WCHAR*,DWORD,WCHAR*,DWORD,DWORD,void*,HKEY*,DWORD*);
extern int RegSetValueExW(HKEY,const WCHAR*,DWORD,DWORD,const unsigned char*,DWORD);
extern int RegCloseKey(HKEY);
extern int RegDeleteKeyW(HKEY,const WCHAR*);
#include "icon.h"
static const WCHAR title[]=L"ARTEFLEX PRO";
static const WCHAR url[]=L"https://arteflex-pro-gestao.centeredlinen256.chatgpt.site";
static const WCHAR regpath[]=L"Software\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\ArteflexPro";
static WCHAR own[MAXP],local[MAXP],programsRoot[MAXP],installDir[MAXP],launcher[MAXP],iconPath[MAXP],desktopDir[MAXP],menuDir[MAXP],desktopLink[MAXP],menuLink[MAXP],uninstallCmd[MAXP],tempDir[MAXP],tempName[MAXP],tempExe[MAXP];
static unsigned int slen(const WCHAR *s){unsigned int i=0;while(s&&s[i])++i;return i;}
static int cat(WCHAR *dst,const WCHAR *s){unsigned int d=slen(dst),n=slen(s);if(d+n>=MAXP)return 0;for(unsigned int i=0;i<=n;i++)dst[d+i]=s[i];return 1;}
static int copy(WCHAR *dst,const WCHAR *s){dst[0]=0;return cat(dst,s);}
static int join(WCHAR *dst,const WCHAR *a,const WCHAR *b){return copy(dst,a)&&cat(dst,L"\\")&&cat(dst,b);}
static int isdir(const WCHAR *p){DWORD a=GetFileAttributesW(p);return a!=INVALID_FILE_ATTRIBUTES&&(a&0x10)!=0;}
static int mkdir_ok(const WCHAR *p){return CreateDirectoryW(p,NULL)||isdir(p);}
static void msg(const WCHAR *s,unsigned flags){MessageBoxW(NULL,s,title,flags);}
static int confirm(const WCHAR *s){return MessageBoxW(NULL,s,title,MB_OKCANCEL|MB_ICONQUESTION|MB_DEFBUTTON2)==IDOK;}
static int paths(void){
 if(SHGetFolderPathW(NULL,0x001c,NULL,0,local)<0||SHGetFolderPathW(NULL,0x0010,NULL,0,desktopDir)<0||SHGetFolderPathW(NULL,0x0002,NULL,0,menuDir)<0)return 0;
 return join(programsRoot,local,L"Programs")&&join(installDir,programsRoot,L"ARTEFLEX PRO")&&join(launcher,installDir,L"ArteflexPro.exe")&&join(iconPath,installDir,L"Arteflex.ico")&&join(desktopLink,desktopDir,L"ARTEFLEX PRO.lnk")&&join(menuLink,menuDir,L"ARTEFLEX PRO.lnk");
}
static int open_app(void){UPTR r=(UPTR)ShellExecuteW(NULL,L"open",url,NULL,NULL,SW_SHOWNORMAL);if(r<=32){msg(L"Nao foi possivel abrir o navegador. Acesse o endereco do ARTEFLEX PRO pelo Chrome ou Edge.",MB_OK|MB_ICONERROR);return 0;}return 1;}
static int save_icon(void){HANDLE f=CreateFileW(iconPath,0x40000000u,0,NULL,2,0x80,NULL);if(f==INVALID_HANDLE_VALUE)return 0;DWORD written=0;BOOL ok=WriteFile(f,ICON_DATA,(DWORD)sizeof ICON_DATA,&written,NULL);CloseHandle(f);return ok&&written==sizeof ICON_DATA;}
static const GUID CLSID_ShellLink={0x00021401,0,0,{0xC0,0,0,0,0,0,0,0x46}};
static const GUID IID_IShellLinkW={0x000214f9,0,0,{0xC0,0,0,0,0,0,0,0x46}};
static const GUID IID_IPersistFile={0x0000010b,0,0,{0xC0,0,0,0,0,0,0,0x46}};
static void **vt(void *obj){return *(void***)obj;}
static void release(void *obj){if(obj)((DWORD(*)(void*))vt(obj)[2])(obj);}
static int save_link(const WCHAR *path){
 void *link=NULL,*file=NULL;HRESULT result=CoCreateInstance(&CLSID_ShellLink,NULL,1,&IID_IShellLinkW,&link);if(!HR_OK(result)||!link)return 0;
 // IShellLinkW setters; IPersistFile::Save.
 result=((HRESULT(*)(void*,const WCHAR*))vt(link)[20])(link,launcher);
 if(HR_OK(result))result=((HRESULT(*)(void*,const WCHAR*))vt(link)[10])(link,L"--launch");
 if(HR_OK(result))result=((HRESULT(*)(void*,const WCHAR*))vt(link)[7])(link,L"ARTEFLEX PRO - Gestao de vendas e producao");
 if(HR_OK(result))result=((HRESULT(*)(void*,const WCHAR*))vt(link)[9])(link,installDir);
 if(HR_OK(result))result=((HRESULT(*)(void*,const WCHAR*,int))vt(link)[17])(link,iconPath,0);
 if(HR_OK(result))result=((HRESULT(*)(void*,int))vt(link)[15])(link,SW_SHOWNORMAL);
 if(HR_OK(result))result=((HRESULT(*)(void*,const GUID*,void**))vt(link)[0])(link,&IID_IPersistFile,&file);
 if(HR_OK(result)&&file)result=((HRESULT(*)(void*,const WCHAR*,BOOL))vt(file)[6])(file,path,1);
 release(file);release(link);return HR_OK(result);
}
static int regstr(HKEY key,const WCHAR *name,const WCHAR *value){return RegSetValueExW(key,name,0,REG_SZ,(const unsigned char*)value,(slen(value)+1)*2)==0;}
static int register_app(void){
 HKEY key=NULL;DWORD one=1;
 if(RegCreateKeyExW(HKCU,regpath,0,NULL,0,KEY_SET_VALUE,NULL,&key,NULL)!=0)return 0;
 uninstallCmd[0]=0;int ok=cat(uninstallCmd,L"\"")&&cat(uninstallCmd,launcher)&&cat(uninstallCmd,L"\" --uninstall");
 if(ok)ok=regstr(key,L"DisplayName",L"ARTEFLEX PRO")&&regstr(key,L"DisplayVersion",L"2.0")&&regstr(key,L"Publisher",L"ARTEFLEX")&&regstr(key,L"InstallLocation",installDir)&&regstr(key,L"DisplayIcon",iconPath)&&regstr(key,L"UninstallString",uninstallCmd)&&regstr(key,L"URLInfoAbout",url);
 if(ok)ok=RegSetValueExW(key,L"NoModify",0,REG_DWORD,(const unsigned char*)&one,4)==0&&RegSetValueExW(key,L"NoRepair",0,REG_DWORD,(const unsigned char*)&one,4)==0;
 RegCloseKey(key);return ok;
}
static int installed(void){return GetFileAttributesW(launcher)!=INVALID_FILE_ATTRIBUTES;}
static int install(void){
 if(!confirm(L"Instalar o ARTEFLEX PRO neste computador?\n\nO instalador criara atalhos na Area de Trabalho e no menu Iniciar. O aplicativo usa o navegador e a Internet. Os dados ficam no sistema na nuvem.\n\nNenhum dado da empresa sera preenchido automaticamente."))return 0;
 if(!mkdir_ok(programsRoot)||!mkdir_ok(installDir)){msg(L"Nao foi possivel criar a pasta de instalacao. Verifique a permissao de escrita da sua conta do Windows.",MB_OK|MB_ICONERROR);return 1;}
 if(lstrcmpiW(own,launcher)!=0&&!CopyFileW(own,launcher,0)){msg(L"Nao foi possivel copiar o aplicativo. Feche o ARTEFLEX PRO e tente novamente.",MB_OK|MB_ICONERROR);return 1;}
 if(!save_icon()){msg(L"O aplicativo foi copiado, mas o icone nao foi instalado. Tente executar o instalador novamente.",MB_OK|MB_ICONERROR);return 1;}
 HRESULT c=CoInitializeEx(NULL,2);int a=0,b=0;
 if(HR_OK(c)){a=save_link(desktopLink);b=save_link(menuLink);CoUninitialize();}
 int r=register_app();
 if(!a||!b||!r){msg(L"A instalacao foi parcialmente concluida. Nao foi possivel criar todos os atalhos ou o registro de desinstalacao. Execute o instalador novamente ou abra o aplicativo pelo endereco online.",MB_OK|MB_ICONERROR);return 1;}
 msg(L"Instalacao concluida!\n\nAbra o ARTEFLEX PRO pelo atalho na Area de Trabalho ou no menu Iniciar.\n\nEntre com a conta autorizada e cadastre os dados manualmente.",MB_OK|MB_ICONINFO);
 open_app();return 0;
}
static int cleanup(void){
 // Only the fixed installer-managed paths are removed. Cloud records are not affected.
 Sleep(700);DeleteFileW(desktopLink);DeleteFileW(menuLink);DeleteFileW(iconPath);
 for(int i=0;i<20&&GetFileAttributesW(launcher)!=INVALID_FILE_ATTRIBUTES;i++){DeleteFileW(launcher);Sleep(150);}
 int removed=GetFileAttributesW(launcher)==INVALID_FILE_ATTRIBUTES;
 if(removed){RemoveDirectoryW(installDir);RegDeleteKeyW(HKCU,regpath);msg(L"ARTEFLEX PRO removido deste computador. Os dados na nuvem foram preservados.",MB_OK|MB_ICONINFO);}
 else msg(L"Nao foi possivel remover todos os arquivos. Feche o aplicativo e tente desinstalar novamente.",MB_OK|MB_ICONERROR);
 return removed?0:1;
}
static int uninstall(void){
 if(!confirm(L"Remover o ARTEFLEX PRO deste computador?\n\nOs registros da empresa na nuvem nao serao apagados."))return 0;
 // Run cleanup from a temp copy so Windows can delete the installed executable.
 DWORD n=GetTempPathW(MAXP,tempDir);if(n==0||n>=MAXP||!GetTempFileNameW(tempDir,L"AFX",0,tempName)){msg(L"Nao foi possivel preparar a desinstalacao.",MB_OK|MB_ICONERROR);return 1;}
 if(!copy(tempExe,tempName)||!cat(tempExe,L".exe")||!CopyFileW(own,tempExe,0)){DeleteFileW(tempName);msg(L"Nao foi possivel preparar a desinstalacao.",MB_OK|MB_ICONERROR);return 1;}
 DeleteFileW(tempName);
 UPTR r=(UPTR)ShellExecuteW(NULL,L"open",tempExe,L"--cleanup",NULL,SW_SHOWNORMAL);
 if(r<=32){DeleteFileW(tempExe);msg(L"Nao foi possivel iniciar a desinstalacao.",MB_OK|MB_ICONERROR);return 1;}return 0;
}
void entry(void){
 if(!GetModuleFileNameW(NULL,own,MAXP)||!paths()){msg(L"Nao foi possivel identificar as pastas do Windows.",MB_OK|MB_ICONERROR);ExitProcess(1);}
 int argc=0;WCHAR **argv=CommandLineToArgvW(GetCommandLineW(),&argc);int mode=0;
 if(argv&&argc>1){if(lstrcmpiW(argv[1],L"--launch")==0)mode=1;else if(lstrcmpiW(argv[1],L"--uninstall")==0)mode=2;else if(lstrcmpiW(argv[1],L"--cleanup")==0)mode=3;}
 if(argv)LocalFree(argv);
 if(mode==1){ExitProcess(open_app()?0:1);}
 if(mode==2){ExitProcess(uninstall());}
 if(mode==3){ExitProcess(cleanup());}
 if(lstrcmpiW(own,launcher)==0&&installed()){ExitProcess(open_app()?0:1);}
 ExitProcess(install());
}
