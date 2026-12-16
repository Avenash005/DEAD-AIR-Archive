"""Run after Before, Test, Resume, Route, Views and Record. Requires Pillow and ffmpeg."""
import csv
import array
import json
import re
import shutil
import subprocess
import wave
from pathlib import Path
from PIL import Image

root = Path(__file__).resolve().parents[2]
scratch = root / 'Saved/Phase1C1'
shots = scratch / 'Shots'
out = root / 'Docs/Phase1C1-Evidence'
out.mkdir(exist_ok=True)
assert shutil.disk_usage(root).free > 16*2**30
for mode in ('Before','Test','Resume','Route','Views','Record'):
    log = (scratch / (mode+'.log')).read_text(encoding='utf8', errors='replace')
    assert 'DEADAIR END errors=0' in log and 'DEADAIR FAIL' not in log, mode
    assert not re.search(r'Fatal error:|LogLinker: Error:|Failed to load /Game/',log)
    entries = [s for s in log.splitlines() if 'LogTemp: Display: DEADAIR ' in s or 'LogTemp: Display: MONSOON ' in s]
    (out / (mode+'.txt')).write_text('\n'.join(entries)+'\n',encoding='utf8')
    print(mode, log.count('DEADAIR PASS'), 'checks')
    for line in entries:
        if re.search('ROUTE |TIMING |mouse cap|LEGACY ',line):
            print(line)
    if mode in ('Test','Route'):
        gpu = mode+'-gpu.csv'
        shutil.copyfile(scratch/gpu,out/gpu)
        rows = list(csv.reader((out/gpu).read_text().splitlines()))[1:]
        print('Peak MiB',max(int(row[2]) for row in rows))

for i in range(7):
    pair = Image.new('RGB',(2560,720))
    for j,mode in enumerate(('Before','Views')):
        with Image.open(shots/f'{mode}-{i}.png') as im:
            assert im.size == (1920,1080)
            pair.paste(im.resize((1280,720)),(1280*j,0))
    pair.save(out/f'pair-{i}.jpg',quality=95,subsampling=0)
for name in ('Title','Pause','02-feed','03-inspect','05-panel','07-complete'):
    with Image.open(shots/(name+'.png')) as im:
        im.convert('RGB').save(out/(name+'.jpg'),quality=94)

assets=json.loads((scratch/'Audio/manifest.json').read_text())
manifest={'rights':'Original project synthesis without third-party recordings. No external licence or purchase required.',
          'new_32000Hz':assets,
          'inherited_24000Hz':{'generator':'Tools/Phase1C/audio.py',
          'cues':['Hiss','Snap','Hinge','Beacon','Fault','Ring'],'unused':['Rain']}}
(out/'audio.json').write_text(json.dumps(manifest,indent=2)+'\n')

# Match each output frame to elapsed wall time without synthesizing intermediate images.
times=[float(x) for x in re.findall(r'DEADAIR FRAME \d+ ([\d.]+)',log)]
wav=root/'Saved/BouncedWavFiles/Monsoon.wav'
with wave.open(str(wav)) as f:
    duration=f.getnframes()/f.getframerate()
    print('frames',len(times),'last',times[-1],'audio',duration,'channels',f.getnchannels())
    assert len(times)==154 and abs(duration-times[-1])<.75
    assert f.getsampwidth()==2
    samples=array.array('h',f.readframes(f.getnframes()))
    peak=max(map(abs,samples))
    print('Mixer PCM peak',peak)
    assert 100 < peak < 32767, 'Silent or full-scale capture'
video=out/'Monsoon.mp4'
with subprocess.Popen(['ffmpeg','-v','error','-y','-f','rawvideo','-pix_fmt','bgra',
        '-s','1920x1080','-framerate','30','-i','-','-i',str(wav),
        '-c:v','libx264','-preset','veryfast','-crf','18','-pix_fmt','yuv420p',
        '-c:a','aac','-b:a','192k','-movflags','+faststart',str(video)],stdin=subprocess.PIPE) as proc:
    index=0
    for n in range(round(duration*30)):
        while index+1<len(times) and times[index+1]<=n/30:
            index+=1
        frame=(shots/f'take{index:03}.bgra').read_bytes()
        assert len(frame)==1920*1080*4
        proc.stdin.write(frame)
    proc.stdin.close()
    assert proc.wait()==0
subprocess.run(['ffmpeg','-hide_banner','-i',str(video),'-af','volumedetect','-vn','-f','null','-'],check=True)
