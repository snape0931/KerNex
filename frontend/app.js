const $ = (s, root=document) => root.querySelector(s);
const $$ = (s, root=document) => [...root.querySelectorAll(s)];

let processes=[], activity=[], cpuChart=null, chartTick=0;
const symbols=["◈","♫","⌘","◉","▣","◇","✦","◎"];

function addActivity(title,detail){
  activity.unshift({title,detail,time:new Date().toLocaleTimeString([], {hour:"2-digit",minute:"2-digit"})});
  renderActivity();
}
function toast(message){
  const el=document.createElement("div");el.className="toast";el.innerHTML=`<b>✓</b>${escapeHTML(message)}`;
  $("#toastRegion").append(el);setTimeout(()=>el.remove(),3200);
}
function statusClass(state){return `state-pill state-${state}`;}
function processIcon(pid){return symbols[pid%symbols.length];}
function processRow(p,compact=false){
  const name=`<span class="process-name-cell"><i class="process-symbol">${processIcon(p.pid)}</i>${escapeHTML(p.name)}</span>`;
  if(compact)return `<tr><td>${name}</td><td>#${p.pid}</td><td>${p.priority}</td><td>${p.burst} ms</td><td>${p.remaining} ms</td><td><span class="${statusClass(p.state)}">${p.state}</span></td></tr>`;
  return `<tr><td>${name}</td><td>#${p.pid}</td><td>${p.priority}</td><td>${p.arrival} ms</td><td>${p.burst} ms</td><td>${p.remaining} ms</td><td><span class="${statusClass(p.state)}">${p.state}</span></td><td>${p.state!=="TERMINATED"?`<button class="action-btn" data-terminate="${p.pid}">Terminate</button>`:"—"}</td></tr>`;
}
function escapeHTML(value){return String(value).replace(/[&<>"']/g,c=>({"&":"&amp;","<":"&lt;",">":"&gt;",'"':"&quot;","'":"&#39;"}[c]));}
function renderProcesses(){
  const search=($("#processSearch")?.value||"").toLowerCase();
  const filter=$("#statusFilter")?.value||"ALL";
  const filtered=processes.filter(p=>(p.name.toLowerCase().includes(search)||String(p.pid).includes(search))&&(filter==="ALL"||p.state===filter));
  $("#processTable").innerHTML=filtered.map(p=>processRow(p)).join("")||`<tr><td colspan="8">No matching processes found.</td></tr>`;
  $("#overviewTable").innerHTML=processes.slice(0,5).map(p=>processRow(p,true)).join("");
  const counts={NEW:0,READY:0,RUNNING:0,TERMINATED:0};processes.forEach(p=>counts[p.state]++);
  const total=processes.length,done=counts.TERMINATED;
  $("#metricTotal").textContent=String(total).padStart(2,"0");
  $("#metricActive").textContent=`${total-done} active`;
  $("#metricCompleted").textContent=String(done).padStart(2,"0");
  $("#procTotal").textContent=String(total).padStart(2,"0");
  $("#procActive").textContent=String(counts.READY+counts.RUNNING).padStart(2,"0");
  $("#procTerminated").textContent=String(done).padStart(2,"0");
  $("#donutTotal").textContent=String(total).padStart(2,"0");
  $("#countNew").textContent=counts.NEW;$("#countReady").textContent=counts.READY;$("#countRunning").textContent=counts.RUNNING;$("#countDone").textContent=counts.TERMINATED;
  const colors=["#8b7cff","#55a7ff","#42d6a4","#f5ad63"],values=[counts.NEW,counts.READY,counts.RUNNING,counts.TERMINATED];
  let cursor=0;const stops=values.map((v,i)=>{const start=cursor;cursor+=total?v/total*100:0;return `${colors[i]} ${start}% ${cursor}%`;});
  $("#processDonut").style.background=`conic-gradient(${stops.join(",")})`;
  $("#tableCount").textContent=`Showing ${filtered.length} of ${total} processes`;
  $("#processSearch")&&($("#processSearch").dataset.ready="1");
  updateCharts();
}
function renderActivity(){
  $("#activityList").innerHTML=activity.length?activity.map(a=>`<div class="activity-item"><span class="activity-icon">↗</span><div><strong>${escapeHTML(a.title)}</strong><p>${escapeHTML(a.detail)}</p></div><time>${a.time}</time></div>`).join(""):`<div class="empty-state"><strong>No activity yet</strong><p>Actions in this session will appear here.</p></div>`;
}
function showPage(name){
  $$(".page").forEach(p=>p.classList.remove("active"));$(`#page-${name}`)?.classList.add("active");
  $$(".nav-item").forEach(n=>n.classList.toggle("active",n.dataset.page===name));
  const label=$(`[data-page="${name}"] span:nth-child(2)`)?.textContent||"Overview";
  $("#breadcrumbTitle").textContent=label;
  $("#sidebar").classList.remove("mobile-open");$("#overlay").classList.remove("show");
}
$$(".nav-item").forEach(b=>b.addEventListener("click",()=>showPage(b.dataset.page)));
$$("[data-goto]").forEach(b=>b.addEventListener("click",()=>showPage(b.dataset.goto)));
function openModal(){$("#processModal").classList.add("show");$("#processName").focus();}
function closeModal(){$("#processModal").classList.remove("show");}
$("#newProcess").addEventListener("click",openModal);$("#newProcessTop").addEventListener("click",openModal);
$("#closeModal").addEventListener("click",closeModal);$("#cancelModal").addEventListener("click",closeModal);
$("#processModal").addEventListener("click",e=>{if(e.target.id==="processModal")closeModal();});
async function api(path,data){
  try{
    const res=await fetch(path,data?{method:"POST",body:new URLSearchParams(data)}:undefined);
    if(!res.ok)throw new Error(await res.text()||"Request failed");
    return await res.json();
  }catch(err){toast(err.message);return null;}
}
async function sync(path,data){const list=await api(path,data);if(list){processes=list;renderProcesses();}return list;}
$("#processForm").addEventListener("submit",async e=>{
  e.preventDefault();
  const name=$("#processName").value.trim();if(!name)return;
  if(!await sync("/api/processes",{name,priority:$("#processPriority").value,arrival:$("#processArrival").value,burst:$("#processBurst").value}))return;
  addActivity("Process created",`${name} was added.`);closeModal();e.target.reset();toast(`${name} created.`);
});
$("#processTable").addEventListener("click",async e=>{
  const btn=e.target.closest("[data-terminate]");if(!btn)return;
  if(await sync("/api/terminate",{pid:btn.dataset.terminate}))addActivity("Process terminated",`PID ${btn.dataset.terminate} was terminated.`);
});
$("#processSearch").addEventListener("input",renderProcesses);$("#statusFilter").addEventListener("change",renderProcesses);
$("#resetProcesses").addEventListener("click",async()=>{if(await sync("/api/reset",{}))toast("Demo processes reset.");});
function updateCharts(){
  const done=processes.filter(p=>p.state==="TERMINATED").length;
  const value=Math.min(88,Math.round(15+processes.filter(p=>p.state!=="TERMINATED").reduce((s,p)=>s+p.burst,0)*1.4));
  const mem=Math.min(92,Math.round(18+processes.filter(p=>p.state!=="TERMINATED").reduce((s,p)=>s+p.burst,0)*1.2));
  $("#metricCpu").innerHTML=`${value}<span>%</span>`;$("#metricMemory").innerHTML=`${mem}<span>%</span>`;
  $("#heroCpu").textContent=`${value}%`;$("#heroMemory").textContent=`${mem}%`;$("#chartCpuValue").textContent=`${value}%`;
  $("#cpuProgress").style.width=`${value}%`;$("#memoryProgress").style.width=`${mem}%`;
  if(cpuChart){const labels=cpuChart.data.labels;labels.push(String(++chartTick));if(labels.length>12)labels.shift();const data=cpuChart.data.datasets[0].data;data.push(value);if(data.length>12)data.shift();cpuChart.update("none");}
}
function initChart(){
  const canvas=$("#cpuChart"),ctx=canvas.getContext("2d");
  const resize=()=>{const rect=canvas.getBoundingClientRect(),dpr=window.devicePixelRatio||1;canvas.width=rect.width*dpr;canvas.height=rect.height*dpr;ctx.setTransform(dpr,0,0,dpr,0,0);draw();};
  function draw(){
    const w=canvas.clientWidth,h=canvas.clientHeight;ctx.clearRect(0,0,w,h);
    const styles=getComputedStyle(document.documentElement),grid=styles.getPropertyValue("--border").trim(),muted=styles.getPropertyValue("--muted").trim(),accent=styles.getPropertyValue("--accent").trim();
    ctx.strokeStyle=grid;ctx.lineWidth=1;ctx.fillStyle=muted;ctx.font="9px DM Sans";
    for(let i=0;i<4;i++){const y=12+i*(h-30)/3;ctx.beginPath();ctx.moveTo(27,y);ctx.lineTo(w-5,y);ctx.stroke();ctx.fillText(`${100-i*30}%`,0,y+3);}
    const vals=cpuChart?cpuChart.data.datasets[0].data:[18,22,19,31,26,39,33,28,43,36,29,24],left=30,right=8,top=12,bottom=18;
    const points=vals.map((v,i)=>({x:left+i*(w-left-right)/(vals.length-1),y:top+(100-v)/100*(h-top-bottom)}));
    const grad=ctx.createLinearGradient(0,top,0,h);grad.addColorStop(0,`rgba(${getComputedStyle(document.documentElement).getPropertyValue("--accent-rgb")},.27)`);grad.addColorStop(1,"rgba(120,120,180,0)");
    ctx.beginPath();points.forEach((p,i)=>i?ctx.lineTo(p.x,p.y):ctx.moveTo(p.x,p.y));ctx.lineTo(points.at(-1).x,h-bottom);ctx.lineTo(points[0].x,h-bottom);ctx.closePath();ctx.fillStyle=grad;ctx.fill();
    ctx.beginPath();points.forEach((p,i)=>i?ctx.lineTo(p.x,p.y):ctx.moveTo(p.x,p.y));ctx.strokeStyle=accent;ctx.lineWidth=2;ctx.stroke();
    points.forEach((p,i)=>{if(i===points.length-1){ctx.beginPath();ctx.arc(p.x,p.y,3.5,0,Math.PI*2);ctx.fillStyle=accent;ctx.fill();}});
  }
  cpuChart={data:{labels:Array.from({length:12},(_,i)=>String(i)),datasets:[{data:[18,22,19,31,26,39,33,28,43,36,29,24]}]},update:draw};window.addEventListener("resize",resize);resize();
}
async function runScheduler(){
  const algorithm=$("#algorithm").value;
  const out=await api("/api/schedule",{algorithm,quantum:$("#quantum").value||3});if(!out)return;
  const avg=k=>(out.results.reduce((s,r)=>s+r[k],0)/out.results.length).toFixed(2);
  $("#resultMetrics").innerHTML=[["Average waiting",`${avg("waiting")} ms`],["Average turnaround",`${avg("turnaround")} ms`],["Total time",`${out.total} ms`],["Segments",out.segments.length]].map(([a,b])=>`<div class="result-card"><span>${a}</span><strong>${b}</strong></div>`).join("");
  let end=0;
  const block=(name,a,b)=>`<div class="gantt-block" style="min-width:${Math.max(75,(b-a)*20)}px"><strong>${escapeHTML(name)}</strong><small>${a}–${b}</small></div>`;
  $("#gantt").innerHTML=out.segments.map(g=>{const idle=g.start>end?block("Idle",end,g.start):"";end=g.end;return idle+block(g.name,g.start,g.end);}).join("");
  $("#ganttAxis").innerHTML="";
  $("#scheduleTable").innerHTML=out.results.map(r=>`<tr><td>${escapeHTML(r.name)}</td><td>${r.start} ms</td><td>${r.completion} ms</td><td>${r.waiting} ms</td><td>${r.turnaround} ms</td></tr>`).join("");
  $("#schedulerEmpty").classList.add("hidden");$("#schedulerOutput").classList.remove("hidden");
  addActivity("Scheduler executed",`${algorithm} finished in ${out.total} ms.`);await sync("/api/processes");
}
$("#runScheduler").addEventListener("click",runScheduler);
$("#algorithm").addEventListener("change",()=>$("#quantumLabel").classList.toggle("hidden",$("#algorithm").value!=="RR"));
$("#resetScheduler").addEventListener("click",()=>{$("#schedulerOutput").classList.add("hidden");$("#schedulerEmpty").classList.remove("hidden");toast("Scheduler results cleared.");});
$("#refreshBtn").addEventListener("click",async()=>{if(await sync("/api/processes"))toast("Dashboard refreshed.");});
$("#quickTheme").addEventListener("click",()=>setTheme(document.documentElement.dataset.theme==="light"?"midnight":"light"));
function setTheme(theme){document.documentElement.dataset.theme=theme;$$("[data-theme-choice]").forEach(b=>b.classList.toggle("selected",b.dataset.themeChoice===theme));localStorage.setItem("smartos-theme",theme);if(cpuChart)cpuChart.update();}
function setAccent(accent){document.documentElement.dataset.accent=accent;$$("[data-accent-choice]").forEach(b=>b.classList.toggle("selected",b.dataset.accentChoice===accent));localStorage.setItem("smartos-accent",accent);if(cpuChart)cpuChart.update();}
$$("[data-theme-choice]").forEach(b=>b.addEventListener("click",()=>setTheme(b.dataset.themeChoice)));
$$("[data-accent-choice]").forEach(b=>b.addEventListener("click",()=>setAccent(b.dataset.accentChoice)));
$("#densitySelect").addEventListener("change",e=>{document.documentElement.dataset.density=e.target.value;localStorage.setItem("smartos-density",e.target.value);});
$("#motionToggle").addEventListener("change",e=>{document.documentElement.classList.toggle("reduce-motion",e.target.checked);localStorage.setItem("smartos-motion",e.target.checked);});
$("#sidebarToggle").addEventListener("change",e=>{const collapsed=e.target.checked;$("#sidebar").classList.toggle("collapsed",collapsed);localStorage.setItem("smartos-sidebar",collapsed);});
$("#shortcutsToggle").addEventListener("change",e=>{$$(".nav-item kbd").forEach(k=>k.style.display=e.target.checked?"":"none");localStorage.setItem("smartos-shortcuts",e.target.checked);});
$("#resetSettings").addEventListener("click",()=>{setTheme("midnight");setAccent("violet");$("#densitySelect").value="comfortable";document.documentElement.dataset.density="comfortable";$("#motionToggle").checked=false;document.documentElement.classList.remove("reduce-motion");$("#sidebarToggle").checked=false;$("#sidebar").classList.remove("collapsed");$("#shortcutsToggle").checked=true;$$(".nav-item kbd").forEach(k=>k.style.display="");["smartos-density","smartos-motion","smartos-sidebar","smartos-shortcuts"].forEach(k=>localStorage.removeItem(k));toast("Preferences restored to defaults.");});
function loadSettings(){
  const theme=localStorage.getItem("smartos-theme")||"midnight",accent=localStorage.getItem("smartos-accent")||"violet",density=localStorage.getItem("smartos-density")||"comfortable";
  setTheme(theme);setAccent(accent);document.documentElement.dataset.density=density;$("#densitySelect").value=density;
  const motion=localStorage.getItem("smartos-motion")==="true";$("#motionToggle").checked=motion;document.documentElement.classList.toggle("reduce-motion",motion);
  const collapsed=localStorage.getItem("smartos-sidebar")==="true";$("#sidebarToggle").checked=collapsed;$("#sidebar").classList.toggle("collapsed",collapsed);
  const shortcuts=localStorage.getItem("smartos-shortcuts")!=="false";$("#shortcutsToggle").checked=shortcuts;if(!shortcuts)$$(".nav-item kbd").forEach(k=>k.style.display="none");
}
$("#notificationsBtn").addEventListener("click",()=>$("#notificationPopover").classList.toggle("hidden"));
document.addEventListener("click",e=>{if(!e.target.closest("#notificationsBtn")&&!e.target.closest("#notificationPopover"))$("#notificationPopover").classList.add("hidden");});
$("#openSettings").addEventListener("click",()=>showPage("settings"));
$("#profileMenu").addEventListener("click",()=>showPage("settings"));
$("#clearActivity").addEventListener("click",()=>{activity=[];renderActivity();toast("Activity log cleared.");});
$("#mobileMenu").addEventListener("click",()=>{$("#sidebar").classList.add("mobile-open");$("#overlay").classList.add("show");});
$("#sidebarClose").addEventListener("click",()=>{$("#sidebar").classList.remove("mobile-open");$("#overlay").classList.remove("show");});
$("#overlay").addEventListener("click",()=>{$("#sidebar").classList.remove("mobile-open");$("#overlay").classList.remove("show");});
document.addEventListener("keydown",e=>{if(e.key==="Escape")closeModal();if(!e.ctrlKey&&!e.altKey&&!e.metaKey&&!["INPUT","SELECT","TEXTAREA"].includes(document.activeElement.tagName)){const pages={"1":"overview","2":"processes","3":"scheduler","4":"memory","5":"analytics"};if(pages[e.key])showPage(pages[e.key]);}});
loadSettings();initChart();renderProcesses();renderActivity();
addActivity("KerNex session started","Local browser simulation initialized.");
$("#page-overview .eyebrow").textContent=new Date().toLocaleDateString("en-US",{weekday:"long",month:"long",day:"numeric",year:"numeric"}).toUpperCase();
sync("/api/processes");
const show=(id,label,value)=>$(id).innerHTML=`<div class="result-card"><span>${label}</span><strong>${value}</strong></div>`;
$("#runFit").addEventListener("click",async()=>{
  const out=await api("/api/memory/fit?"+new URLSearchParams({size:$("#fitSize").value,fit:$("#fitType").value}));
  if(out)show("#fitOut","Allocated block",out.hole<0?"No block fits":`${[100,500,200,300,600][out.hole]} KB`);
});
$("#runPages").addEventListener("click",async()=>{
  const out=await api("/api/memory/pages?"+new URLSearchParams({refs:$("#refs").value,frames:$("#frames").value,algo:$("#policy").value}));
  if(out)show("#pageOut","Page faults",out.faults);
});

