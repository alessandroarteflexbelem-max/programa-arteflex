from pathlib import Path
import subprocess as sp
import os,sys,shutil
root=Path(__file__).resolve().parents[1]
sp.run([sys.executable,str(root/'tools'/'embed-icon.py')],check=True)
work=root/'build'/'linux-intermediate'
work.mkdir(parents=True,exist_ok=True)
for p in ('installer.c','icon.h','arteflex.ico'):
    shutil.copy2(root/'src'/p,work/p)
os.chdir(work)
def run(*args): sp.run(args, check=True)
groups={
'KERNEL32':['ExitProcess','GetModuleFileNameW','GetCommandLineW','LocalFree','CopyFileW','CreateDirectoryW','GetFileAttributesW','DeleteFileW','RemoveDirectoryW','GetTempPathW','GetTempFileNameW','Sleep','CreateFileW','WriteFile','CloseHandle','lstrcmpiW'],
'SHELL32':['ShellExecuteW','SHGetFolderPathW','CommandLineToArgvW'],
'USER32':['MessageBoxW'],
'OLE32':['CoInitializeEx','CoUninitialize','CoCreateInstance'],
'ADVAPI32':['RegCreateKeyExW','RegSetValueExW','RegCloseKey','RegDeleteKeyW']
}
flags=['-mabi=ms','-ffreestanding','-fno-builtin','-fshort-wchar','-fno-stack-protector','-fno-asynchronous-unwind-tables','-fno-unwind-tables','-fno-ident','-fno-pie','-fno-pic','-mcmodel=large','-mno-red-zone','-O2','-fno-jump-tables']
for dll,funcs in groups.items():
    Path(dll+'.c').write_text('\n'.join('void '+f+'(void){}' for f in funcs))
    Path(dll+'.def').write_text('LIBRARY "'+dll+'.dll"\nEXPORTS\n'+'\n'.join(funcs)+'\n')
    run('gcc',*flags,'-c',dll+'.c','-o',dll+'.elf.o')
    run('objcopy','-O','pe-x86-64','-R','.comment','-R','.note.GNU-stack',dll+'.elf.o',dll+'.o')
    run('ld','-mi386pep','--dll','--entry','0','--out-implib','lib'+dll+'.a','-o',dll+'.dll',dll+'.o',dll+'.def')
run('gcc',*flags,'-Wall','-Wextra','-c','installer.c','-o','installer.elf.o')
run(sys.executable,str(root/'tools'/'elf_to_coff.py'),'installer.elf.o','installer-correct.o')
run('ld','-mi386pep','--subsystem','windows','--entry','entry','--major-subsystem-version','6','--minor-subsystem-version','0','--dynamicbase','--nxcompat','--high-entropy-va','-o','../ARTEFLEX_PRO_Instalador_Windows_x64.exe','installer-correct.o',*['lib'+d+'.a' for d in groups])

run(sys.executable,str(root/'tools'/'verify_pe.py'))
