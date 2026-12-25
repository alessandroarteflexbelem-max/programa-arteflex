import struct as S, subprocess as sp
from pathlib import Path
p=Path('../ARTEFLEX_PRO_Instalador_Windows_x64.exe');b=p.read_bytes()
pe=S.unpack_from('<I',b,0x3c)[0];assert b[:2]==b'MZ' and b[pe:pe+4]==b'PE\0\0'
machine,count,_,_,_,optsize,char=S.unpack_from('<HHIIIHH',b,pe+4);assert machine==0x8664
opt=pe+24;assert S.unpack_from('<H',b,opt)[0]==0x20b;assert S.unpack_from('<H',b,opt+68)[0]==2
base=S.unpack_from('<Q',b,opt+24)[0]
sections={}
for i in range(count):
 off=opt+optsize+i*40
 name=b[off:off+8].rstrip(b'\0').decode()
 size,va,rs,raw=S.unpack_from('<IIII',b,off+8)
 sections[name]=(size,va,rs,raw)
def bytes_at(va,n):
 rva=va-base
 for size,start,rs,raw in sections.values():
  if start<=rva<start+max(size,rs):
   assert rva-start+n<=rs
   return b[raw+rva-start:raw+rva-start+n]
 raise AssertionError(hex(va))
symbols={}
for line in sp.check_output(['nm','-n',str(p)],text=True).splitlines():
 parts=line.split()
 if len(parts)==3:
  try:symbols[parts[2]]=int(parts[0],16)
  except ValueError:pass
# Inspect every linked absolute relocation against the intended symbol plus addend.
obj=Path('installer-correct.o').read_bytes()
_,ns,_,symoff,nsyms,_,_=S.unpack_from('<HHIIIHH',obj)
strtab=obj[symoff+nsyms*18:]
def name(raw):
 if raw[:4]==bytes(4):
  off=S.unpack_from('<I',raw,4)[0];return strtab[off:strtab.index(0,off)].decode()
 return raw.rstrip(b'\0').decode()
n=0
for j in range(ns):
 at=20+j*40
 sn=obj[at:at+8].rstrip(b'\0').decode()
 _,_,size,raw,rel,_,num,_,_=S.unpack_from('<IIIIIIHHI',obj,at+8)
 if not num:continue
 assert sn=='.text'
 for k in range(num):
  addr,idx,t=S.unpack_from('<IIH',obj,rel+k*10)
  assert t==1
  sname=name(obj[symoff+idx*18:symoff+idx*18+8])
  add=S.unpack_from('<q',obj,raw+addr)[0]
  wanted=symbols[sname]+add
  got=S.unpack('<Q',bytes_at(symbols['__af_sec_1']+addr,8))[0]
  assert wanted==got,(sname,hex(got),hex(wanted))
  n+=1
assert bytes_at(symbols['url'],2*len('https://arteflex-pro-gestao.centeredlinen256.chatgpt.site')).decode('utf-16le')=='https://arteflex-pro-gestao.centeredlinen256.chatgpt.site'
assert bytes_at(symbols['ICON_DATA'],len(Path('arteflex.ico').read_bytes()))==Path('arteflex.ico').read_bytes()
print(f'PASS: PE GUI x64, {n} endereços absolutos verificados, endereço e ícone conferidos.')
