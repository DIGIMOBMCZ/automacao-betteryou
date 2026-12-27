// node still.js <pasta_saida> <seg> <seg> ...  -> quadros parados para conferir antes de renderizar
const {chromium}=require('playwright');(async()=>{const [,,o,...T]=process.argv;const b=await chromium.launch();const p=await b.newPage({viewport:{width:1080,height:1920}});
p.on('pageerror',e=>console.log('ERR',e.message));p.on('console',m=>m.type()=='error'&&console.log(m.text()));await p.goto('file://'+require('path').resolve('proj')+'/index.html');await p.waitForFunction('window.READY',null,{timeout:20000});
for(const t of T){await p.evaluate(t=>seek(+t),t);await p.screenshot({path:`${o}/${(+t).toFixed(2).padStart(5,'0')}.jpg`,type:'jpeg',quality:88})}await b.close()})()
