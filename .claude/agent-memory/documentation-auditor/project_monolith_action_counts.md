---
name: monolith_action_counts
description: Current verified Monolith action counts per namespace — use to catch stale totals in CLAUDE.md and MEMORY.md
type: project
---

As of 2026-03-19 (v0.9.0 — +69 actions across Blueprint, Material, Niagara, Animation):

| Namespace | Count |
|-----------|-------|
| core | 4 |
| blueprint | 67 |
| material | 47 |
| animation | 74 |
| niagara | 64 |
| editor | 13 |
| config | 6 |
| source | 10 |
| project | 5 |
| **Total** | **290** |

Changes from prior snapshot (220 → 290):
- blueprint: 47 → 67 (+20: batch_execute, bulk ops, search_functions, scaffold_interface, timeline/event/comment nodes, event dispatcher CRUD, promote_pin_to_variable, replicated variables, cast nodes)
- material: 25 → 47 (+22: auto_layout, MI CRUD, material function CRUD, update_custom_hlsl_node, batch_set/recompile, import_texture, expression pin inspection)
- niagara: 47 → 64 (+17: system/emitter summaries, dynamic inputs, event handlers, simulation stages, validate_system, export_system_spec, curve/DI config)
- animation: 62 → 74 (+12: IKRig/Retargeter/Control Rig support, ABP state machine write ops, ABP variables/linked assets)
- source: 11 → 10 (trigger_project_reindex consolidated)

**Why:** Action counts drift frequently. CLAUDE.md and MEMORY.md both embed these numbers. Keeping a verified snapshot here means future audits can check without calling monolith_discover().

**How to apply:** When auditing CLAUDE.md or MEMORY.md, compare stated totals against this table. If numbers diverge, call `monolith_discover()` to get the live count and update this file too.
