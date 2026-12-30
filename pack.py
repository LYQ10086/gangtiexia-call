import re,struct,subprocess as sp,sys
from pathlib import Path as P
work=P('work');work.mkdir(exist_ok=True)
P('dist').mkdir(exist_ok=True)
run=lambda *args:sp.run(args,check=True)
run('bash','compile','src/win.c')
dlls={}
for row in P('src/winapi.h').read_text().splitlines():
 if row.startswith('// ') and len(row.split())==2:
  dll=row.split()[1];dlls[dll]=[]
 if row.startswith('extern '):dlls[dll].append(row.split('(')[0].split()[-1])
libs=[]
for dll,funcs in dlls.items():
 stub='work/'+dll
 libs.append(stub+'.a')
 P(stub+'.def').write_text(f'LIBRARY {dll}.dll\nEXPORTS\n'+'\n'.join(funcs)+'\n')
 P(stub+'.s').write_text('.text\n'+''.join(f'.globl {func}\n{func}: ret\n' for func in funcs))
 run(sys.executable,'buildobj.py',stub+'.s',stub+'.obj')
 run('ld','-mi386pep','--dll','-e','0','--out-implib',stub+'.a',stub+'.obj',stub+'.def','-o',stub+'.dll')
res='.section .rdata,"dr"\n'
for i in range(12):res+=f'.balign 8\n.globl img{i},end{i}\nimg{i}:\n.incbin "assets/{i}.png"\nend{i}:\n'
for name in ['session','ring']:
 res+=f'.balign 8\n.globl {name}Wav\n{name}Wav:\n.incbin "assets/{name}.wav"\n'
res+='.section .rsrc,"dr"\n.balign 4\nroot:\n.long 0,0,0,0x30000\n'
P('work/group.bin').write_bytes(struct.pack('<HHHBBBBHHIH',0,1,1,64,64,0,0,1,32,P('assets/icon.png').stat().st_size,1))
items=[(3,1,'assets/icon.png'),(14,101,'work/group.bin'),(24,1,'src/app.manifest')]
for kind,n,file in items:res+=f'.long {kind},0x80000000+(rt{kind}-root)\n'
for kind,n,file in items:res+=f'rt{kind}:\n.long 0,0,0,0x10000,{n},0x80000000+(id{kind}-root)\n'
for kind,n,file in items:res+=f'id{kind}:\n.long 0,0,0,0x10000,0,entry{kind}-root\n'
for kind,n,file in items:res+=f'entry{kind}:\n.rva data{kind}\n.long {P(file).stat().st_size},0,0\n'
for kind,n,file in items:res+=f'.balign 4\ndata{kind}:\n.incbin "{file}"\n'
P('work/assets.s').write_text(res)
run(sys.executable,'buildobj.py','work/assets.s','work/assets.obj')
run('ld','-mi386pep','-s','-e','entry','--subsystem','windows:6.0','--dynamicbase','--nxcompat','--no-insert-timestamp','--stack','2097152,65536','-o','dist/GangTieXia.exe','work/w.obj','work/assets.obj',*libs)
