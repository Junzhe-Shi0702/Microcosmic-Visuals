"use strict";
const $=id=>document.getElementById(id), page=JSON.parse($("data").textContent), num=n=>Number(n).toLocaleString("en-US"), minsec=f=>Math.floor(f/3600)+":"+String((f%3600/60).toFixed(3)).padStart(6,"0"),make=(tag,c="",text="")=>{let n=document.createElement(tag);n.className=c;n.textContent=text;return n};
function setupTabs(id,rows,on,start=0){
 const bar=$(id),buttons=rows.map(q=>make("button","",q.title));
 function activate(index){buttons.forEach((el,i)=>el.setAttribute("aria-pressed",i===index?"true":"false"));on(rows[index],index)}
 buttons.forEach((el,i)=>{bar.append(el);el.addEventListener("click",()=>activate(i))});
 bar.addEventListener("keydown",ev=>{if(!["ArrowLeft","ArrowRight"].includes(ev.key))return;
 const next=(buttons.indexOf(ev.target)+(ev.key==="ArrowRight"?1:buttons.length-1))%buttons.length;
 ev.preventDefault();buttons[next].focus();activate(next)});
 activate(start);return activate;
}
for(const [name,a,b] of [["前送",5.9,8.65],["离开托架",8.10,9.72],["自转",8.24,13.215],["抬升",9.43,12.79],["片名展开",11.41,14.61],["金环合位",12.51,13.55],["字标收起",16.51,17.96]]){
 const row=make("div","timing"),track=make("i"),bar=make("b");
 bar.style.left=a/18.65*100+"%";bar.style.width=(b-a)/18.65*100+"%";track.append(bar);
 row.append(make("span","",name),track,make("small","",a.toFixed(2)+"–"+b.toFixed(2)+" s"));$("opening").append(row)
}
const scale=x=>(x*1000/page.frames).toFixed(2);
function drawScore(){
 const {acts,drums=[],punch=[],lead=[]}=page;
 const paths=(d,c,w)=>'<path fill="none" stroke="'+c+'" stroke-width="'+w+'" d="'+d+'"/>';
 const grid=acts.map((a,i)=>'<rect x="'+scale(a.f)+'" width="'+scale(a.to-a.f)+'" height="160" fill="'+(i%2===0?'#090f19':'#182130')+'"/>').join("");
 const drumPath=drums.map(d=>"M"+scale(d[0])+" 67v-"+(d[1]*50+2).toFixed(1)).join("");
 const strikePath=punch.map(d=>"M"+scale(d[0])+" 103v-"+(Math.max(.1,d[1])*30+2).toFixed(1)).join("");
 const melody=lead.map(d=>"M"+scale(d[0])+" "+(152-(d[1]-64)*1.2).toFixed(2)+"h"+scale(Math.max(7,d[2]))).join("");
 const blocks=page.counts?page.counts.map((row,index)=>{
 const max=Math.max(...row,1),base=[66,105,152][index],color=["#68c7d1","#ecbe79","#d0b8f5"][index];
 return paths(row.map((v,i)=>"M"+scale(Math.min(page.frames-12,240*i+120))+" "+base+"v-"+(v/max*(index===0?57:33)).toFixed(2)).join(""),color,15)
}).join(""):"";
 $("rhythm").innerHTML='<svg viewBox="0 0 1000 160" preserveAspectRatio="none" role="img" aria-label="鼓点、回弹和旋律三行时间轴">'+grid+blocks+'<rect id="portion" y="0" height="160" fill="#e9bd7e" fill-opacity=".13" stroke="#e9bd7e"/>'+paths(drumPath,"#68c7d1",1.25)+paths(strikePath,"#ecbe79",1.7)+paths(melody,"#d0b8f5",2.8)+'</svg>';
}
drawScore();
const chooseAct=setupTabs("acts",page.acts,(a,j)=>{
 const mark=$("portion");mark.setAttribute("x",scale(a.f));mark.setAttribute("width",scale(a.to-a.f));
 $("sentence").replaceChildren(make("div","stamp",minsec(a.f)+"　—　"+minsec(a.to)+"　·　"+num(a.to-a.f)+" 帧"),make("p","",a.line));
 let f=page.cuts.filter(c=>c.f>=a.f&&c.f<a.to);const hits=page.punch?page.punch.filter(k=>k[0]>=a.f&&k[0]<a.to).length:a.hits;
 $("shotLabel").textContent="展开本章的 "+f.length+" 段分镜与时码　·　"+hits+" 次回弹";
 $("shots").replaceChildren(...f.map(x=>{let row=make("div");row.append(make("span","stamp",String(x.i).padStart(3,"0")+"　"+minsec(x.f)),make("span","",x.line));return row}))
},3);
$("rhythm").addEventListener("click",e=>{
 const b=$("rhythm").getBoundingClientRect(),f=Math.max(0,Math.min(page.frames-1,Math.floor(page.frames*(e.clientX-b.left)/b.width)));
 chooseAct(page.acts.findIndex(a=>f>=a.f&&f<a.to));
});
function showPart(x){
 $("slider").value=x;$("split").style.setProperty("--x",x+"%");
 $("split").querySelector(".left").hidden=x<14;$("split").querySelector(".right").hidden=x>86;
 document.querySelectorAll("[data-at]").forEach(el=>el.setAttribute("aria-pressed",Number(el.dataset.at)===Number(x)?"true":"false"));
}
$("slider").addEventListener("input",e=>showPart(Number(e.target.value)));
document.querySelectorAll("[data-at]").forEach(el=>el.addEventListener("click",()=>showPart(Number(el.dataset.at))));
setupTabs("noteList",page.lab,(a,j)=>{
 $("pitch").textContent=(a.pitch?a.pitch+"　":"")+a.target;$("pitchStamp").textContent=minsec(a.f)+" 起音　·　第 "+num(a.f+4)+" 帧取样";
 $("npx").textContent="青色部分共 "+num(a.px)+" 个变化像素，占这张小图的 "+(100*a.px/512/288).toFixed(2)+"%。";
 $("noteDetail").textContent=a.line;
 for(let key of ["played","muted","delta"])$(key).src=a[key];showPart(45);
},1);
setupTabs("maskList",page.masks,(a,j)=>{
 for(let key of ["prev","mix","next"])$(key).src=a[key];
 $("transition").textContent=minsec(a.f)+"　"+a.line
},1);
for (const [k,v] of page.groups){
 const n=make("div","family",k);n.append(make("span","",num(v)+" 件"));$("families").append(n)
}
const waterRange=$("waterRange");
function waterAt(i){
 i=Math.max(0,Math.min(page.water.length-1,i));const w=page.water[i];
 $("waterStill").src=w.src;$("waterTime").textContent=minsec(w.f);
 $("waterLabel").textContent=w.line;$("waterBack").disabled=i===0;
 $("waterNext").disabled=i===page.water.length-1;
 waterRange.value=String(i);
 waterRange.setAttribute("aria-valuetext",minsec(w.f)+"　"+w.line)
}
$("waterBack").onclick=()=>waterAt(Number(waterRange.value)-1);
$("waterNext").onclick=()=>waterAt(Number(waterRange.value)+1);
waterRange.oninput=()=>waterAt(Number(waterRange.value));
waterAt(3);



// 仅在访客主动打开时加载原发布者的完整播放器，不读取或代理媒体。
(() => {
 const host = document.getElementById("songPanel"), toggle = document.getElementById("toggleSong"),
       box = document.getElementById("songWindow"), title = document.getElementById("songButton");
 if (location.protocol !== "https:" && location.hostname !== "localhost" && location.hostname !== "127.0.0.1") return;
 const closedTitle = title.textContent;
 host.hidden = false;
 toggle.addEventListener("click", () => {
   const open = toggle.getAttribute("aria-expanded") !== "true";
   toggle.setAttribute("aria-expanded", String(open));
   title.textContent = open ? "收起 B 站播放器" : closedTitle;
   toggle.firstElementChild.textContent = open ? "×" : "▷";
   box.hidden = !open;
   box.replaceChildren();
   if (!open) return;
   const player = document.createElement("iframe");
   player.title = "B 站官方原曲 · polysha & daph — Microcosmic Evolution";
   player.referrerPolicy = "strict-origin-when-cross-origin";
   player.allow = "encrypted-media; picture-in-picture; fullscreen";
   player.allowFullscreen = true;
   player.src = "https://player.bilibili.com/player.html?bvid=BV17NCozEEMp&p=1&autoplay=0&danmaku=0&poster=1";
   const tip = document.createElement("p");
   tip.className = "songHint";
   tip.textContent = "如果播放器无法加载，可用上方的 B 站或 YouTube 链接收听。";
   box.append(player, tip);
 });
})();

// 终渲日志中相邻两个进度点相差 60 帧。首帧及末段不完整的一秒不画进曲线。
(() => {
 const samples = JSON.parse(document.getElementById('timeSamples').textContent);
 const slider = document.getElementById('costPick');
 const plot = slider.closest('.costPlot');
 const jumpers = document.querySelectorAll('#stats [data-pick]');
 const formatFrame = n => n.toLocaleString('en-US');
 const minute = v => Math.floor(v / 60) + ':' + String(v % 60).padStart(2,'0');
 const chapter = f => page.acts.find(a => a.f <= f && f < a.to).title;
 function showSec(n) {
   n = Math.min(samples.length - 1, Math.max(0, Math.round(n)));
   const from = n*60 + 1, end = (n+1)*60;
   const label = [...new Set([chapter(from),chapter(end)])].join(' → ');
   const span = minute(n) + ' – ' + minute(n + 1);
   const number = samples[n].toFixed(2);
   slider.value = n;
   slider.setAttribute('aria-valuetext', span + '，' + label + '，耗时 ' + number + ' 秒');
   document.getElementById('costStamp').textContent = span;
   document.getElementById('costValue').textContent = number;
   document.getElementById('costFrames').textContent = '帧号 ' + formatFrame(from) + '–' + formatFrame(end);
   document.getElementById('costAct').textContent = label;
   plot.style.setProperty('--at', (100*n/(samples.length-1)) + '%');
   plot.style.setProperty('--y', (100 - samples[n]*100/70) + '%');
   jumpers.forEach(b => b.setAttribute('aria-pressed', String(Number(b.dataset.pick) === n)));
 }
 slider.addEventListener('input', () => showSec(Number(slider.value)));
 jumpers.forEach(b => b.addEventListener('click', () => showSec(Number(b.dataset.pick))));
 showSec(Number(slider.value));
 const toggle = document.querySelectorAll('#stats [data-scale]');
 const graph = document.getElementById('stages');
 function displayAmounts(mode) {
   const rows = Array.from(graph.children);
   const peak = Math.max(...rows.map(row => Number(row.dataset[mode])));
   graph.classList.toggle('inclusive',mode === 'gross');
   toggle.forEach(b => b.setAttribute('aria-pressed',String(mode === b.dataset.scale)));
   rows.forEach(row => {
     const value = Number(row.dataset[mode]);
     row.querySelector('i').style.width = (value * 100 / peak) + '%';
     row.querySelector('b').textContent = formatFrame(value);
   });
   document.getElementById('stageCaption').textContent = (mode === 'net' ? '各段取未缓存输入加输出。' : '各段取全部输入加输出，缓存只计一次。') + '条长按本口径用量最多的阶段计算。';
 }
 toggle.forEach(b => b.addEventListener('click',() => displayAmounts(b.dataset.scale)));
 displayAmounts('net');
 function markScrollable() {
  document.querySelectorAll('#stats .byNumber').forEach(box=>{
    box.classList.toggle('overflowTable', box.scrollWidth > box.clientWidth + 1);
  });
 }
 document.querySelectorAll('#stats details').forEach(el=>el.addEventListener('toggle',markScrollable));
 window.addEventListener('resize',markScrollable);
 markScrollable();
})();
