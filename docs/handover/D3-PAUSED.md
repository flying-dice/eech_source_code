# EECH migration paused on 27 December 2026

Resume D3 on EEDCS-49, epic EEDCS-21, [draft PR 109](https://github.com/flying-dice/eech_source_code/pull/109).
The last tested source is `8ec943fd53e32567b70756348045369500facb38` on
`codex/d3-object-tree-collision`. The pause commit adds documentation only.
The last recorded integration commit was `84775522f9eb9c7182ff89f75387115b9e3883fd`.

## Recover the workspace

1. On the original host open `d3-evidence/collision-characterization-20261029` under
   `C:\Users\starscream\Documents\ChatGPT\Enemy Engaged DCS`. The sibling
   `eech_source_code` checkout is on the older ground-contact branch.
   Check `git status -sb -uall`, `git rev-parse HEAD` and the remote branch before writing.
   For a fresh Windows checkout use `git clone -c core.longpaths=true --branch codex/d3-object-tree-collision https://github.com/flying-dice/eech_source_code.git`.
2. Read the local `d3-evidence/D3-CURRENT.json` and `D3-REQUIREMENTS.json`.
   R: was unavailable at pause. If free, map it with
   `subst R: "C:\Users\starscream\Documents\ChatGPT\Enemy Engaged DCS"`.
   D:\EECH-Migration-Evidence contains the large native inputs and results.
   Check the checkpoint identity against Git and the actual receipts. The November
   checkpoint describes a running job and predates this pause. Its process IDs are historical.
3. Read AGENT.md, docs/governance/EXECUTION.md, docs/handover/ACTIVE-EXTRACTION.json,
   the first CURRENT in STATUS.md, D3-PROCESS-LEARNINGS-20261103.md in the evidence folder,
   and the live [M5 goal](https://flying-dice.atlassian.net/wiki/spaces/SD/pages/11534337)
   and [ledger](https://flying-dice.atlassian.net/wiki/spaces/SD/pages/14548994).
   Check Jira and PR feedback. Reconcile the card and runtime evidence at the next
   sole-author checkpoint.

## First decision on resumption

The same reviewer closed the Python parity P2 at source (02e743) and reviewed the
conditional launch (987c). See independent-zero-step-parity-8ec-source-20261111.json
and independent-zero-step-8ec-materialized-launch-20261111.json in d3-evidence.
The healthy case passed 1,500 frames with native exit 0. See
zero-step-8ec-healthy-complete-Root-summary-20261111.json. The compiled runtime
was `2fcf69f9b8972b4353687dc2ca1eaaac780836f3`.

**B was interrupted.** At pause the original processes were absent. Under
D:\EECH-Migration-Evidence, zero-step-capture-8ec-20261111-runs/02-zero_step
had events through tick 56100 and an empty capture.txt. Both the controller and
supervisor completion receipts were absent. Exit unknown. Keep the original
roots sealed. The terminal binder needs genuine completion receipts.

Inspect the retained zero-step materialization, controller and supervision logs
and the two original process records. Establish a fresh-root recovery plan with
the same independent reviewer before another native attempt. Reuse verified
healthy evidence where its contract allows. Require actual waits, full EOF,
all five configs, 1179 inputs, 97+10 payload checks and review of the actual
pair before claiming the natural moving weapon prerequisite.

GenericNative1 still blocks cutover. The preparation limit of two is reached.
Use the card's progress guard. The next production change is hosted raw
TREE/FOREST/CLOUD removal after its gates clear. Preserve all ten requirements,
D1/D2 proofs, accepted baselines, seed, timing, inputs and tolerances. Read
D3-ACCEPTED-SCOPE-INDEX-20261106.json for prior scope. Whole D3 still needs
current 40 checks, eight full comparisons, four final input checks, CI, review
and normal acceptance. Keep D4, D5 and TypeScript paused.

## Local storage

Raw evidence and retail data stay outside Git. Back up the evidence directories
separately when moving hosts. Use the repository regression runbook and the
EECH regression skill to verify retail inputs before execution. The dedicated
EECH-D2-Build WSL environment uses Docker volumes. Rebuild cold Cargo targets
as needed with one cache owner, one author and one independent reviewer.

The adjacent snapshot inventory maps disposable source folders to Git commits.
Recreate a needed tree with `git clone -c core.longpaths=true --no-checkout <repo> <fresh-directory>`
and `git -C <fresh-directory> checkout --detach <sha>`. Verify full HEAD and
clean status. Old target-only folders can still contain logs and binaries.
Use new directories for future builds.
