const { spawn } = require('node:child_process');
const path = require('node:path');
const levels = require('../public/levels.json');
module.exports = async (req,res) => {
  if(!['GET','POST'].includes(req.method)) return res.status(405).json({error:'GET or POST required'});
  let data=req.method==='GET'?req.query:req.body;
  if(typeof data==='string') {try{data=JSON.parse(data)}catch{return res.status(400).json({error:'Invalid JSON'})}}
  const {algorithm,levelId}=data||{};
  const level=levels.find(l=>l.id===Number(levelId));
  if(!level||!['bfs','dfs','greedy','astar'].includes(algorithm))
    return res.status(400).json({error:'Invalid level or algorithm'});
  try {
    const result=await new Promise((resolve,reject)=>{
      const child=spawn(path.join(process.cwd(),'engine','solver'),[],{stdio:['pipe','pipe','pipe']});
      let out='',err='';
      const timer=setTimeout(()=>{child.kill();reject(new Error('Solver time limit'));},4500);
      child.stdout.on('data',d=>out+=d);child.stderr.on('data',d=>err+=d);
      child.on('error',e=>{clearTimeout(timer);reject(e)});
      child.on('close',code=>{clearTimeout(timer);if(code!==0)return reject(new Error(err||'Solver failed'));try{resolve(JSON.parse(out))}catch(e){reject(e)}});
      child.stdin.on('error',()=>{});
      child.stdin.end(algorithm+' '+level.rows[0].length+' '+level.rows.length+'\n'+level.rows.join('\n')+'\n');
    });
    res.setHeader('Cache-Control','no-store');
    res.status(200).json({algorithm,...result});
  } catch(e) {res.status(500).json({error:'C++ solver unavailable: '+e.message});}
};
