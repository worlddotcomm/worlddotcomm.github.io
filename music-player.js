
(() => {
 const audio=document.getElementById('background-audio');
 const tracks=JSON.parse(document.getElementById('music-tracks').textContent);
 if(!audio || !tracks.length) return;
 const el=id=>document.getElementById(id);
 const play=el('music-play'), prev=el('music-prev'), next=el('music-next');
 const mute=el('music-mute'), top=el('music-top-mute');
 const seek=el('music-seek'), volume=el('music-volume');
 const player=el('music-player');
 let index=0;
 let stoppedByUser=false;
 let userPaused=false;
 let muted=false;
 let seeking=false;
 const GESTURES=['pointerdown','mousedown','touchend','click','keydown'];

 audio.volume=.35;
 audio.loop=tracks.length===1;
 const fmt=t=>{
   if(!Number.isFinite(t))return '0:00';
   t=Math.max(0,Math.floor(t));
   return Math.floor(t/60)+':'+String(t%60).padStart(2,'0');
 };
 function render(){
   const playing=!audio.paused;
   play.setAttribute('aria-label',playing?'Pause':'Play');
   play.title=playing?'Pause':'Play';
   el('music-play-icon').setAttribute('d',playing?'M3 2.5h3.5v11H3zM9.5 2.5H13v11H9.5z':'M4 2.5v11l9-5.5z');
   mute.setAttribute('aria-pressed',String(muted));
   mute.textContent=muted?'Unmute':'Mute';
   top.setAttribute('aria-pressed',String(muted));
   top.setAttribute('aria-label',muted?'Unmute music':'Mute music');
   top.title=muted?'Unmute music':'Mute music';
   el('music-top-label').textContent=muted?'Unmute':'Mute';
   el('music-top-icon').setAttribute('d',muted?'M12 6l6 8M18 6l-6 8':'M12 6.5c2 2 2 5 0 7M14.5 4c4 3.5 4 8.5 0 12');
 }
 function load(i){
   index=(i+tracks.length)%tracks.length;
   const t=tracks[index];
   audio.src=t.src;
   el('music-title').textContent=t.title;
   el('music-artist').textContent=t.artist||'';
   el('music-artist').hidden=!t.artist;
   seek.value=0;
   el('music-current').textContent='0:00';
   el('music-duration').textContent=fmt(t.duration);
   render();
 }
 function stopListening(){
   for(const t of GESTURES) document.removeEventListener(t,firstInteraction,true);
 }
 function start(){
   try{
     const promise=audio.play();
     if(promise && promise.catch) promise.catch(()=>render());
   }catch(e){render();}
 }
 function setMuted(value){
   muted=value;
   audio.muted=value;
   render();
 }
 function toggleMute(){
   stoppedByUser=true;
   stopListening();
   if(!muted){
     setMuted(true);
     audio.pause();
   }else{
     setMuted(false);
     if(audio.volume===0){audio.volume=.35;volume.value=35;}
     if(!userPaused) start();
   }
   render();
 }
 function firstInteraction(e){
   if(stoppedByUser || !audio.paused){stopListening();return;}
   const target=e.target;
   if(target instanceof Element && target.closest('#music-player, #music-top-mute')) return;
   if(e.type==='keydown' && (e.key==='Escape' || e.ctrlKey || e.metaKey || e.altKey)) return;
   start();
 }

 play.addEventListener('click',()=>{
   stoppedByUser=true;
   stopListening();
   if(!audio.paused){
     userPaused=true;
     audio.pause();
   }else{
     userPaused=false;
     if(muted) setMuted(false);
     start();
   }
   render();
 });
 function change(delta){
   const wasPlaying=!audio.paused;
   load(index+delta);
   if(wasPlaying) start();
 }
 prev.addEventListener('click',()=>change(-1));
 next.addEventListener('click',()=>change(1));
 mute.addEventListener('click',toggleMute);
 top.addEventListener('click',toggleMute);
 audio.addEventListener('ended',()=>{
   load(index+1);
   if(!userPaused && !muted) start();
 });
 audio.addEventListener('play',render);
 audio.addEventListener('playing',()=>{
   if(userPaused || muted){audio.pause();return;}
   stopListening();
   render();
 });
 audio.addEventListener('pause',render);
 audio.addEventListener('timeupdate',()=>{
   if(!seeking && Number.isFinite(audio.duration) && audio.duration>0)
     seek.value=String(Math.round(audio.currentTime/audio.duration*1000));
   el('music-current').textContent=fmt(audio.currentTime);
 });
 audio.addEventListener('loadedmetadata',()=>{
   el('music-duration').textContent=fmt(audio.duration);
 });
 const setSeek=()=>{
   const duration=Number.isFinite(audio.duration)?audio.duration:tracks[index].duration;
   if(duration){
     audio.currentTime=Number(seek.value)/1000*duration;
     el('music-current').textContent=fmt(audio.currentTime);
   }
 };
 seek.addEventListener('input',()=>{seeking=true;setSeek();});
 seek.addEventListener('change',()=>{setSeek();seeking=false;});
 volume.addEventListener('input',()=>{
   audio.volume=Number(volume.value)/100;
 });

 load(0);
 for(const t of GESTURES) document.addEventListener(t,firstInteraction,{capture:true,passive:true});
 start();
})();
