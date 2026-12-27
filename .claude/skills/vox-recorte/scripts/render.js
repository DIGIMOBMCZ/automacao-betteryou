// node render.js <total_de_quadros> [quadro_inicial] [pasta_do_projeto]  -> fr/0000.jpg ... (30 fps)
const {chromium}=require('playwright'),fs=require('fs');(async()=>{const N=+process.argv[2],F=+process.argv[3]||0,W=4;fs.mkdirSync('fr',{recursive:true});
await Promise.all([...Array(W)].map(async(_,w)=>{const b=await chromium.launch(),p=await b.newPage({viewport:{width:1080,height:1920}});p.on('pageerror',e=>console.log('ERR',e.message));
await p.goto('file://'+require('path').resolve(process.argv[4]||'proj')+'/index.html');await p.waitForFunction('window.READY');for(let i=F+w;i<N;i+=W){await p.evaluate(t=>seek(t),i/30);await p.screenshot({path:`fr/${String(i).padStart(4,'0')}.jpg`,type:'jpeg',quality:95})}await b.close()}));})()
