import re,base64
from pathlib import Path
s='\n'.join(Path(f'src/{f}.h').read_text() for f in ['common','paint'])
s=re.sub(r'^int (beatAt|beatLen)\[57\]=\{([^}]+)\};',r'const \1=[\2];',s,flags=re.M)
def enums(m):
    r=[];i=0
    for p in m[1].split(','):
        name,eq,v=p.strip().partition('=')
        if eq:i=int(v,0)
        r.append(name+'='+str(i));i+=1
    return 'const '+','.join(r)+';'
s=re.sub(r'enum \{([^}]+)\};',enums,s)
s=re.sub(r'^(?:str|int|void) (\w+)\(([^)]*)\)\{',lambda m:'function '+m[1]+'('+re.sub(r'\b(int|str) ','',m[2])+'){',s,flags=re.M)
s=re.sub(r'^int (\w+)\[(\w+)\];',r'let \1=new Int32Array(\2);',s,flags=re.M)
s=re.sub(r'^int ([A-Za-z0-9_,]+);',lambda m:'let '+','.join(t+'=0' for t in m[1].split(','))+';',s,flags=re.M)
s=re.sub(r'\b(?:int|str) (\w+)',r'let \1',s)
template=Path('src/demo.html').read_text().replace('// COMMON',s)
for i in range(12):template=template.replace(f"'img:{i}'",f"'data:image/webp;base64,{base64.b64encode(Path(f'assets/{i}.webp').read_bytes()).decode()}'")
template=template.replace('img:4','data:image/png;base64,'+base64.b64encode(Path('assets/icon.png').read_bytes()).decode())
for key in ["session","ring"]:
 data=base64.b64encode(Path("assets/"+key+".mp3").read_bytes()).decode()
 template=template.replace("%AUDIO_"+key+"%",data)
Path('dist/肛铁侠-2.1-来电体验版.html').write_text(template)
Path('work/check.js').write_text(s)
