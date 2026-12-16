# Security, rights and release controls

**Open decision** — the organizer has supplied no rulebook. Commercial licensing, event eligibility and permission to upload are three separate checks. A positive result for one does not resolve the others. This is an operational checklist, not a legal opinion.

## Protect the original and the machine

| Finding | Control to apply before production |
|---|---|
| Android file-server SecurityToken populated in original Config/DefaultEngine.ini | Never reproduce the value in reports, prompts, logs or commits. The lab value differs. Verify sanitization before any sharing. Disable unused service in a future approved copy. If previously disclosed, arrange rotation with the owner. No evidence of actual leakage. |
| Two same-named projects and a populated Lab | Verify canonical path, descriptor hash, port owner and process ID on every connection. One writer. Quit only sessions created by that run. Avoid committing the entire workspace. |
| Editor MCP accepts local HTTP queries, includes Python, shell, filesystem and asset alteration | Bind only to loopback, check host and origin controls where supported and avoid tunnels. No authentication guarantee inferred. Disable unused listeners in the approved setup. Treat local processes and browser content as possible sources of untrusted requests. |
| Generic call_tool hides many nested operations | Validate resolved toolset, method, arguments and paths. Allow specific reads by default. Treat script execution, file writes, network, deletion, console, source control and installs as sensitive. Audit logs contain safe summaries only. |
| Untrusted assets, scripts or instructions | Parse external text as data. Do not execute downloaded setup scripts, auto-start Python, embedded Blender scripts, unreviewed custom nodes, plugins or binaries. Pin approved versions and inspect dependencies. Import inert formats in isolation. |
| Small free space and untracked project | Keep an independent private backup, test restore and check free space first. Generated caches and working copies are replaceable. Never assume Git LFS pointers alone contain the original data. |

For the network boundary see [Epic's experimental MCP documentation](https://dev.epicgames.com/documentation/unreal-engine/unreal-mcp-in-unreal-editor) and [MCP transport security guidance](https://py.sdk.modelcontextprotocol.io/run/deploy/). Do not terminate the unrelated service on port 8000. Do not commit personal MCP settings, environment files, provider credentials, signatures, crash reports or raw telemetry. Use a per-user secret store if a provider is ever approved. Grant minimal scopes and revoke after use.

## Checkpoint policy

After approval, root version control at a fresh sanitized project. Include the descriptor, reviewed Config, Content including external packages, any Source and reviewed plugin source, generator recipes and build manifests. Exclude Saved, DerivedDataCache, Intermediate, transient binaries, local IDE data, packaged outputs and sensitive inputs. Track binary assets including uasset, umap, FBX, blend and large audio via LFS where appropriate. Commit only reviewed paths after staged content and secret checks. Never upload raw licensed libraries merely because a repository is private.

A release checkpoint consists of source revision, required binary objects, version-pinned import manifests, engine build, cook command, test results, distribution licenses and archive SHA-256. Restore from an independent copy before accepting the checkpoint. Phase 0 created evidence only. No repository or restore point was created by this reporting session.

## Rights review

* [Epic's UE EULA](https://www.unrealengine.com/eula/unreal) and [5.9 summary](https://www.unrealengine.com/news/whats-changing-in-the-unreal-engine-eula-with-5-9) describe the standard game royalty of 5% above the first US$1 million lifetime gross per product, subject to exclusions and other terms. Review distribution notices, engine credits, seat circumstances and any prize treatment for the actual entrant. Do not assume a free submission waives all obligations.
* [Epic's change log](https://www.unrealengine.com/eula-change-log/unreal) describes changes to generative AI restrictions. Check the agreement actually accepted and the [separate content terms](https://www.unrealengine.com/eula/content). Never infer rights to feed third-party art, music, reference photos or confidential project data into a model from an engine license.
* [Blender's license](https://www.blender.org/about/license/) permits commercial art creation. Keep GPL tooling independent of the Unreal runtime. Review distribution of any bundled code separately. Provide only approved baked outputs.
* [Fab](https://www.fab.com/eula) generally permits incorporated use under its Standard License. Check every listing, acquisition tier and source-sharing requirement. Source submission may expose standalone assets. Obtain explicit coverage or substitute original work before submitting.
* CC0 asset files still need event clearance and provenance. For [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) keep creator, source, license link, modification notices and any required notices. Exclude unclear authorship, restricted uses and unauthorized likenesses. Keep attribution visible in credits and the release bundle.
* For models, review code, weights, base training or voice restrictions, input rights, retention, plan at generation, commercial output terms, required notices, geography and exclusivity separately. Block unknowns. No cloned voice without documented consent. See [provider-specific evidence](TOOL-COMPARISON.md).

## Evidence ledger and release rule

Record one row per source and derivative with unique ID, author, owner, URL, download date, version, SHA-256, license proof, transformations, model and plan, permissions, credit line, packaged paths, rule reference, reviewer and status. Default to pending. Distinguish internal testing, approved distribution and rejected.

Before submission, compare cooked packages and all trailer, font, music and UI sources to the ledger. A missing row, missing credit, unapproved generative step, source redistribution conflict or unresolved mandatory disclosure blocks that item. Replace it or cut it. The director approves the final submission separately.
