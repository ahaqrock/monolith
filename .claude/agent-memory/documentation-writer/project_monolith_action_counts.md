---
name: Monolith action counts
description: Current verified action counts per module — use these when writing docs to avoid stale numbers
type: project
---

As of 2026-03-19, Monolith v0.9.0 has **290 total actions** across 9 modules:

| Module | Namespace | Actions |
|--------|-----------|---------|
| MonolithCore | monolith | 4 |
| MonolithBlueprint | blueprint | 67 |
| MonolithMaterial | material | 47 |
| MonolithAnimation | animation | 74 |
| MonolithNiagara | niagara | 64 |
| MonolithEditor | editor | 13 |
| MonolithConfig | config | 6 |
| MonolithIndex | project | 5 |
| MonolithSource | source | 10 |

v0.9.0 added +69 actions (220 → 290): Blueprint +20, Material +22, Niagara +17, Animation +12.
Key additions: IKRig/Retargeter/ControlRig support, Material instance CRUD, Niagara dynamic inputs, ABP state machine writes, bulk operations across all modules.
