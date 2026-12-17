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
function run(){
 stop();
 let data=input.value;
 if(id==='41'&&parseInt(data)>100000)return show('Максимальный размер — 100 000.','Проверьте ввод',true);
 if(id==='61'){
   let [word,...lines]=data.split('\n');
   if(lines.includes('---'))return show('Строка --- зарезервирована для разделителя.','Проверьте ввод',true);
   data=lines.join('\n')+'\n---\n'+word;
 }
 show('','Выполняется…');
 worker=new Worker('worker.js');
 timer=setTimeout(()=>{stop();show('Сократите ввод или увеличьте шаг.','Лимит времени',true)},8000);
 worker.onmessage=({data:{code,text}})=>{
   stop();let bad=code||/Ошибка|деление на ноль|не определено/i.test(text);
   show(text.replace(/: (?=Введите |U = |Исходн|Преобраз|Количество |Текст со |Список,|Родились|Команда: |Ошибка|Массив |Элемент)/g,':\n'),bad?'Проверьте ввод':'Готово',bad)
 };
 worker.onerror=()=>{stop();show('Не удалось запустить модуль. Перезагрузите страницу.','Ошибка',true)};
 worker.postMessage({id,input:data})
}
function reset(){input.value=tasks[id][Number(examples.value)+2];run()}
async function render(){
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
 if(id===current)$('#code').textContent=src;
}
input.oninput=()=>{stop();show('Нажмите «Запустить» для расчёта.','Ввод изменён')};
input.onkeydown=e=>{if(e.ctrlKey&&e.key==='Enter')run()};
$('#run').onclick=run;examples.onchange=$('#reset').onclick=reset;
$('#copy').onclick=async()=>{await navigator.clipboard.writeText(result.textContent);$('#copy').textContent='Скопировано';setTimeout(()=>$('#copy').textContent='Копировать',1400)};
onhashchange=render;render()
