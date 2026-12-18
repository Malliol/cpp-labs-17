onmessage=async({data:{id,input,debug}})=>{
 try{
 const bytes=new TextEncoder().encode(input+'\n'), out=new Uint8Array(160000);
 let pos=0,n=0,mem,code=0;
 const view=()=>new DataView(mem.buffer);
 function transfer(read,ptr,count,result){
   const v=view(),m=new Uint8Array(mem.buffer);
   let total=0;
   for(let j=0;j<count;j++,ptr+=8){
     const a=v.getUint32(ptr,true),len=v.getUint32(ptr+4,true);
     if(read){
       const part=bytes.subarray(pos,pos+len);
       m.set(part,a);pos+=part.length;total+=part.length;
     }else{
       if(n+len>out.length)throw Error('Слишком много строк вывода. Увеличьте шаг или сократите ввод.');
       out.set(m.subarray(a,a+len),n);n+=len;total+=len;
     }
   }
   v.setUint32(result,total,true);return 0;
 }
 const wasi={
   fd_read:(fd,...a)=>transfer(true,...a),fd_write:(fd,...a)=>transfer(false,...a),
   fd_seek:()=>70,fd_close:()=>0,fd_fdstat_get:(fd,p)=>{view().setUint8(p,2);return 0},
   environ_sizes_get:(a,b)=>{view().setUint32(a,0,true);view().setUint32(b,0,true);return 0},
   environ_get:()=>0,proc_exit:c=>{code=c;throw 'exit'}
 };
 const res=await fetch((debug?'debug/':'wasm/')+id+'.wasm');
 if(!res.ok)throw Error('Модуль недоступен. Обновите страницу.');
 const trace=[],decoder=new TextDecoder();
 function step(line,ptr,size){
   const vars=decoder.decode(new Uint8Array(mem.buffer,ptr,Math.min(size,2048)))+(size>2048?'…':'');
   trace.push({line,vars,end:decoder.decode(out.subarray(0,n)).length});
 }
 const {instance}=await WebAssembly.instantiate(await res.arrayBuffer(),{wasi_snapshot_preview1:wasi,debug:{step}});
 mem=instance.exports.memory;
 try{instance.exports._start()}catch(e){if(e!=='exit')throw e}
 postMessage({code,trace,text:new TextDecoder().decode(out.subarray(0,n))});
 }catch(e){postMessage({code:1,text:e.message})}
}
