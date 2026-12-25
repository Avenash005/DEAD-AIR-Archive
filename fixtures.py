"""Run in Blender background with factory settings only."""
from pathlib import Path
import bpy, wave, math, struct, os
lab='Replay' if os.environ.get('UE_PHASE0_REPLAY')=='1' else 'Lab'
folder=Path(__file__).resolve().parent/lab/'Fixtures'
folder.mkdir(exist_ok=True)
bpy.ops.wm.read_factory_settings(use_empty=True)
bpy.ops.mesh.primitive_cube_add(size=1)
cube=bpy.context.object
cube.name='Block'
def export(name):
    bpy.ops.export_scene.fbx(filepath=str(folder/(name+'.fbx')),add_leaf_bones=False,bake_anim=False)
export('Block')
bpy.ops.object.armature_add()
rig=bpy.context.object
rig.name='Rig'
cube.parent=rig
cube.vertex_groups.new(name=rig.data.bones[0].name).add(list(range(8)),1.0,'REPLACE')
cube.modifiers.new(name='Deform',type='ARMATURE').object=rig
export('Rig')
img=bpy.data.images.new('Tile',16,16)
img.pixels[:]=[0.12,0.5,0.7,1.0]*256
img.filepath_raw=str(folder/'Tile.png')
img.file_format='PNG'
img.save()
with wave.open(str(folder/'Tone.wav'),'wb') as w:
    w.setparams((1,2,48000,0,'NONE',''))
    w.writeframes(b''.join(struct.pack('<h',round(1200*math.sin(i*math.tau*440/48000))) for i in range(12000)))
