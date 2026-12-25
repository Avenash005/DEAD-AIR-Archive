"""Optional interactive launcher. Never close existing editors or change persisted preferences."""
from pathlib import Path
import socket,subprocess,sys

project=Path(r'D:\Main01\Main01.uproject')
editor=Path(r'D:\Unreal Engine Properties\UE_5.9\Engine\Binaries\Win64\UnrealEditor.exe')
def main():
    if not project.is_file() or not editor.is_file():
        raise SystemExit('Expected the original Main01 project and Unreal 5.9 installation.')
    count=subprocess.check_output([r'C:\Windows\System32\WindowsPowerShell\v1.0\powershell.exe',
        '-NoProfile','-NonInteractive','-Command',"[System.Diagnostics.Process]::GetProcessesByName('UnrealEditor').Length"],
        text=True,timeout=15)
    if int(count.strip()):
        raise SystemExit('An interactive Unreal Editor is open. Save your work and close it before using this launcher.')
    with socket.socket() as s:
        s.setsockopt(socket.SOL_SOCKET,socket.SO_EXCLUSIVEADDRUSE,1)
        s.bind(('127.0.0.1',8765))
    if sys.argv[1:]==['--open']:
        subprocess.Popen([str(editor),str(project),'-ModelContextProtocolStartServer','-ModelContextProtocolPort=8765'],cwd=project.parent)
    else:
        print('Checks passed. No editor launched.')
if __name__=='__main__':
    main()
