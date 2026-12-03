const {spawnSync}=require('node:child_process');
const assert=require('node:assert/strict');
const levels=require('../public/levels.json');
const algos=['bfs','dfs','greedy','astar'];
function verify(level,path,pushes){
  const a=level.rows.join('').split(''),w=level.rows[0].length,h=level.rows.length;
  const targets=new Set(),boxes=new Set();let player=-1,p=0;
  a.forEach((c,i)=>{if('.+*'.includes(c))targets.add(i);if('$*'.includes(c))boxes.add(i);if('@+'.includes(c))player=i;});
  const offset={U:[0,-1],D:[0,1],L:[-1,0],R:[1,0]};
  for(const d of path){assert(offset[d]);const [dx,dy]=offset[d];const at=i=>{const x=i%w+dx,y=Math.floor(i/w)+dy;return x<0||x>=w||y<0||y>=h?-1:y*w+x;};const n=at(player);assert(n>=0&&a[n]!=='#');if(boxes.has(n)){const z=at(n);assert(z>=0&&a[z]!=='#'&&!boxes.has(z));boxes.delete(n);boxes.add(z);p++;}player=n;}
  assert([...boxes].every(x=>targets.has(x)));assert.equal(p,pushes);
}
for(const l of levels){let results={};for(const k of algos){const run=spawnSync('./engine/solver',[],{input:k+' '+l.rows[0].length+' '+l.rows.length+'\n'+l.rows.join('\n')+'\n',encoding:'utf8',timeout:5000});assert.equal(run.status,0,run.stderr);const r=JSON.parse(run.stdout);results[k]=r;if(r.solved)verify(l,r.path,r.pushes);if(l.id===1){assert(r.solved);assert.equal(r.path,'UU');assert.equal(r.pushes,2);}if(k==='astar')assert(r.solved,'A* regression on level '+l.id);console.log(l.id,k,r.solved?'solved '+r.path.length:r.limited?'limited':'exhausted');}if(results.bfs.solved&&results.astar.solved)assert.equal(results.bfs.path.length,results.astar.path.length);}
console.log('All reported solution paths validated.');
