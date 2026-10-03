const fs=require('fs'),path=require('path');
const sharp=require('sharp');
const sizes=[16,20,24,32,48,64,128,256];
function svg(n){
 const small=n<=24,u=n/256,ring=small?1.15:Math.max(1.4,n*.028),margin=small?.8:n*.04,cy=n*.73;
 const grid=small?3:n*.137,gap=small?1:n*.024,cell=(grid-gap)/2;
 let symbols=`<circle cx="${n*.285}" cy="${cy}" r="${small?1.25:n*.048}" fill="#45d7c6"/>`;
 for(let r=0;r<2;r++)for(let c=0;c<2;c++)symbols+=`<rect x="${(small?Math.floor(n*.5-grid/2):n*.5-grid/2)+c*(cell+gap)}" y="${(small?Math.floor(cy-grid/2):cy-grid/2)+r*(cell+gap)}" width="${cell}" height="${cell}" rx="${small?0:n*.012}" fill="#69a7f5"/>`;
 const line=small?.85:n*.02,pitch=small?1.3:n*.037,width=small?2.8:n*.126;
 for(let k=-1;k<=1;k++)symbols+=`<rect x="${n*.717-width/2}" y="${cy+k*pitch-line/2}" width="${width}" height="${line}" rx="${line/2}" fill="#d986cf"/>`;
 return `<svg xmlns="http://www.w3.org/2000/svg" width="${n}" height="${n}"><defs><linearGradient id="ring" x1="0" y1="0" x2="1" y2="1"><stop stop-color="#49d8d0"/><stop offset=".5" stop-color="#588de9"/><stop offset="1" stop-color="#a77bdc"/></linearGradient><linearGradient id="body" x2=".6" y2="1"><stop stop-color="#202c40"/><stop offset="1" stop-color="#0e1220"/></linearGradient></defs><circle cx="${n/2}" cy="${n/2}" r="${n/2-margin-ring/2}" fill="url(#body)" stroke="url(#ring)" stroke-width="${ring}"/><path fill="#f9fbff" fill-rule="evenodd" transform="translate(0 ${small?-n*.025:0}) scale(${u})" d="M111 52 H145 L181 155 H151 L144 134 H111 L104 155 H75 Z M118 111 H137 L127.5 80 Z"/>${symbols}</svg>`;
}
(async()=>{
 let entries=[],offset=6+16*sizes.length;
 for(const n of sizes){
  const s=svg(n);fs.writeFileSync(path.join(__dirname,`LockIndicator-${n}.svg`),s);
  const png=await sharp(Buffer.from(s),{density:n<=24?72:384}).resize(n,n).png().toBuffer();fs.writeFileSync(path.join(__dirname,`LockIndicator-${n}.png`),png);
  const e=Buffer.alloc(16);e[0]=n===256?0:n;e[1]=e[0];e.writeUInt16LE(1,4);e.writeUInt16LE(32,6);e.writeUInt32LE(png.length,8);e.writeUInt32LE(offset,12);offset+=png.length;entries.push({e,png});
 }
 const h=Buffer.alloc(6);h.writeUInt16LE(1,2);h.writeUInt16LE(sizes.length,4);
 fs.writeFileSync(path.join(__dirname,'LockIndicator.ico'),Buffer.concat([h,...entries.map(x=>x.e),...entries.map(x=>x.png)]));
 fs.copyFileSync(path.join(__dirname,'LockIndicator-256.svg'),path.join(__dirname,'LockIndicator-master.svg'));
 fs.copyFileSync(path.join(__dirname,'LockIndicator.ico'),path.join(__dirname,'../../src/LockIndicator/Assets/LockIndicator.ico'));
 console.log('Generated ICO sizes:',sizes.join(', '));
})();
