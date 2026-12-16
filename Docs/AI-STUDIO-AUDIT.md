# Studio audit • 16 December 2026

**Use D:\Main01 as the protected original.** This Codex session can write to D:\Main001, a different directory. At first inspection the latter was empty. A separate process populated Lab, Python helpers and evidence during inspection. We inspected those records and queried its live Unreal endpoint directly. We did not run those helpers, start either editor, change editor settings or edit the source project. Keep only one writer per project. See [capability evidence](MCP-CAPABILITY-MATRIX.md).

## Machine and editor

| Observation | Verified value and method |
|---|---|
| OS and CPU | Original Saved/Logs/Main01.log lines 551 and CPU init report Windows 11 26H2, 10.0.26300.10251, i7-13650HX, 14 cores. Registry build agrees, legacy ProductName says Windows 10. CIM access denied. |
| Memory | Log line 958 reports 32,387 MiB physical, 17,171 MiB free at startup. Consistent with 32 GB installed. |
| Display | nvidia-smi reports RTX 4060 **Laptop**, 8,188 MiB total, 4,039 MiB free at one sample, driver 621.14, compute 8.9. UE picked NVIDIA adapter 0, DX12 FL 12_2, SM 6.7 capable, 7,956 MB dedicated in RHI report. Intel UHD also enumerated. No power limit returned. |
| Free space | Python shutil.disk_usage snapshot C 19.25 GiB, D 34.70 GiB, E 40.86 GiB. Drive totals about 522.61, 200.19, 200.20 GiB respectively. Get-PSDrive did not return usable capacities. Recheck before cooking. |
| Engine | D:\Unreal Engine Properties\UE_5.9\Engine. Build/Build.version, Binaries/Win64/UnrealEditor.exe ProductVersion, log and MCP agree on 5.9.0 CL 61469031, Release-5.9. Interactive PID 14856 at inspection. |
| Python | py -0p lists C:\Python314\python.exe 3.14.0. Additional per-user installations ran as 3.10.11, 3.12.10 and 3.13.5 under LocalAppData/Programs/Python. UE log line 2103 loads 3.13.17. Blender uses 3.13.13. Keep environments separate. Node v22.18.0. uv path found but version launch denied. |
| Blender | E:\3D_Properties\blender\blender.exe 5.3.0, hash 02f0899d78e3. Background factory startup with auto-execution disabled confirmed RNA operators for smart UV, bake, convex hull, FBX and glTF and the Decimate modifier. No production export run. No Blender MCP registration in Codex. |
| Git | 2.50.1.windows.1, LFS 3.7.0. Both roots returned fatal outside-repository status. No commit, checkout, initialization or remote. |
| Build | vswhere reports Build Tools 2022 17.14.37906.3 complete. Hostx64/x64 cl runs as 19.44.35230, toolset 14.44.35207, MSBuild present. Community 2026 18.12.12405.243 reports incomplete at E:\vs properties. A different path E:\VisualStudio\vs properties has working cl banner 19.52.37029. Avoid relying on that registration. Neither cl nor MSBuild resolved initially via PATH. |
| Packaging | Turnkey Win64 Valid, SDK 10.0.26100.0, minimum 10.0.22621.0, log line 1204. RunUAT.bat, UnrealBuildTool.dll, UnrealInsights.exe and prebuilt Win64 UnrealGame/Shipping targets present. A separate [C++20 smoke check](Phase0-Evidence/compiler.json) compiled, linked and ran with VS 2022, x64 194435230, exit 0. UE class, cook and game launch still unverified. |

## Source inventory

`D:\Main01\Main01.uproject` is associated with 5.9, no Modules, Source or project Plugins found. Five authored Config INIs plus Content/FirstPerson/Lvl_FirstPerson.ini were inspected, along with generated settings for relevant overrides. No project AGENTS.md or Markdown was present at discovery. The global Codex AGENTS.md was empty. A separate [lab report](../PHASE0.md) appeared later. Its scope and status definitions differ. Use this audit and the linked 30-row matrix for this request. Generated Saved, DerivedDataCache and Intermediate are separate from authored content. Both project names are Main01, so match by absolute path.

* [Source SHA-256 manifest](Phase0-Evidence/source-sha256.json) covers 245 files, 135,476,779 bytes. It matched the independently present baseline. Hashes permit comparison only. A separate process later created [a sanitized checkpoint](../Checkpoints/Main01-local.zip). We verified all 245 entry names and hashes. Only Config/DefaultEngine.ini differed, with the Android file-server token removed and service disabled. Archive SHA-256 `47deb1a47271d58e218cd31e3697a7c692717950895d1b735714b469fb2ee288`. This is on the same disk. An independent backup and clean restore test are still recommended.
* 237 uassets, one World Partition map. Package counts by directory are Characters 128, LevelPrototyping 29, FirstPerson 8, Input 9, external actor packages 63 and external object 1. Include both external folders in every snapshot.
* EditorStartupMap and GameDefaultMap point to /Game/FirstPerson/Lvl_FirstPerson with BP_FirstPersonGameMode. DefaultEditor and the content browser retain older FirstPersonBP paths. Avoid treating those as active maps. FirstPersonCharacter references the simple Manny mesh, two animation Blueprints, four input actions and touch UI. Enhanced Input classes are configured. CommonUI settings, custom collision profile and 48 kHz Windows audio are present.
* DefaultEngine targets desktop maximum quality, DX12 SM6, Lumen GI/reflections, mesh distance fields, virtual shadows, ray tracing and Substrate enabled, static lighting disabled. Repeated DX12 and exposure entries should be left alone until measured. macOS Metal SM6 and Linux Vulkan SM6 entries establish intent only.
* Four explicit plugins are ModelingToolsEditorMode (editor), GameplayStateTree, ControlRig and FullBodyIK. The startup log contains [317 distinct mounts](Phase0-Evidence/mounted.txt) including ModelContextProtocol, AllToolsets, PythonScriptPlugin, EditorScriptingUtilities, Interchange, EnhancedInput, Niagara, PCG, Fab, ACLPlugin and Metasound. Mounts do not demonstrate runtime behavior. RemoteControl descriptor exists but no corresponding mount seen.
* [Lab registry export](Phase0-Evidence/observed-assets.json) from the concurrent audit covers 238 packages excluding its fixtures. It includes 97 AnimSequences, 13 static meshes, two skeletal meshes, five materials, 11 instances, 15 textures, eight regular Blueprints and a Niagara system. Our narrower FindAssets returned 175 entries. Do not equate that count with all external packages. Reference roots include Engine, Script, Niagara, ACLPlugin and ControlRig.

**Seven unresolved /Game targets** occur in the combined hard, soft, game and editor dependency export. SKM_Quinn under Heroes, full SKM_Manny, LS_Attack_01/02/03, LS_ChargedAttack and MI_Intro_Colorway are absent from that inventory. Referrers include two aim poses, attack clips, MM_WallJump and BP_WobbleTarget. The subsequent [typed dependency check](Phase0-Evidence/observed-references.json) marks the first six soft editor references. BP_WobbleTarget has a hard game dependency on absent MI_Intro_Colorway. None of the referrers was reachable from the startup map and game mode in the exported graph. Avoid this optional Blueprint until a targeted cook validates it. No broken runtime load confirmed.

## Connection timeline and skill inventory

1. User Codex TOML registers node_repl, openaiDeveloperDocs and unreal at `http://127.0.0.1:8765/mcp` for the latter. A call_tool approval setting exists. No native Unreal or Blender functions were exposed to this session. Directory searches yielded no usable new tool. Codex provided shell, patches, web research, image inspection and generation, GitHub and collaboration interfaces. No extra worker was provisioned.
2. Original log lines 2098–2099 show a failed 127.0.0.1:8000 bind. netstat found PID 11904 Manager on wildcard 8000. No request sent to that service. Port 40131 is trace control. Registration of 120 toolsets at line 2639 does not establish a listening server. Initial POST to 8765 failed with WinError 10061.
3. Lab/Saved/Logs/Main01.log line 1103 records a failed start with no writable Installed DDC node. The subsequent Lab/User/Saved/Logs/Main01.log lines 1952–1953 record successful loopback binding. netstat, Lab/audit.pid, process executable and initialize metadata agreed on UnrealEditor-Cmd PID 18452, `D:/Main001/Lab/Main01.uproject`. Our HTTP 200 session negotiated 2025-06-18 with unreal-mcp 5.9.0-61469031. This is time-specific evidence, not persistent connectivity.
4. [ListSkills response](Phase0-Evidence/corroboration.json) returned 85 entries, including PCG, UMG, Blueprints, scene capture, MetaSound, Niagara, Sequencer and engine runbooks. Entries can overlap. Reviewed headless-run, build diagnosis, log triage, scene capture diagnostics and skill guidance. Codex plugin management was used for connector discovery. The available general skills also cover image generation, video analysis, office files, visualization, computer use and skill authoring. No dedicated Codex UE or Blender skill in the session list.

## Additional rendered session

Two render attempts failed to create shader exchange files. A later offscreen DX12 process used project-local scratch storage and five local shader workers. It reached 127.0.0.1:8765 under PID 24036. Direct checks matched Lab/Main01.uproject and returned the template map. We captured a [619×370 editor frame](Phase0-Evidence/direct-editor.png) and read live [PIE timing and world data](Phase0-Evidence/render-reads.json). A separate test also recorded [input-driven displacement](Phase0-Evidence/play.json). The launch capped t.MaxFPS at 20. The log had EOS_NoConnection SDK configuration warnings. The local test still worked. Standalone offline behavior remains unverified.

## Recheck without editing

Run these read-only checks in PowerShell from D:\Main001. Use the [connection procedure](INSTALLATION-PLAN.md) for a fresh endpoint. Never print raw INIs, full personal configuration or unfiltered logs.

```powershell
Get-Content 'D:\Unreal Engine Properties\UE_5.9\Engine\Build\Build.version'
Get-Process -Name 'UnrealEditor*' | Select-Object Id,Path
netstat -ano -p tcp | Select-String ':(8000|8765)\s'
nvidia-smi --query-gpu=name,driver_version,memory.total,memory.free --format=csv
git -C 'D:\Main01' status --short --branch
python -I -c "import pathlib,json,hashlib; p=pathlib.Path('D:/Main01'); m=json.loads(pathlib.Path('Docs/Phase0-Evidence/source-sha256.json').read_text()); print([n for n,v in m.items() if not (p/n).is_file() or hashlib.sha256((p/n).read_bytes()).hexdigest()!=v[1]])"
```

An empty list checks recorded files only. Compare the directory list for additions. Inspect the [security notes](SECURITY-AND-LICENSING.md) before any repository creation.
