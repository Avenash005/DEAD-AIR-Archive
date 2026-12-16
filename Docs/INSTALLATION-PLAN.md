# Approval and installation order

**Stop at Phase 0.** These are proposed steps for the next authorization. The baseline requires zero new plugins. The suggested target is a new, sanitized working copy in D:\Main001. The lab contains experiments and is unsuitable as the production baseline.

## First session after approval

| Order | Owner and estimated time | Work and proof |
|---|---|---|
| 1 | Director + Codex, 10–15 min | Confirm event start, permitted preparatory work, original source path, use of a fresh copy, local checkpointing and disk budget. Keep rules-dependent work on hold. |
| 2 | Codex, 20–40 min | Inventory disk. Copy only approved source files including both external package trees into a new empty target. Exclude generated folders and secrets. Document sanitized configuration differences. Compare hashes, keep a private backup and test opening a restored copy. Initialize project-local Git/LFS only with approval, no remote. |
| 3 | Codex, 10–20 min | Reuse native MCP. Check port ownership, select one target and verify the path through the procedure below. Require an interactive rendered editor for visual checks. No persistent preferences needed. |
| 4 | Codex, 30–60 min | Repeat a small fixture in a new QA folder. Create new non-partitioned level, import one mesh and swatch, verify scale, collision and material. Compile one Blueprint, test one mapping, start and stop Play In Editor (PIE), save only the new assets, reopen and compare. |
| 5 | Codex + director, 30–60 min | Gather real DX12 screenshots, CSV, movement assertion and one audio check. Avoid simultaneous editors on limited VRAM. Do not force-close a user session. |
| 6 | Codex, 45–120 min | Run targeted Win64 Development packaging into a new directory. Inspect the first failing cook dependency, if any. Verify offline launch, one-player movement, restart and clean exit. Record hashes, log paths and exact build command. |
| 7 | Director, 10–20 min | Review the build and visual comparison. Accept, revise or pause. Only then decide whether any additional integration is worth testing. |

Estimated **155–335 minutes** total (about 2.6–5.6 hours), including two director windows, excluding long shader compiles, low disk remediation, installer repair and competition delays. Some of step 5 needs human judgment. Allow about 25–45 minutes of director involvement overall. Time estimates assume a healthy writable project, SDK and cache. Stop after 30 minutes spent debugging an optional integration.

## Connection procedure

1. Inspect the chosen project's absolute .uproject path, current log and known process. Check `netstat -ano -p tcp` for ports 8000 and 8765. Another application owns 8000 at discovery. Do not stop it. Ensure 8765 is unused or belongs to the intended Unreal process. Never reuse a session based only on project display name.
2. On the next approved editor launch, pass `-ModelContextProtocolStartServer -ModelContextProtocolPort=8765` to the installed UnrealEditor.exe with the new quoted project path. Epic documents the [server controls](https://dev.epicgames.com/documentation/unreal-engine/unreal-mcp-in-unreal-editor). Keep loopback only. If the editor is already open, the documented console command `ModelContextProtocol.StartServer 8765` is an alternative subject to approval. Avoid opening the same project twice.
3. Confirm the log shows 127.0.0.1:8765 and /mcp. Use a fresh client connection if native discovery is stale. POST JSON-RPC initialize to that path with protocol 2025-06-18 and accept JSON and event stream. Use the negotiated version and session header in memory, send notifications/initialized and tools/list. Match returned projectFile, processId and engineVersion. Abort on mismatch.
4. Call list_toolsets, describe_toolsets and describe_tools. Use [check_connection.py](Phase0-Evidence/check_connection.py) with the expected project path and current verified editor PID. Example from D:\Main001 is `python -I -B Docs\Phase0-Evidence\check_connection.py Lab\Main01.uproject <pid>`. Substitute the numeric PID only after checking its executable. This helper targets the observed Windows/UE build and loopback port, with no auto-start. During PIE it uses ListWorlds. With PIE stopped, require a read-only GetCurrentLevel result before considering writes. Example request for an initialized session follows.

```json
{
  "jsonrpc": "2.0",
  "id": 4,
  "method": "tools/call",
  "params": {
    "name": "call_tool",
    "arguments": {
      "toolset_name": "EditorToolset.LevelToolset",
      "tool_name": "GetCurrentLevel",
      "arguments": {}
    }
  }
}
```

5. Check tool errors even after HTTP 200. If unavailable, troubleshoot listener, URL, session and approval state in that order. Use trusted editor scripting only where authorized. Never weaken client security settings to get past a failure.
6. A headless session may use NullRHI for data checks only. Provide writable project-specific cache, user and temporary directories. Two separate rendered lab launches failed to create shader transfer files under UnrealXGEWorkingDir and UnrealShaderWorkingDir. Check permissions and redirect supported scratch paths to approved storage. A subsequent lab launch reached rendering with local scratch storage, offscreen rendering and local shader compilation. Avoid editing engine source. Capture the actual exit status, earliest fatal message and last complete log milestone. Use finite process and hang timeouts. Stop only a process owned by the run.

## Windows proof before gameplay

Use [Epic's packaging workflow](https://dev.epicgames.com/documentation/unreal-engine/packaging-your-project) from the approved clean project. Example argument outline for RunUAT.bat, with paths set by the coordinator after checking they are new. For the Blueprint-only project try the installed prebuilt target. If a module is required, diagnose UBT separately and add an explicit build stage.

```text
BuildCookRun -project="<absolute project file>" -noP4 -unattended
-platform=Win64 -clientconfig=Development -cook -stage -pak -package
-map=/Game/FirstPerson/Lvl_FirstPerson -archive -archivedirectory="<new absolute archive folder>"
```

Join the arguments as a single invocation. This is a planned test, not an executed command. Analyze BP_WobbleTarget separately before any all-content cook. Check no unexpected plugin, editor service, credentials or raw sources are staged. Only a launched executable counts. Repeat Shipping with the final approved map list and test on a second machine when available.

## Optional additions in priority order

1. Prefer installed Blender Python before a socket bridge. A local script and import round trip is included above.
2. If permitted, obtain a single approved CC0 file and validate the rights ledger and offline import, estimated 15–30 minutes.
3. Only for a demonstrated gap, review one candidate at a time from the [comparison](TOOL-COMPARISON.md). Allow 1–3 hours for a Blender MCP or Unreal bridge trial on a disposable copy. Require separate approval for any plugin, installer or account change. Verify owner, signed release or checksum against upstream, source, network behavior, version pin and license.
4. Cloud services, generative weights and voice tools stay deferred. Require separate event clearance, privacy review, budget and explicit authorization. No unattended auto-install or account linking.

Rollback by closing the owned test session, returning to the previous clean snapshot and pointing the client back to its recorded endpoint. Preserve failed runs for diagnosis. Never reset the original project, replace a map or delete assets as a rollback shortcut.
