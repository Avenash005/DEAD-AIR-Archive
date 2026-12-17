"""Edits specific to the captured Phase 2C take. Keep the timestamped full recording intact."""
from pathlib import Path
import subprocess
base=Path(__file__).resolve().parents[2]
out=base/'Docs/Production/Phase2C-Evidence'
source=out/'Opening.mp4'
def ff(*args):
    subprocess.run(['ffmpeg','-v','error','-xerror','-threads','2','-y',*map(str,args)],check=True)
for name,start,stop in [('Cooking',14.85,19.56),('Companion',35.9,44.98)]:
    ff('-ss',start,'-i',source,'-t',stop-start,'-c:v','libx264','-threads','2','-crf',18,'-preset','veryfast',
       '-c:a','aac','-b:a','192k','-movflags','+faststart',out/(name+'.mp4'))
cuts=[(8.6,10.5),(14.97,19.5),(22.9,25.5),(27,31.53),(35.99,45.01)]
parts=[]
streams=[]
for j,(start,end) in enumerate(cuts):
    parts+=[f'[0:v]trim=start={start}:end={end},setpts=PTS-STARTPTS[v{j}]',f'[0:a]atrim=start={start}:end={end},asetpts=PTS-STARTPTS[a{j}]']
    streams.append(f'[v{j}][a{j}]')
ff('-i',source,'-filter_complex',';'.join(parts+[''.join(streams)+'concat=n=5:v=1:a=1[v][a]']),'-map','[v]','-map','[a]',
   '-c:v','libx264','-threads','2','-preset','veryfast','-crf',18,'-c:a','aac','-movflags','+faststart',out/'Showcase.mp4')
for path in out.glob('*.mp4'):
    ff('-i',path,'-f','null','-')
    print(path.name,subprocess.check_output(['ffprobe','-v','error','-of','compact','-show_entries','stream=duration,width,height,channels,channel_layout',str(path)],text=True).strip())
ff('-i',out/'Showcase.mp4','-vf','fps=1/2,scale=384:216,tile=3x4','-frames:v','1',base/'Saved/Phase2C/Showcase.jpg')
