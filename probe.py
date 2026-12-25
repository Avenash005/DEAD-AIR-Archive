"""Local-only MCP probe. Uses no network proxies or stored credentials."""
from phase0 import save, LAB, PORT
import json, http.client, sys, subprocess

class MCP:
    def __init__(self):
        self.headers={'Content-Type':'application/json','Accept':'application/json, text/event-stream'}
        self.i=0
        init=self.rpc('initialize',dict(protocolVersion='2025-06-18',capabilities={},clientInfo=dict(name='phase0',version='1.0')))
        self.headers['MCP-Protocol-Version']=init['protocolVersion']
        self.info={k:init[k] for k in ('serverInfo','protocolVersion')}
        self.rpc('notifications/initialized',{},True)
    def rpc(self,method,params,notify=False):
        self.i+=1
        req=dict(jsonrpc='2.0',method=method,params=params)
        if not notify:
            req['id']=self.i
        c=http.client.HTTPConnection('127.0.0.1',PORT,timeout=35)
        try:
            c.request("POST","/mcp",json.dumps(req),self.headers)
            r=c.getresponse()
            sid=r.getheader('Mcp-Session-Id')
            if sid:
                self.headers['Mcp-Session-Id']=sid
            if r.status not in (200,202,204):
                raise RuntimeError((method,r.status,r.read(180)))
            if notify:
                return
            if 'text/event-stream' in r.getheader('Content-Type',''):
                msg=json.loads(next(line[5:] for line in r if line.startswith(b'data:')))
            else:
                msg=json.loads(r.read())
            if 'error' in msg:
                raise ValueError(msg['error'])
            return msg['result']
        finally:
            c.close()
    def call(self,name,**args):
        v=self.rpc('tools/call',dict(name=name,arguments=args))
        s='\n'.join(t.get('text','') for t in v.get('content',[]))
        if v.get('isError'):
            raise ValueError(s[:450])
        try:
            return json.loads(s)
        except ValueError:
            return s

def check_lab():
    pid=(LAB/'audit.pid').read_text()
    rows=subprocess.check_output(['netstat','-ano','-p','TCP'],text=True).splitlines()
    if not any(row.split()[1:]==[f'127.0.0.1:{PORT}','0.0.0.0:0','LISTENING',pid] for row in rows):
        raise RuntimeError("Expected lab listener missing")

if __name__=='__main__':
    m=MCP()
    print(m.info)
    tools=m.rpc('tools/list',{})['tools']
    print([t['name'] for t in tools])
    check_lab()
    save('meta.json',dict(**m.info,tools=tools))
    for t in tools:
        print(t['name'],str(t['inputSchema'])[:620])
    v=m.call('list_toolsets')
    print(type(v),str(v)[:460])
    save('toolsets.json',v)
