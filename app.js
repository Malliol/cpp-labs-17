const $=q=>document.querySelector(q),input=$('#input'),result=$('#result'),examples=$('#examples');
let id,worker,timer;
function stop(){worker?.terminate();clearTimeout(timer)}
function show(text,status,bad=false){
 $('#status').textContent=status;$('#status').className=bad?'bad':'';
 result.replaceChildren();
 for(const [j,part] of text.split(/\x1b\[(?:7|0)m/).entries()){
   if(j%2){let m=document.createElement('mark');m.textContent=part;result.append(m)}
   else result.append(part)
 }
 result.scrollTop=0
}
function run(debug=false){
 hideTrace();
 stop();
 let data=input.value;
 if(id==='41'&&parseInt(data)>100000)return show('Максимальный размер — 100 000.','Проверьте ввод',true);
 if(id==='61'){
   let [word,...lines]=data.split('\n');
   if(lines.includes('---'))return show('Строка --- зарезервирована для разделителя.','Проверьте ввод',true);
   data=lines.join('\n')+'\n---\n'+word;
 }
 show('','Выполняется…');
 worker=new Worker('worker.js?v=2');
 timer=setTimeout(()=>{stop();show('Сократите ввод или увеличьте шаг.','Лимит времени',true)},8000);
 worker.onmessage=({data:{code,text,trace}})=>{
   stop();
   if(debug&&trace?.length)openTrace(trace,text);
   else if(debug)text+='\nНет записанных шагов. Проверьте входные данные.';
   let bad=code||/Ошибка|деление на ноль|не определено/i.test(text);
   show(text.replace(/: (?=Введите |U = |Исходн|Преобраз|Количество |Текст со |Список,|Родились|Команда: |Ошибка|Массив |Элемент)/g,':\n'),bad?'Проверьте ввод':'Готово',bad)
 };
 worker.onerror=()=>{stop();show('Не удалось запустить модуль. Перезагрузите страницу.','Ошибка',true)};
 worker.postMessage({id,input:data,debug})
}
function reset(){input.value=tasks[id][Number(examples.value)+2];run()}
async function render(){
 breaks.clear();source='';$('#debug').disabled=true;
 let key=location.hash.slice(1);
 id=Object.hasOwn(tasks,key)?key:'11';
 let lab=id[0],parts=Object.keys(tasks).filter(k=>k[0]===lab);
 $('nav').innerHTML=labs.map((name,i)=>'<a class="'+(i+1==lab?'active':'')+'" href="#'+(i+1)+'1"><span>0'+(i+1)+'</span>'+name+'</a>').join('');
 $('nav .active').scrollIntoView({block:'nearest',inline:'nearest'});
 $('#label').textContent='Лабораторная работа № '+lab;
 $('h1').textContent=tasks[id][0];
 $('#hint').textContent=tasks[id][1];
 $('#parts').innerHTML=parts.length===1?'':parts.map(k=>'<a class="'+(k===id?'active':'')+'" href="#'+k+'">Задание '+lab+'.'+k[1]+'</a>').join('');
 examples.innerHTML=tasks[id].slice(2).map((_,i)=>'<option value="'+i+'">Пример '+(i+1)+'</option>').join('');
 $('#download').href='src/'+id+'.cpp';$('#code').textContent='';
 reset();
 let current=id;
 const src=await fetch($('#download').href).then(r=>r.text());
 if(id===current){source=src;$('#code').textContent=src;$('#debug').disabled=false;}
}
input.oninput=()=>{hideTrace();stop();show('Нажмите «Запустить» для расчёта.','Ввод изменён')};
input.onkeydown=e=>{if(e.ctrlKey&&e.key==='Enter')run()};
$('#run').onclick=()=>run();examples.onchange=$('#reset').onclick=reset;
$('#copy').onclick=async()=>{await navigator.clipboard.writeText(result.textContent);$('#copy').textContent='Скопировано';setTimeout(()=>$('#copy').textContent='Копировать',1400)};
let frames=[],cursor=0,breaks=new Set(),source='',output='',rows=new Map();
function hideTrace(){
 frames=[];$('#debugger').hidden=true
}
function openTrace(list,text){
 if(!list.length)return;
 output=text;frames=list.slice(0,500);cursor=0;
 $('#limit').textContent=list.length>500?'Показаны первые 500 шагов.':'';
 $('#debugger').hidden=false;
 $('#scale').max=frames.length-1;
 drawSource();moveToStep(0);
 $('#debugger').scrollIntoView({block:'nearest'})
}
function drawSource(){
 const lines=$('#lines');lines.replaceChildren();rows.clear();
 const available=new Set(frames.map(f=>f.line));
 source.split('\n').forEach((value,i)=>{
   const n=i+1,row=document.createElement('div'),num=document.createElement('button');
   rows.set(n,row);num.textContent=n;num.disabled=!available.has(n);
   num.title=num.disabled?'Нет шага для этих данных':'Переключить точку останова';
   num.setAttribute('aria-label','Строка '+n);
   function refresh(){num.setAttribute('aria-pressed',breaks.has(n));row.classList.toggle('point',breaks.has(n))}
   num.onclick=()=>{if(breaks.has(n))breaks.delete(n);else breaks.add(n);refresh()};
   refresh();row.append(num,document.createTextNode(value));lines.append(row)
 });
}
function moveToStep(i){
 if(!frames.length)return;
 cursor=Math.max(0,Math.min(i,frames.length-1));
 const f=frames[cursor],line=rows.get(f.line),box=$('#lines');
 $('#step').textContent='Шаг '+(cursor+1)+' из '+frames.length+' · строка '+f.line;
 $('#scale').value=cursor;
 $('#prev').disabled=!cursor;$('#next').disabled=$('#continue').disabled=cursor===frames.length-1;
 $('#vars').textContent=f.vars;
 $('#partial').textContent=output.slice(0,f.end).replace(/\x1b\[\d+m/g,'')||'Пока пусто';
 $('#partial').scrollTop=$('#partial').scrollHeight;
 $('#lines .current')?.classList.remove('current');
 if(line){line.classList.add('current');box.scrollTop=line.offsetTop-box.clientHeight/2+14}
}
$('#prev').onclick=()=>moveToStep(cursor-1);
$('#next').onclick=()=>moveToStep(cursor+1);
$('#scale').oninput=e=>moveToStep(+e.target.value);
$('#continue').onclick=()=>{let i=cursor+1;while(i<frames.length&&!breaks.has(frames[i].line))i++;moveToStep(i)};
$('#closeDebug').onclick=hideTrace;
$('#debug').onclick=()=>run(true);


onhashchange=render;render()
