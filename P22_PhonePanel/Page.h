#pragma once

static const char PAGE[] PROGMEM = R"PAGE(<!doctype html>
<html lang="zh-CN"><head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover">
<title>桌面站 · 旧手机控制台</title>
<style>
*{box-sizing:border-box}
body{margin:0;color:#ecf3f3;background:#0f171d;font:16px/1.5 -apple-system,BlinkMacSystemFont,"PingFang SC","Microsoft YaHei",sans-serif}
main{max-width:600px;margin:0 auto;padding:18px 14px 32px}
header,.row,.spread{display:flex;align-items:center;justify-content:space-between}
header{padding:5px 3px 15px}section{background:#19252e;border:1px solid #2d3b42;border-radius:20px;margin:0 0 13px;padding:16px}
h1,h2,p{margin:0}h1{font-size:24px;font-weight:650}h2{font-size:16px;font-weight:600}
p,small,footer,#link{font-size:14px;color:#abbdc7}p{margin-top:8px}
#link{padding:5px 10px;background:#24343d;border-radius:22px}
#link.good,.accent{color:#74dbff}#link.bad,#notice.bad{color:#ffab9b}
#notice{font-size:14px;color:#74dbff;min-height:22px;padding:0 4px 10px}
.row{margin:10px -4px 0}.row>*{flex:1;min-width:0;margin:0 4px}
button,input,select{font:inherit}button,select{background:#2a3d47;color:#f1f7f8;border:1px solid #3b505a;border-radius:13px;min-height:48px;padding:10px 8px}
button{cursor:pointer;touch-action:manipulation}button:active{transform:scale(.97)}
button.on,button.primary{color:#0d1c22;background:#74dbff;border-color:#74dbff;font-weight:bold}
button.danger{border-color:#c16458;background:#512e30;color:#ffc4b9}button:disabled{opacity:.42;cursor:default}
input[type=range]{width:100%;height:38px;margin:8px 0 0;accent-color:#74dbff;cursor:pointer}
output,.value{font-variant-numeric:tabular-nums;color:#74dbff;font-weight:600}
.big{font-size:40px;line-height:1.2;letter-spacing:-1px;font-weight:600;font-variant-numeric:tabular-nums}
footer{padding:2px 4px}div,button{-webkit-tap-highlight-color:transparent}
@media(max-width:350px){main{padding:12px 8px}section{padding:12px}button{font-size:14px}h1{font-size:22px}.big{font-size:32px}}
body{background:#0a131e}
main{max-width:920px}header small{letter-spacing:1px;color:#90aabb}
section{background:#122133;border-color:#23384c}
#tempBox{background:#142a3e;background:linear-gradient(150deg,#18394d,#102234);padding-bottom:13px}
#clock{font-size:28px;font-weight:600;font-variant-numeric:tabular-nums;letter-spacing:1px}
#degree{font-size:58px;margin:6px 0;color:#d9f7ff}
#tempUnit{font-size:24px;color:#74dbff}
#trace{width:100%;height:78px;margin:8px 0;display:block}
#stale{color:#ffca91}
#stamp{font-size:13px;color:#a5c8db}
#chartTitle{padding-top:10px;border-top:1px solid #315067}
#lights button.on{background:#ffd196;border-color:#ffd196}
#keys{padding:2px 3px 14px;color:#a4c6dc;font-size:14px}
#mute{border-color:#a78769;background:#423832;color:#ffd196}
#left,#right{min-width:0}
#feedback{min-height:21px;color:#ffcf90}
@media(min-width:670px){#desk{display:flex;align-items:flex-start}#left{width:42%}#right{width:58%;padding-left:13px}#trace{height:130px}#degree{font-size:66px}}
@media(max-height:460px){main{padding-top:7px}header{padding-bottom:4px}header small{display:none}#notice{padding:0;min-height:0}section{padding:10px;margin-bottom:8px}#trace{height:56px}button{min-height:41px;padding:6px}#clock{font-size:23px}#degree{font-size:48px}}
</style></head>
<body><main>
<header><div><small>22 / 桌面站</small><h1>旧手机控制台</h1></div><span id="link">正在连接</span></header>
<div id="notice" role="status" aria-live="polite"></div>
<div id="desk">
  <div id="left">
    <section id="tempBox">
      <div class="spread"><span id="clock">--:--</span><small id="date"></small></div>
      <div class="spread"><span class="big" id="degree">—</span><span id="tempUnit">°C</span></div>
      <div id="stamp">等待读取环境温度</div>
      <canvas id="trace" width="460" height="130" aria-label="最近一分钟的有效温度曲线"></canvas>
      <div id="chartTitle" class="spread"><small>近 1 分钟</small><small id="range">等待数据</small></div>
    </section>
    <div class="spread" id="keys"><span>已运行 <b id="up">—</b></span><span id="stale"></span></div>
  </div>
  <div id="right">
    <section id="lights">
      <div class="spread"><h2>阅读灯</h2><small id="lampText">—</small></div>
      <div class="row">
        <button id="l0" onclick="send('lamp=0')">关</button>
        <button id="l1" onclick="send('lamp=1')">暖光</button>
        <button id="l2" onclick="send('lamp=2')">专注</button>
        <button id="l3" onclick="send('lamp=3')">夜蓝</button>
      </div>
    </section>
    <section>
      <div class="spread"><h2>风扇输出</h2><output id="pct">—</output></div>
      <input id="speed" type="range" min="45" max="100" step="5" value="60" aria-label="风扇输出">
      <div class="row"><button id="f0" onclick="send('fan=0')">停止</button>
        <button id="f55" onclick="send('fan=55')">微风</button>
        <button id="f75" onclick="send('fan=75')">舒适</button>
        <button id="f100" onclick="send('fan=100')">强风</button>
      </div>
    </section>
    <section>
      <div class="spread"><h2>找设备</h2><small id="feedback"></small></div>
      <div class="row"><button onclick="send('beep=1')">响一声</button><button id="mute" onclick="send('off=1')">灯扇全关</button></div>
    </section>
  </div>
</div>
<footer>时间取自手机，温度来自探头。风扇百分比为 PWM 设定值。可横放手机，或从浏览器菜单添加到主屏幕。</footer>
</main>
<script>
'use strict';
var $=function(id){return document.getElementById(id)};
function txt(id,value){$(id).textContent=value}
function message(value,bad){
  txt('notice',value||'');
  $('notice').className=bad?'bad':'';
}
function request(data,done,timeout){
  var x=new XMLHttpRequest(), ended=false;
  function end(err,r){
    if(ended)return;
    ended=true;
    txt('link',err?'连接中断':'已连接');
    $('link').className=err?'bad':'good';
    if(err)message('请检查 Wi-Fi，连回 ESP32-Desk-22 后刷新。',true);
    else if(r.error)message(r.error,true);
    else message('');
    done(err||r.error,r);
  }
  x.open(data?'POST':'GET',data?'/control':'/state',true);
  x.timeout=timeout||2100;
  if(data){
    x.setRequestHeader('Content-Type','application/x-www-form-urlencoded');
    x.setRequestHeader('X-Panel','local');
  }
  x.onload=function(){
    var r;
    try{r=JSON.parse(x.responseText)}catch(e){end(true,{});return}
    end(x.status!==200&&!r.error,r);
  };
  x.onerror=x.ontimeout=x.onabort=function(){end(true,{})};
  x.send(data||null);
}
function active(id,on){$(id).className=on?'on':''}
var changeId=0,pending=0,reading=false;
function send(data){
  var n=++changeId;
  pending++;
  request(data,function(err,s){
    pending--;
    if(!err&&n===changeId)render(s);
  });
}
function refresh(){
  if(pending||reading||document.hidden)return;
  var n=changeId;
  reading=true;
  request(null,function(err,s){
    reading=false;
    if(!err&&n===changeId)render(s);
  });
}
function start(ms){
  refresh();
  setInterval(refresh,ms);
  document.addEventListener('visibilitychange',refresh);
}
var history60=[],last=0,editing=false,tones=['已关闭','暖光','专注','夜蓝'];
function pad(n){return n<10?'0'+n:''+n}
function clock(){
  var d=new Date();
  txt('clock',pad(d.getHours())+':'+pad(d.getMinutes()));
  txt('date',(d.getMonth()+1)+' 月 '+d.getDate()+' 日');
  var stale=last&&d.getTime()-last>4000;
  if(stale){
    txt('degree','—');txt('stamp','等待设备更新');txt('stale','数据已过期');
    txt('up','—');txt('pct','—');txt('lampText','—');
    [0,1,2,3].forEach(function(i){active('l'+i,false)});
    [0,55,75,100].forEach(function(v){active('f'+v,false)});
    plot(null,d.getTime());
  }
}
function plot(v,now){
  if(!history60.length||now-history60[history60.length-1].t>=800)history60.push({t:now,v:v});
  while(history60.length&&history60[0].t<now-60000)history60.shift();
  var c=$('trace'),ctx=c.getContext('2d'),w=c.width,h=c.height,lo=Infinity,hi=-Infinity;
  ctx.clearRect(0,0,w,h);
  ctx.strokeStyle='#2a4557';ctx.lineWidth=1;
  for(var row=1;row<=3;row++){ctx.beginPath();ctx.moveTo(0,row*h/4);ctx.lineTo(w,row*h/4);ctx.stroke()}
  history60.forEach(function(p){if(p.v!==null){lo=Math.min(lo,p.v);hi=Math.max(hi,p.v)}});
  if(lo===Infinity){txt('range','等待数据');return}
  txt('range',lo.toFixed(1)+' – '+hi.toFixed(1)+' °C');
  var mid=(lo+hi)/2,span=Math.max(2,hi-lo+1),prev=0;
  ctx.strokeStyle='#74dbff';ctx.lineWidth=4;ctx.lineCap='round';ctx.beginPath();
  history60.forEach(function(p){
    if(p.v===null){prev=0;return}
    var x=5+(w-10)*(1-(now-p.t)/60000),y=h/2-(p.v-mid)*h/span;
    if(!prev||p.t-prev>3000)ctx.moveTo(x-.5,y);
    ctx.lineTo(x,y);prev=p.t;
  });
  ctx.stroke();
}
function render(s){
  var now=new Date();last=now.getTime();
  txt('stale','实时');
  txt('up',Math.floor(s.up/3600)+'h '+pad(Math.floor(s.up/60)%60)+'m');
  txt('degree',s.temp===null?'—':s.temp.toFixed(1));
  txt('stamp',s.temp===null?'探头未就绪或未连接':'环境温度 · '+pad(now.getHours())+':'+pad(now.getMinutes())+':'+pad(now.getSeconds())+' 更新');
  plot(s.temp,last);
  txt('lampText',tones[s.lamp]);
  [0,1,2,3].forEach(function(i){active('l'+i,s.lamp===i)});
  [0,55,75,100].forEach(function(v){active('f'+v,s.fan===v)});
  if(!editing){
    txt('pct',s.fan?s.fan+'%':'已停止');
    if(s.fan)$('speed').value=s.fan;
  }
  txt('feedback',!s.buzzer?'蜂鸣器未就绪':s.rang?'已发送提示音':'短鸣 0.2 秒');
}
$('speed').oninput=function(){editing=true;txt('pct',this.value+'%')};
$('speed').onchange=function(){editing=false;send('fan='+this.value)};
$('speed').onblur=function(){editing=false};
clock();setInterval(clock,1000);start(1000);
</script></body></html>)PAGE";
