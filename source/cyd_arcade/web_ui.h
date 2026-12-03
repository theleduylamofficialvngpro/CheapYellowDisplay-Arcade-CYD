#pragma once
const char INDEX_HTML[] PROGMEM = R"HTML(<!doctype html>
<html lang="en"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover,user-scalable=no">
<meta name="theme-color" content="#07050d"><title>CYD Arcade</title>
<style>
:root{--ac:#8a2be2;--bg:#07050d;--card:#100c1b;--line:#241a3a;--tx:#efeaff;--dim:#8c84a8;--ok:#34e068;--r:20px}
*{box-sizing:border-box;-webkit-tap-highlight-color:transparent}
html{color-scheme:dark}
body{margin:0;min-height:100vh;color:var(--tx);font:15px/1.45 ui-sans-serif,system-ui,-apple-system,"Segoe UI",Roboto,sans-serif;
background:radial-gradient(900px 500px at 15% -10%,color-mix(in srgb,var(--ac) 26%,transparent),transparent),radial-gradient(700px 500px at 100% 0,color-mix(in srgb,var(--ac) 12%,transparent),transparent),var(--bg);
-webkit-user-select:none;user-select:none;touch-action:manipulation}
header{display:flex;align-items:center;gap:14px;padding:16px 20px;max-width:1180px;margin:auto}
.logo{width:40px;height:40px;border-radius:12px;background:linear-gradient(135deg,var(--ac),color-mix(in srgb,var(--ac) 50%,#000));display:grid;place-items:center;box-shadow:0 0 28px color-mix(in srgb,var(--ac) 55%,transparent)}
.logo svg{width:24px;fill:#fff}
h1{margin:0;font:800 19px ui-monospace,Menlo,Consolas,monospace;letter-spacing:.2em}
h1 small{display:block;font:500 10px ui-monospace,monospace;color:var(--dim);letter-spacing:.22em;margin-top:2px}
.chips{margin-left:auto;display:flex;gap:8px;flex-wrap:wrap;justify-content:flex-end}
.chip{border:1px solid var(--line);background:#0d0916cc;border-radius:99px;padding:5px 12px;font:12px ui-monospace,Menlo,monospace;color:var(--dim);backdrop-filter:blur(8px)}
.chip b{color:var(--tx);font-weight:600}
.dot{display:inline-block;width:8px;height:8px;border-radius:50%;background:#e04050;margin-right:7px;vertical-align:0}.dot.on{background:var(--ok);box-shadow:0 0 10px var(--ok)}
main{max-width:1180px;margin:auto;padding:4px 20px 48px;display:grid;grid-template-columns:minmax(0,1.55fr) minmax(320px,1fr);gap:20px;align-items:start}
@media(max-width:900px){main{grid-template-columns:1fr;padding:4px 14px 40px}header{padding:12px 14px}.chips .hide{display:none}}
.card{background:linear-gradient(180deg,#151026e6,var(--card));border:1px solid var(--line);border-radius:var(--r);padding:16px;box-shadow:0 20px 50px -30px #000}
.cap{display:flex;justify-content:space-between;align-items:center;margin:0 0 12px;font:600 11px ui-monospace,Menlo,monospace;letter-spacing:.22em;color:var(--dim);text-transform:uppercase}
.board{position:relative;background:linear-gradient(160deg,#1b1330,#0b0814);border:1px solid #31235a;border-radius:22px;padding:16px;box-shadow:0 0 0 1px #000,0 0 60px color-mix(in srgb,var(--ac) 20%,transparent)}
.board:before,.board:after{content:"";position:absolute;width:8px;height:8px;border-radius:50%;background:#0a0713;border:1px solid #3b2a6a;top:6px;left:6px}.board:after{left:auto;right:6px}
.screen{background:#000;border-radius:8px;padding:0;overflow:hidden;box-shadow:inset 0 0 0 2px #000,0 0 0 2px #2a1f48}
canvas{display:block;width:100%;aspect-ratio:4/3;image-rendering:pixelated;touch-action:none;cursor:crosshair}
.apps{display:flex;gap:8px;margin-top:14px;flex-wrap:wrap}
.app{flex:1 1 auto;min-width:92px;text-align:center;padding:9px 10px;border-radius:12px;border:1px solid var(--line);background:#150f26;font:600 12px ui-monospace,Menlo,monospace;cursor:pointer;transition:.15s;color:var(--dim)}
.app:hover{border-color:var(--ac);color:var(--tx)}.app.cur{background:var(--ac);border-color:var(--ac);color:#fff;box-shadow:0 0 18px color-mix(in srgb,var(--ac) 50%,transparent)}
.tools{display:flex;gap:8px;margin-top:10px;flex-wrap:wrap}
button{font:600 13px inherit;font-family:inherit;color:var(--tx);background:#1a1330;border:1px solid var(--line);border-radius:12px;padding:9px 14px;cursor:pointer;transition:.12s}
button:hover{border-color:var(--ac)}button:active{transform:scale(.97)}button.p{background:var(--ac);border-color:var(--ac);color:#fff}
.hint{color:var(--dim);font-size:12px;margin-top:12px;line-height:1.6}kbd{background:#1a1330;border:1px solid var(--line);border-radius:6px;padding:1px 6px;font:11px ui-monospace,monospace;color:var(--tx)}
.tabs{display:flex;gap:6px;background:#0b0814;border:1px solid var(--line);border-radius:14px;padding:4px;margin-bottom:14px}
.tab{flex:1;text-align:center;padding:8px;border-radius:10px;cursor:pointer;font:600 12px ui-monospace,monospace;letter-spacing:.1em;color:var(--dim)}.tab.on{background:var(--ac);color:#fff}
.pane{display:none}.pane.on{display:block}
.pad{display:flex;flex-direction:column;align-items:center;gap:22px;padding:6px 0 4px}
.dpad{position:relative;width:196px;height:196px}
.dpad .k{position:absolute;width:66px;height:66px;display:grid;place-items:center;background:linear-gradient(180deg,#261b4a,#170f2e);border:1px solid #382866;color:#d6ccf5;touch-action:none;box-shadow:0 5px 0 #08050f}
.dpad .u{left:65px;top:0;border-radius:16px 16px 4px 4px}.dpad .d{left:65px;bottom:0;border-radius:4px 4px 16px 16px}.dpad .l{left:0;top:65px;border-radius:16px 4px 4px 16px}.dpad .r{right:0;top:65px;border-radius:4px 16px 16px 4px}
.dpad .c{position:absolute;left:65px;top:65px;width:66px;height:66px;background:#170f2e;border:1px solid #382866;border-radius:4px;display:grid;place-items:center}.dpad .c i{width:26px;height:26px;border-radius:50%;background:#0e0920;border:1px solid #382866}
.k svg{width:26px;fill:currentColor;pointer-events:none}
.k.on{transform:translateY(4px);box-shadow:0 1px 0 #08050f;background:var(--ac);border-color:var(--ac);color:#fff}
.ab{display:flex;gap:18px;align-items:flex-end}
.ab .k{width:74px;height:74px;border-radius:50%;font:800 22px ui-monospace,monospace;display:grid;place-items:center;background:linear-gradient(180deg,#261b4a,#170f2e);border:1px solid #382866;color:#d6ccf5;box-shadow:0 5px 0 #08050f;touch-action:none}
.ab .k:first-child{margin-bottom:-26px}.ab small{display:block;font:500 9px ui-monospace,monospace;letter-spacing:.14em;opacity:.7;margin-top:-2px}
.ab .k div{text-align:center;line-height:1.1;pointer-events:none}
.typebox{display:none;margin-top:6px}.typebox.on{display:block}
input[type=text],input[type=password],input[type=number]{width:100%;background:#0c0816;border:1px solid var(--line);color:var(--tx);border-radius:12px;padding:11px 13px;font:15px inherit;margin-bottom:8px;-webkit-user-select:text;user-select:text}
input:focus{outline:none;border-color:var(--ac)}
.grp{margin:2px 0 14px}.grp h3{margin:0 0 6px;font:700 11px ui-monospace,monospace;letter-spacing:.2em;color:var(--ac);text-transform:uppercase}
.row{display:flex;align-items:center;justify-content:space-between;gap:10px;padding:8px 2px;border-bottom:1px solid #1b1430}.row:last-child{border:0}
.row label{color:#d9d2ef;font-size:14px}
.tog{width:46px;height:26px;border-radius:13px;background:#241a3a;position:relative;cursor:pointer;transition:.2s;flex:none}.tog:after{content:"";position:absolute;left:3px;top:3px;width:20px;height:20px;border-radius:50%;background:#fff;transition:.2s}.tog.on{background:var(--ac)}.tog.on:after{left:23px}
select{background:#0c0816;border:1px solid var(--line);color:var(--tx);border-radius:10px;padding:7px 10px;font:inherit}
input[type=range]{accent-color:var(--ac);width:150px}
.sw{display:flex;gap:7px}.sw i{width:22px;height:22px;border-radius:50%;cursor:pointer;border:2px solid transparent;transition:.15s}.sw i.on{border-color:#fff;transform:scale(1.15)}
.nets{max-height:170px;overflow:auto;margin-bottom:10px}.net{display:flex;justify-content:space-between;padding:9px 10px;border-radius:10px;cursor:pointer;font-size:14px}.net:hover{background:#1a1330}.net span{color:var(--dim);font:12px ui-monospace,monospace}
.two{display:flex;gap:8px}.two>*{flex:1}.msg{font-size:12px;color:var(--dim);margin-top:8px;min-height:16px}
</style></head><body>
<header><div class="logo"><svg viewBox="0 0 24 24"><path d="M7 6h10a5 5 0 0 1 4.8 6.4l-1 3.6A3 3 0 0 1 15.9 17l-1-1.5h-5.8L8.1 17a3 3 0 0 1-4.9-1.1l-1-3.5A5 5 0 0 1 7 6Zm.5 3v1.5H6V12h1.5v1.5H9V12h1.5v-1.5H9V9H7.5Zm9 .5a1 1 0 1 0 0 2 1 1 0 0 0 0-2Zm2 2a1 1 0 1 0 0 2 1 1 0 0 0 0-2Z"/></svg></div>
<h1>CYD ARCADE<small>REMOTE · D-PAD · SETTINGS</small></h1>
<div class="chips"><span class="chip"><i class="dot" id="dot"></i><b id="app">–</b></span><span class="chip"><b id="fps">0</b> fps</span><span class="chip hide" id="ip">–</span><span class="chip hide"><b id="rssi">–</b> dBm</span></div></header>
<main>
<section class="card"><div class="cap"><span>Screen</span><span id="clock"></span></div>
<div class="board"><div class="screen"><canvas id="scr" width="320" height="240"></canvas></div></div>
<div class="apps" id="apps"></div>
<div class="tools"><button id="shot">Screenshot</button><button id="fs">Fullscreen</button><button id="pause">Pause</button></div>
<div class="hint">Click / drag / swipe on the screen = touch &nbsp;·&nbsp; <kbd>←↑↓→</kbd> <kbd>WASD</kbd> move &nbsp;·&nbsp; <kbd>Enter</kbd>/<kbd>Space</kbd> OK &nbsp;·&nbsp; <kbd>Esc</kbd> back &nbsp;·&nbsp; gamepads work too</div></section>
<section class="card"><div class="tabs"><div class="tab on" data-t="c">CONTROL</div><div class="tab" data-t="s">SETTINGS</div><div class="tab" data-t="w">WI-FI</div></div>
<div class="pane on" id="p-c"><div class="pad">
<div class="dpad"><div class="k u" data-k="up"><svg viewBox="0 0 24 24"><path d="M12 6l8 10H4z"/></svg></div><div class="k l" data-k="left"><svg viewBox="0 0 24 24"><path d="M6 12l10-8v16z"/></svg></div><div class="c"><i></i></div><div class="k r" data-k="right"><svg viewBox="0 0 24 24"><path d="M18 12L8 4v16z"/></svg></div><div class="k d" data-k="down"><svg viewBox="0 0 24 24"><path d="M12 18L4 8h16z"/></svg></div></div>
<div class="ab"><div class="k" data-k="back"><div>B<small>BACK</small></div></div><div class="k" data-k="ok"><div>A<small>OK</small></div></div></div></div>
<div class="typebox" id="typebox"><div class="cap" style="margin-top:14px"><span>Keyboard input</span></div><input id="typein" type="text" placeholder="Type here – goes to the CYD keyboard" autocomplete="off" autocapitalize="off"></div></div>
<div class="pane" id="p-s"></div>
<div class="pane" id="p-w"><div class="grp"><h3>Connect</h3><div class="nets" id="nets"></div><input id="ssid" type="text" placeholder="Network name" autocomplete="off"><input id="pass" type="password" placeholder="Password">
<div class="two"><button id="scan">Scan</button><button class="p" id="save">Save &amp; reboot</button></div><div class="msg" id="msg"></div></div>
<div class="hint">Tip: on the CYD itself open <b>Settings → Wi-Fi → Scan &amp; connect</b> – it has a full on-screen keyboard.</div></div></section>
</main>
<script>
const $=s=>document.querySelector(s),$$=s=>[...document.querySelectorAll(s)];
const cv=$('#scr'),ctx=cv.getContext('2d');ctx.imageSmoothingEnabled=false;
const off=document.createElement('canvas'),octx=off.getContext('2d');let img=null,paused=false,frames=0,S={};
const sleep=ms=>new Promise(r=>setTimeout(r,ms));
function decode(b){const sc=b[0]||1,w=320/sc,h=240/sc;if(off.width!==w){off.width=w;off.height=h;img=null}if(!img)img=octx.createImageData(w,h);
const d=img.data,tot=w*h;let p=0,o=0;for(let i=1;i+2<b.length&&p<tot;i+=3){const n=b[i],c=b[i+1]|(b[i+2]<<8);
const r=((c>>11)&31)*255/31|0,g=((c>>5)&63)*255/63|0,bl=(c&31)*255/31|0;for(let k=0;k<n&&p<tot;k++){d[o++]=r;d[o++]=g;d[o++]=bl;d[o++]=255;p++}}
octx.putImageData(img,0,0);ctx.drawImage(off,0,0,320,240)}
async function loop(){for(;;){if(paused||document.hidden){await sleep(200);continue}
try{const r=await fetch('/frame',{cache:'no-store'});decode(new Uint8Array(await r.arrayBuffer()));frames++;$('#dot').classList.add('on')}catch(e){$('#dot').classList.remove('on');await sleep(800)}}}
setInterval(()=>{$('#fps').textContent=frames;frames=0},1000);
// ---- state / settings UI
const COL=['#8a2be2','#00c8ff','#28dc5a','#ff8c00','#ff3ca0','#f03232','#3c78ff','#fad200'];
const DEF=[['Display',[['acc','Accent','sw'],['lt','Light theme','tog'],['br','Brightness','rng',1,10],['inv','Invert colors','tog'],['sto','Screen timeout','sel',['Off','30 s','1 min','5 min']]]],
['Sound',[['snd','Sound','tog'],['vol','Volume','rng',1,10],['clk','Menu clicks','tog']]],
['Games',[['gq','Video quality','sel',['Low','Medium','High']],['sq','Stream quality','sel',['Full','Half (faster)']],['fps','FPS cap','sel',['30','60','Max']],['df','Difficulty','sel',['Easy','Normal','Hard']],['sfps','Show FPS','tog']]],
['Time',[['h24','24-hour clock','tog'],['ssec','Show seconds','tog'],['tz','UTC offset','rng',-12,14]]]];
const cfg=(k,v)=>{fetch('/cfg?k='+k+'&v='+v).catch(()=>{});S.set[k]=+v;paint()};
function build(){const p=$('#p-s');p.innerHTML='';DEF.forEach(([t,rows])=>{const g=document.createElement('div');g.className='grp';g.innerHTML='<h3>'+t+'</h3>';
rows.forEach(([k,l,ty,a,b])=>{const r=document.createElement('div');r.className='row';r.innerHTML='<label>'+l+'</label>';let c;
if(ty==='tog'){c=document.createElement('div');c.className='tog';c.dataset.k=k;c.onclick=()=>cfg(k,S.set[k]?0:1)}
else if(ty==='sw'){c=document.createElement('div');c.className='sw';COL.forEach((h,i)=>{const s=document.createElement('i');s.style.background=h;s.dataset.i=i;s.onclick=()=>cfg(k,i);c.appendChild(s)});c.dataset.k=k}
else if(ty==='rng'){c=document.createElement('input');c.type='range';c.min=a;c.max=b;c.dataset.k=k;c.onchange=()=>cfg(k,c.value);c.oninput=()=>{c.title=c.value}}
else{c=document.createElement('select');a.forEach((n,i)=>c.add(new Option(n,i)));c.dataset.k=k;c.onchange=()=>cfg(k,c.value)}
r.appendChild(c);g.appendChild(r)});p.appendChild(g)})}
function paint(){$$('#p-s [data-k]').forEach(e=>{const v=S.set[e.dataset.k];if(e.classList.contains('tog'))e.classList.toggle('on',!!v);else if(e.classList.contains('sw'))[...e.children].forEach(s=>s.classList.toggle('on',+s.dataset.i===v));
else if(document.activeElement!==e)e.value=v})}
async function state(){try{const s=await(await fetch('/state')).json();S=s;document.documentElement.style.setProperty('--ac',s.accent);
$('#app').textContent=s.app;$('#ip').textContent=s.ip;$('#rssi').textContent=s.ap?'AP':s.rssi;$('#clock').textContent=s.time;
$('#typebox').classList.toggle('on',s.kb);
const a=$('#apps');if(a.children.length!==s.apps.length){a.innerHTML='';s.apps.forEach((n,i)=>{const d=document.createElement('div');d.className='app';d.textContent=n;d.onclick=()=>fetch('/launch?i='+i);a.appendChild(d)})}
[...a.children].forEach((d,i)=>d.classList.toggle('cur',d.textContent===s.app));
if(!$('#p-s').children.length)build();paint();if(!$('#ssid').value&&!s.ap)$('#ssid').placeholder=s.ssid}catch(e){}}
setInterval(state,1500);state();
// ---- keys (pointer, keyboard, gamepad)
const held=new Set();const send=(k,d)=>fetch('/key?k='+k+'&d='+d).catch(()=>{});
function key(k,d){if(d){if(held.has(k))return;held.add(k)}else{if(!held.has(k))return;held.delete(k)}send(k,d?1:0);
$$('.k[data-k="'+k+'"]').forEach(e=>e.classList.toggle('on',d))}
$$('.k').forEach(el=>{const k=el.dataset.k;el.addEventListener('pointerdown',e=>{e.preventDefault();el.setPointerCapture(e.pointerId);key(k,1);navigator.vibrate&&navigator.vibrate(8)});
['pointerup','pointercancel','lostpointercapture'].forEach(t=>el.addEventListener(t,()=>key(k,0)))});
const KM={ArrowUp:'up',w:'up',ArrowDown:'down',s:'down',ArrowLeft:'left',a:'left',ArrowRight:'right',d:'right',Enter:'ok',' ':'ok',Escape:'back',Backspace:'back'};
addEventListener('keydown',e=>{if(e.target.tagName==='INPUT'||e.target.tagName==='SELECT'||e.ctrlKey||e.metaKey)return;
if(S.kb){const t=e.key==='Backspace'?'\b':e.key==='Enter'?'\n':e.key.length===1?e.key:'';if(t){e.preventDefault();fetch('/type?s='+encodeURIComponent(t));return}}
const k=KM[e.key.length>1?e.key:e.key.toLowerCase()];if(k){e.preventDefault();key(k,1)}});
addEventListener('keyup',e=>{const k=KM[e.key.length>1?e.key:e.key.toLowerCase()];if(k)key(k,0)});
addEventListener('blur',()=>[...held].forEach(k=>key(k,0)));
const ti=$('#typein');let prev='';ti.addEventListener('input',()=>{const v=ti.value;let t='';if(v.length>prev.length&&v.startsWith(prev))t=v.slice(prev.length);else if(v.length<prev.length)t='\b'.repeat(prev.length-v.length);prev=v;if(t)fetch('/type?s='+encodeURIComponent(t))});
ti.addEventListener('keydown',e=>{if(e.key==='Enter'){fetch('/type?s=%0A');ti.value='';prev=''}});
setInterval(()=>{const g=(navigator.getGamepads?navigator.getGamepads():[])[0];if(!g)return;const b=i=>g.buttons[i]&&g.buttons[i].pressed;
key('up',b(12)||g.axes[1]<-.5);key('down',b(13)||g.axes[1]>.5);key('left',b(14)||g.axes[0]<-.5);key('right',b(15)||g.axes[0]>.5);key('ok',b(0));key('back',b(1))},30);
// ---- touch on screen (click / drag / swipe)
let td=false,lt=0;const pos=e=>{const r=cv.getBoundingClientRect();return[Math.max(0,Math.min(319,(e.clientX-r.left)/r.width*320|0)),Math.max(0,Math.min(239,(e.clientY-r.top)/r.height*240|0))]};
const ts=(e,d)=>{const[x,y]=pos(e);fetch('/touch?x='+x+'&y='+y+'&d='+d).catch(()=>{})};
cv.addEventListener('pointerdown',e=>{e.preventDefault();td=true;cv.setPointerCapture(e.pointerId);ts(e,1)});
cv.addEventListener('pointermove',e=>{if(td&&performance.now()-lt>35){lt=performance.now();ts(e,1)}});
['pointerup','pointercancel'].forEach(t=>cv.addEventListener(t,e=>{if(td){td=false;ts(e,0)}}));
// ---- tools & tabs
$$('.tab').forEach(t=>t.onclick=()=>{$$('.tab').forEach(x=>x.classList.toggle('on',x===t));$$('.pane').forEach(p=>p.classList.toggle('on',p.id==='p-'+t.dataset.t))});
$('#pause').onclick=e=>{paused=!paused;e.target.textContent=paused?'Resume':'Pause'};
$('#shot').onclick=()=>{const a=document.createElement('a');a.href=cv.toDataURL('image/png');a.download='cyd-arcade.png';a.click()};
$('#fs').onclick=()=>cv.requestFullscreen&&cv.requestFullscreen();
$('#scan').onclick=async()=>{$('#msg').textContent='Scanning…';try{const l=await(await fetch('/wifi/scan')).json();
$('#nets').innerHTML=l.map(n=>'<div class="net" data-s="'+n.s.replace(/"/g,'&quot;')+'">'+n.s.replace(/</g,'&lt;')+'<span>'+n.r+' dBm'+(n.e?' · secured':'')+'</span></div>').join('')||'<div class="msg">No networks</div>';
$$('.net').forEach(x=>x.onclick=()=>{$('#ssid').value=x.dataset.s;$('#pass').focus()});$('#msg').textContent=l.length+' networks'}catch(e){$('#msg').textContent='Scan failed'}};
$('#save').onclick=async()=>{const s=$('#ssid').value;if(!s)return;$('#msg').textContent='Saved. Rebooting – reconnect to the new network…';
await fetch('/wifi/save',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:'ssid='+encodeURIComponent(s)+'&pass='+encodeURIComponent($('#pass').value)}).catch(()=>{})};
loop();
</script></body></html>)HTML";
