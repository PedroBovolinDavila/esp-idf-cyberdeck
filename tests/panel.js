// Run from the project root with Node 18 or later.
const fs=require('fs'),vm=require('vm'),assert=require('assert');
const js=fs.readFileSync('main/panel.html','utf8').split('<script>')[1].split('</script>')[0];
let inbox=[],ticket=0;
function phone(role){
 const fields={};
 const el=id=>fields[id]??={value:'',setAttribute(){},scrollIntoView(){},focus(){},replaceChildren(){this.items=[]},appendChild(n){this.items.push(n.textContent)}};
 const ctx={TextEncoder,AbortSignal,setInterval(){},document:{getElementById:el,createElement:()=>({}),addEventListener(){}},fetch:async(path,options)=>{
   assert.equal(options.headers['X-Profile'],role);
   const data=JSON.parse(options.body);
   if(data.wish){assert.equal(role,'guest');assert.equal(data.ticket,ticket);inbox.unshift(data.wish);ticket=0}
   const owner=role==='owner';
   return {ok:true,json:async()=>({owner,ticket:owner?0:ticket,wishes:inbox.length,inbox:owner?inbox:undefined})};
 }};
 vm.runInNewContext(js,ctx);
 el(role).onclick();
 return {el,submit:id=>el(id).onsubmit({preventDefault(){}}),refresh:ctx.refresh};
}
(async()=>{
 const a=phone('guest'),b=phone('owner');
 await a.submit('login');await b.submit('login');
 assert(a.el('incoming').hidden && a.el('compose').hidden);
 ticket=1;await a.refresh();
 assert(!a.el('compose').hidden);
 a.el('wish').value='Uma noite de estrelas ✨';
 await a.submit('wishForm');assert(a.el('compose').hidden);
 await b.refresh();assert.deepEqual(b.el('outbox').items,['Uma noite de estrelas ✨']);
 assert(b.el('compose').hidden && a.el('post').hidden);
 console.log('OK panel');
})().catch(e=>{console.error(e);process.exitCode=1});
