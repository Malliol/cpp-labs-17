from pathlib import Path
import tempfile,wasmtime as w
engine=w.Engine()
def run(path,data):
 with tempfile.TemporaryDirectory() as d:
  root=Path(d)
  (root/'in').write_bytes((data+'\n').encode())
  conf=w.WasiConfig()
  conf.stdin_file=str(root/'in')
  conf.stdout_file=str(root/'out')
  store=w.Store(engine)
  store.set_wasi(conf)
  linker=w.Linker(engine)
  linker.define_wasi()
  steps=[]
  linker.define_func('debug','step',w.FuncType([w.ValType.i32()]*3,[]),lambda n,p,l:steps.append(n))
  instance=linker.instantiate(store,w.Module.from_file(engine,path))
  try:instance.exports(store)['_start'](store)
  except w.ExitTrap as e:assert e.code==0
  store.close()
  return (root/'out').read_bytes(),steps
cases={11:'4 2',12:'1',13:'2 0 3 -12 -8 1',21:'1 2 3 4 5 0 7 8 9 10',22:' '.join(map(str,range(16))),31:'мама мыла раму мама',41:'6 4 8 15 16 23 42 15 99',51:'17',61:'Привет. Мир!\n---\nтест',71:'1205',81:'Анна\nОвен\n2 4 2001\n'*8+'4',91:'1 2 2 1 2 3 4\n2 2 2 2 0 0 2\n4\n6\n20\n0'}
for k,s in cases.items():
 a,_=run(f'wasm/{k}.wasm',s)
 b,t=run(f'debug/{k}.wasm',s)
 assert a==b and t and b,(k,t)
 print(k,len(t))
