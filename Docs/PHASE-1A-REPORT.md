# Phase 1A readiness report

**Authoritative project** `D:\Main001\Main01.uproject`

## Workspace and recovery

- The Phase 0 verifier passed for all 245 original project source files and the sanitized archive. All 245 entries were restored into the workspace and compared byte for byte before changes. The archive contains 135,476,734 bytes of project source and includes the external actor packages. The restore excluded generated project folders, the Phase 0 lab and the original Android credential.
- The original project is `D:\Main01\Main01.uproject`. Its source hashes passed again after the development workspace was created. No original maps were edited. An `AGENTS.md` was absent at both project roots and their common drive root.
- Initial local Git checkpoint `9b0b2c7c7a33944cf8de9342e0ffdc35351e145f`. Git and LFS integrity checks passed. A separate checkout restored all 245 project files, with line-ending normalization for text files. The ZIP remains available in `Checkpoints\Main01-local.zip`.
- Verified development checkpoint `df932590589d3b2641c3609a29e65ece58eaa65f` includes the asset repair and explicitly disables the unused Android File Server plugin in this project. An earlier editor launch generated a fresh token in the development config. The sanitized config was restored, and the final launch neither mounted the plugin nor regenerated the token. Git and LFS integrity checks passed again. LFS tracks Unreal map and asset packages, including supported sidecar files. Generated files, credentials, archives and the QA level are ignored. No Git remote is configured.

## MCP and editor

- PID 11904, process name `Manager`, owned the listener on `0.0.0.0:8000`. Its executable path was unavailable. The process was left alone.
- [Open-Development.ps1](../Open-Development.ps1) passes the installed editor's MCP startup and port arguments. The selected endpoint is `http://127.0.0.1:8765/mcp`.
- The rendered development editor opened `/Game/FirstPerson/Lvl_FirstPerson`. MCP returned the exact project path and UE 5.9.0 build 61469031. Fresh handshakes matched the listener and editor PIDs before and after restart, first 38224 and then 32200. See the [first session](Phase1A-Evidence/startup.json) and [restart session](Phase1A-Evidence/restart.json).
- After the Android File Server change, the [final session](Phase1A-Evidence/final.json) repeated the handshake, startup map read and asset checks on PID 3384. Port 8765 was bound to loopback and PID 11904 still owned port 8000.
- Through MCP, the editor created a camera actor in `/Game/Phase1A_QA/L_MCP`, moved it to (100, 200, 300) cm, read back the transform, then deleted it and verified its absence. The [619 × 370 PNG](Phase1A-Evidence/viewport.png) shows the temporary level's viewport grid and axes. The startup map reopened after the test.
- The cold launch reached shader compilation before it opened the listener. Reusing generated shader cache entries from the Phase 0 lab allowed the development copy to finish startup. A tool request sent during startup received a slow-task response and succeeded after startup. A test-script argument collision was fixed before the actor was created.

## Asset references

- Restored `/Game/DemoTemplate/_Core/MI_Intro_Colorway` from the installed UE 5.9 `TP_UEIntro_BP` template. The source and restored files share SHA-256 `6e3f9dbd6d8073f8bd19ca85547c00a799786945d2b4e3ac6c64791a1890371e`. The installed template copy of the referring `BP_WobbleTarget` matched the development Blueprint byte for byte. The material names the existing `MI_DefaultColorway` as its parent.
- The development editor loaded the material and the Blueprint generated class, confirmed the hard game reference, and found zero missing hard game packages under `/Game`.
- The remaining six targets are soft editor references. No exact replacement was verified in the original project, the workspace or the installed project templates. The similarly named mannequin meshes under unrelated engine plugin paths were left in place.

| Unresolved package | Referrers |
| --- | --- |
| `/Game/Characters/Heroes/Mannequin/Meshes/SKM_Quinn` | Two pistol ADS aim poses |
| `/Game/Characters/Mannequins/Meshes/SKM_Manny` | Four unarmed attack clips and `MM_WallJump` |
| `/Game/Characters/Mannequins/Animations/EditableAnimations/LS_Attack_01` | `MM_Attack_01` and `MM_WallJump` |
| `/Game/Characters/Mannequins/Animations/EditableAnimations/LS_Attack_02` | `MM_Attack_02` |
| `/Game/Characters/Mannequins/Animations/EditableAnimations/LS_Attack_03` | `MM_Attack_03` |
| `/Game/Characters/Mannequins/Animations/EditableAnimations/LS_ChargedAttack` | `MM_ChargedAttack` |

The full reference paths are recorded in the [Phase 0 dependency evidence](Phase0-Evidence/observed-references.json).

## Readiness

Initial free space on D was 36,600,254,464 bytes (34.09 GiB). Free space after final editor verification was 35,736,625,152 bytes (33.28 GiB).

**Phase 1A passed.** The startup map opened, the Git checkpoint restored, MCP reconnected after restart, and temporary actor operations and editor capture passed. The final project source matched the checkpoint apart from the intentional descriptor change, and the original source passed all 245 hash checks. The successful editor sessions contained no linker, streaming, asset-registry or fatal errors matching the verification scan. Six soft editor references remain unresolved. No critical blocker was found in the Phase 1A checks. No additional spend or plugins.
