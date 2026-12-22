#pragma once
#include <Arduino.h>
const char PAGE[] PROGMEM = R"HTML(<!doctype html><html><head><meta charset=utf-8>
<meta name=viewport content="width=device-width,initial-scale=1"><title>Weather station</title><style>
body{font-family:sans-serif;margin:0 auto;max-width:720px;padding:20px;background:#eef3f7;color:#12303f}
#g{display:grid;grid-template-columns:repeat(auto-fit,minmax(150px,1fr));gap:12px}
#g div{background:#fff;border-radius:10px;padding:14px}b{display:block;font-size:26px}
svg{width:100%;background:#fff;border-radius:10px;margin-top:14px}</style></head><body>
<h2>Weather station</h2><div id=g></div><h3>Temperature, last 24 h</h3>
<svg viewBox="0 0 600 180"><polyline id=l fill=none stroke=#d1495b stroke-width=3 /><text id=hi x=6 y=16 /><text id=lo x=6 y=174 /></svg>
<script>const F=[['temperature','Temperature','°C'],['humidity','Humidity','%'],['dew_point','Dew point','°C'],
['pressure','Pressure','hPa'],['light','Light','%'],['rain','Rain',''],['outlook','Outlook','']];
async function tick(){try{const d=await(await fetch('/data.json')).json();
g.innerHTML=F.map(([k,n,u])=>`<div>${n}<b>${d[k]===null?'sensor?':d[k]} ${u}</b></div>`).join('');
const h=(await(await fetch('/history.json')).json()).filter(v=>v!==null);if(h.length>1){const a=Math.min(...h),b=Math.max(...h);
l.setAttribute('points',h.map((v,i)=>[i*600/(h.length-1),160-(v-a)/(b-a||1)*135].join()).join(' '));
hi.textContent=b+' °C';lo.textContent=a+' °C'}}catch(e){}}tick();setInterval(tick,5000)</script></body></html>)HTML";
