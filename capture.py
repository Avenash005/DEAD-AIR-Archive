"""Capture the rendered lab level viewport via MCP. Never address a user editor."""
import base64,json,struct
from smoke import m,check_lab,OUT,save

def request(name,**args):
    check_lab()
    reply=m.rpc('tools/call',dict(name='call_tool',arguments=dict(
        toolset_name='SceneCaptureToolset.SceneCaptureToolset',tool_name=name,arguments=args)))
    if reply.get('isError'):
        raise ValueError(str(reply['content'][0].get('text',''))[:300])
    images=[]
    data={}
    for block in reply.get('content',[]):
        if block['type']=='image':
            images.append(block['data'])
        if block['type']=='text':
            body=json.loads(block['text'])
            data=body.get('returnValue',body)
            if isinstance(data,dict) and isinstance(data.get('image'),dict):
                value=data['image'].pop('data',None)
                if value:
                    images.append(value)
    return data,images

if __name__=='__main__':
    worlds,_=request('ListWorlds')
    views,_=request('ListEditorViewports')
    if not any(w['worldType']=='Editor' and w['mapPath']=='/Game/FirstPerson/Lvl_FirstPerson' and w['bCanCapture'] for w in worlds):
        raise RuntimeError('Expected a rendered FirstPerson editor world')
    if not views:
        raise RuntimeError('No editor viewport present')
    info,images=request('CaptureEditorViewport',bShowUI=False)
    if not images:
        raise RuntimeError('No image data in response')
    png=base64.b64decode(images[0])
    if not png.startswith(b'\x89PNG\r\n\x1a\n'):
        raise RuntimeError('Expected PNG')
    print('Viewport',struct.unpack('>II',png[16:24]),'PNG bytes',len(png))
    (OUT/'viewport.png').write_bytes(png)
    save('viewport.json',dict(worlds=worlds,views=views,info=info))
