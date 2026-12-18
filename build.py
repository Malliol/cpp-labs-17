from pathlib import Path
import subprocess,sys,re,tempfile
def adapt(s,id):
 s=re.sub(r'(?m)^.*(?:windows.h|conio.h|SetConsole|GetConsoleMode|GetStdHandle|DWORD mode).*$', '',s)
 if id=='71':
  s=s.split('LRESULT')[0].replace('HWND hEditNumber, hButtonFind, hEditResult;','').replace('wchar_t','char').replace('wstring','string').replace('L"','"')
  s='#include <iostream>\n'+re.sub(r'void NaytiReys.*?string num',r'int main(){ string buf; getline(cin,buf); string num',s,flags=re.S)
  s=re.sub('SetWindowTextW.*','cout << text << endl;',s)
 if id=='61':
  s=re.sub('void WaitKey.*?int main','int main',s,flags=re.S)
  s=re.sub('ifstream file.*?file.close\\(\\);','string text,line; while(getline(cin,line) && line!="---") text+=line+"\\\\n";',s,flags=re.S)
  s=s.replace('WaitKey();','')
 if id=='51':
  s=s.replace('srand(seed);','state=seed;').replace('rand()', 'nextRand()')
  s='static unsigned state; int nextRand(){state=214013u*state+2531011u;return (state>>16)&32767;}\n'+s
 if id=='91':
  s=re.sub(r'throw \w+\(("[^"]+")\);',r'{cout << \1 << endl; return_error();}',s)
  s='#include <cstdlib>\n[[noreturn]] void return_error(){std::exit(1); }\n'+s.replace('try {','{').split('catch(const exception')[0]+' } }'
 return s
debug='--debug' in sys.argv
if debug:
 from trace_cpp import instrument
 sys.argv.remove('--debug')
 Path('debug').mkdir(exist_ok=True)
with tempfile.TemporaryDirectory() as tmp:
 for f in sorted(Path('src').glob('*.cpp')):
  if len(sys.argv)>1 and f.stem not in sys.argv[1:]:continue
  t=Path(tmp)/f.name
  src=f.read_text(encoding='utf-8-sig')
  if debug:src=instrument(src,f.stem)
  t.write_text(adapt(src,f.stem),encoding='utf8')
  r=subprocess.run([sys.executable,'-m','ziglang','c++','-target','wasm32-wasi','-O2','-s','-fno-exceptions','-std=c++17',str(t),'-o',('debug/' if debug else 'wasm/')+f.stem+'.wasm'],capture_output=True)
  print(f.stem,r.returncode,r.stderr.decode(errors='replace')[-600:],flush=True)
  if r.returncode:sys.exit(1)

