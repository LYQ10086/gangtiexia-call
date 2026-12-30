import sys,ctypes as c,re
lib=c.CDLL('libLLVM-19.so')
def use(name,ret,*types):
    f=getattr(lib,'LLVM'+name);f.restype=ret;f.argtypes=list(types);return f
v=c.c_void_p;s=c.c_char_p;i=c.c_int
for n in ['TargetInfo','Target','TargetMC','AsmParser','AsmPrinter']:use('InitializeX86'+n,None)()
triple=b'x86_64-w64-windows-gnu'
tar=v();e=s()
assert use('GetTargetFromTriple',i,s,v,v)(triple,c.byref(tar),c.byref(e))==0,e.value
tm=use('CreateTargetMachine',v,v,s,s,s,i,i,i)(tar,triple,b'generic',b'',2,0,0)
m=use('ModuleCreateWithName',v,s)(b'reminder')
use('SetTarget',None,v,s)(m,triple)
a=open(sys.argv[1]).read()
a=re.sub(r'^\s*\.(?:file|type|size|ident|section\s+\.note|hidden|local)\b.*$', '',a,flags=re.M)
a=re.sub(r'\.section\s+\.rodata[^\n]*','.section .rdata,"dr"',a)
a=re.sub(r'\.section\s+\.data.rel.ro[^\n]*','.section .rdata,"dr"',a)
a=re.sub(r'\.align\s+(\d+)\s*$',r'.balign \1',a,flags=re.M)
a=re.sub(r'\.string\s+',r'.asciz ',a)
a=re.sub(r'\.comm\s+([^,]+),(\d+),(\d+)',lambda m:'.comm '+m[1]+','+m[2]+','+str(int(m[3]).bit_length()-1),a)
a=a.encode()
use('SetModuleInlineAsm2',None,v,s,c.c_size_t)(m,a,len(a))
assert not use('TargetMachineEmitToFile',i,v,v,s,i,v)(tm,m,sys.argv[2].encode(),1,c.byref(e)),e.value
