"""Capture current editor view after moving camera and allowing rendering to settle."""
from run import *
views={
    'living':(60,291,153,-13,-9),
    'bedroom':(626,86,143,-35,-10),
    'kitchen':(604,415,150,21,-8),
    'corridor':(474,248,155,0,-6),
    'broadcast':(268,205,126,-27,-6),
    'table':(144,276,154,39,-14)
}
def shot(name,pose):
    x,y,z,yaw,pitch=pose
    ue(f"""
import unreal as u
ed=u.get_editor_subsystem(u.UnrealEditorSubsystem)
ed.set_level_viewport_camera_info(u.Vector({x},{y},{z}),u.Rotator(roll=0,pitch={pitch},yaw={yaw}))
str(ed.get_level_viewport_camera_info())
""")
    time.sleep(1.5)
    tool(m.CAPTURE,'CaptureEditorViewport',image=True,bShowUI=False)
    time.sleep(1.2)
    if folder.name=='final':
        path=SOURCE/(name+'_hi.png')
        before=path.stat().st_mtime_ns if path.exists() else 0
        ue(f"unreal.AutomationLibrary.take_high_res_screenshot(1440,860,{path.as_posix()!r},delay=0.25)\nTrue")
        for i in range(80):
            time.sleep(.25)
            if path.exists() and path.stat().st_mtime_ns>before:
                png=path.read_bytes()
                if b'IEND' in png[-12:]:
                    break
        else:
            raise TimeoutError(str(path))
    else:
        png=tool(m.CAPTURE,'CaptureEditorViewport',image=True,bShowUI=False)
    assert png[:8]==b'\x89PNG\r\n\x1a\n'
    (folder/(name+'.png')).write_bytes(png)
    print(name,len(png),flush=True)
if __name__=='__main__':
    assert not tool(app,'IsPIERunning') and level()==LEVEL
    folder=OUT/sys.argv[1]
    folder.mkdir(exist_ok=True)
    ue("""s=unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)
s.editor_set_game_view(True)
s.editor_set_viewport_realtime(True)
s.editor_invalidate_viewports()
True""")
    for name in sys.argv[2:] or views:
        shot(name,views[name])
    (folder/'poses.json').write_text(json.dumps(views,indent=2))
