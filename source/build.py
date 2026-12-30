"""Build a small x64 PE using GCC's Microsoft x64 calling convention.
No third-party runtime is included. Requires gcc, GNU ld and objcopy."""
import struct as s, subprocess as sp, pathlib as p
P=lambda f,*v:s.pack('<'+f,*v)
def align(n,a): return (n+a-1)&-a
def pad(b,n): return b+b'\0'*(n-len(b))
base=0x140000000
imports={'USER32.dll':['MessageBoxW'],'ADVAPI32.dll':['RegOpenKeyExW','RegQueryValueExW','RegSetValueExW','RegCloseKey'],'KERNEL32.dll':['ExitProcess']}
idata=bytearray(20*(len(imports)+1))
def add(b,a=1):
    idata.extend(b'\0'*(align(len(idata),a)-len(idata))); offset=len(idata); idata.extend(b); return offset
syms={}
for i,(dll,names) in enumerate(imports.items()):
    name=add(dll.encode()+b'\0')
    names_rva=[0x3000+add(b'\0\0'+n.encode()+b'\0',2) for n in names]
    table=b''.join(P('Q',r) for r in names_rva+[0])
    ilt=add(table,8); iat=add(table,8)
    idata[20*i:20*i+20]=P('IIIII',0x3000+ilt,0,0,0x3000+name,0x3000+iat)
    for j,n in enumerate(names): syms['p'+n]=base+0x3000+iat+j*8
script='ENTRY(entry)\nSECTIONS { . = 0x140001000; .text : { *(.text*) *(.rodata*) } . = 0x140002000; .data : { *(.data*) *(.bss*) BYTE(0) } /DISCARD/ : { *(.comment*) *(.note*) *(.eh_frame*) } }\n'
script+='\n'.join(f'{k} = {v:#x};' for k,v in syms.items())
p.Path('layout.ld').write_text(script)
sp.run(['gcc','-c','restore.c','-o','restore.o','-Os','-fshort-wchar','-mabi=ms','-mno-red-zone','-ffreestanding','-fpie','-fno-stack-protector','-fno-asynchronous-unwind-tables','-fno-unwind-tables','-fno-builtin','-Wall','-Wextra'],check=True)
sp.run(['ld','-T','layout.ld','-o','restore.elf','restore.o'],check=True)
for name in ['text','data']:
    sp.run(['objcopy','-O','binary','-j','.'+name,'restore.elf',name+'.bin'],check=True)
entry=int(next(l.split()[0] for l in sp.check_output(['nm','restore.elf'],text=True).splitlines() if l.endswith(' T entry')),16)-base
manifest=b'<?xml version="1.0" encoding="UTF-8" standalone="yes"?><assembly xmlns="urn:schemas-microsoft-com:asm.v1" manifestVersion="1.0"><assemblyIdentity version="1.0.0.0" processorArchitecture="amd64" name="RestoreC" type="win32"/><trustInfo xmlns="urn:schemas-microsoft-com:asm.v3"><security><requestedPrivileges><requestedExecutionLevel level="requireAdministrator" uiAccess="false"/></requestedPrivileges></security></trustInfo></assembly>'
def directory(id,target,sub=True): return P('IIHHHHII',0,0,0,0,0,1,id,target|(0x80000000 if sub else 0))
rsrc=directory(24,24)+directory(1,48)+directory(1033,72,False)+P('IIII',0x4000+88,len(manifest),65001,0)+manifest
reloc=P('IIHH',0x1000,12,0,0)
sections=[('.text',0x1000,p.Path('text.bin').read_bytes(),0x60000020),('.data',0x2000,p.Path('data.bin').read_bytes(),0xc0000040),('.idata',0x3000,bytes(idata),0xc0000040),('.rsrc',0x4000,rsrc,0x40000040),('.reloc',0x5000,reloc,0x42000040)]
assert all(len(b)<=4096 for _,_,b,_ in sections)
header_size=0x400
dos=bytearray(0x80); dos[:2]=b'MZ'; dos[0x3c:0x40]=P('I',0x80)
coff=P('HHIIIHH',0x8664,len(sections),0,0,0,240,0x22)
opt=P('HBBIIIIIQIIHHHHHHIIIIHHQQQQII',0x20b,1,0,align(len(sections[0][2]),512),sum(align(len(x[2]),512) for x in sections[1:]),0,entry,0x1000,base,4096,512,6,0,0,0,6,0,0,0x6000,header_size,0,2,0x8160,0x100000,0x1000,0x100000,0x1000,0,16)
dirs=[(0,0)]*16
dirs[1]=(0x3000,20*(len(imports)+1));dirs[2]=(0x4000,len(rsrc));dirs[5]=(0x5000,len(reloc))
opt+=b''.join(P('II',*d) for d in dirs)
assert len(opt)==240
headers=bytes(dos)+b'PE\0\0'+coff+opt
raw=header_size; body=b''
for name,rva,data,flags in sections:
    size=align(len(data),512)
    headers+=P('8sIIIIIIHHI',name.encode(),len(data),rva,size,raw,0,0,0,0,flags)
    body+=pad(data,size);raw+=size
p.Path('Restore_C.exe').write_bytes(pad(headers,header_size)+body)
