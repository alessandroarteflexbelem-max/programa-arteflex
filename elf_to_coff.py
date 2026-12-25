"""Translate the small, freestanding AMD64 ELF object into a COFF object.
Retain symbol/addend mapping explicitly instead of using BFD's lossy cross-format relocation conversion.
"""
import struct as S,sys
from pathlib import Path
data=Path(sys.argv[1]).read_bytes()
assert data[:6]==b'\x7fELF\x02\x01'
eh=S.unpack_from('<16sHHIQQQIHHHHHH',data)
_,etype,emachine,_,_,_,shoff,_,_,_,_,shentsize,shnum,shstr=eh
assert etype==1 and emachine==62
sh=[S.unpack_from('<IIQQQQIIQQ',data,shoff+i*shentsize) for i in range(shnum)]
def section(i):
    off,size=sh[i][4:6]
    return data[off:off+size]
def cstr(b,o): return b[o:b.index(0,o)].decode()
names=[cstr(section(shstr),x[0]) for x in sh]
seclist=[]
for i,x in enumerate(sh):
    typ,flags=x[1:3]
    if not flags&2 or typ not in (1,8):continue
    name=names[i]
    n={'.text':'.text','.data':'.data','.bss':'.bss','.rodata.str2.2':'.rdstr2','.rodata.str2.8':'.rdstr8','.rodata':'.rdata','.lrodata':'.ricon'}.get(name)
    assert n, name
    align=x[8] or 1
    bits=(align.bit_length())<<20
    if flags&4: characteristics=0x60000020|bits
    elif typ==8: characteristics=0xC0000080|bits
    elif flags&1: characteristics=0xC0000040|bits
    else: characteristics=0x40000040|bits
    seclist.append(dict(old=i,name=n,raw=bytearray(section(i)) if typ!=8 else bytearray(),size=x[5],flags=characteristics,relocs=[]))
secmap={x['old']:j+1 for j,x in enumerate(seclist)}
symidx=next(i for i,x in enumerate(sh) if x[1]==2)
strtab=section(sh[symidx][6]);symdata=section(symidx)
symbols=[];symmap={}
strings=bytearray(b'\x00'*4)
def symname(name):
 b=name.encode()
 if len(b)<=8:return b.ljust(8,b'\0')
 o=len(strings);strings.extend(b+b'\0')
 return S.pack('<II',0,o)
for i in range(len(symdata)//24):
    off,info,other,ndx,val,size=S.unpack_from('<IBBHQQ',symdata,i*24)
    typ=info&15;bind=info>>4
    if i==0 or typ==4:continue
    if ndx not in secmap and ndx!=0:continue
    name=cstr(strtab,off) if off else '__af_sec_'+str(ndx)
    sc=2 if bind!=0 or ndx==0 else 3
    secnum=secmap.get(ndx,0)
    symmap[i]=len(symbols)
    symbols.append(symname(name)+S.pack('<IhHBB',val,secnum,0x20 if typ==2 else 0,sc,0))
for i,x in enumerate(sh):
    if x[1]!=4:continue
    target=x[7];assert target in secmap
    out=seclist[secmap[target]-1]
    for off in range(0,x[5],24):
        pos,info,add=S.unpack_from('<QQq',section(i),off)
        sy,typ=info>>32,info&0xffffffff
        assert typ==1,typ
        assert sy in symmap,(sy,typ)
        S.pack_into('<q',out['raw'],pos,add)
        out['relocs'].append(S.pack('<IIH',pos,symmap[sy],1))
base=20+40*len(seclist)
payload=bytearray();headers=[]
for x in seclist:
    rawoff=base+len(payload) if x['raw'] else 0
    payload.extend(x['raw'])
    reloff=base+len(payload) if x['relocs'] else 0
    for b in x['relocs']:payload.extend(b)
    headers.append(x['name'].encode().ljust(8,b'\x00')+S.pack('<IIIIIIHHI',0,0,x['size'],rawoff,reloff,0,len(x['relocs']),0,x['flags']))
symoff=base+len(payload)
S.pack_into('<I',strings,0,len(strings))
output=S.pack('<HHIIIHH',0x8664,len(seclist),0,symoff,len(symbols),0,0)+b''.join(headers)+payload+b''.join(symbols)+strings
Path(sys.argv[2]).write_bytes(output)
