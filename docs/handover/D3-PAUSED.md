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
Six retired linked checkouts are listed in `retired-worktrees.txt` in the C:
archive directory. Their branches remain in Git. To recover one, run
`git worktree add <new-directory> <branch>` from the active checkout.
The C: archive's `retired-worktree-targets.zip` holds their local outputs.
The two working checkouts share the Git database under eech_source_code.
Keep that main directory if retaining the local linked checkout.

Recreate a needed tree with `git clone -c core.longpaths=true --no-checkout <repo> <fresh-directory>`
and `git -C <fresh-directory> checkout --detach <sha>`. Verify full HEAD and
clean status. Old target-only folders can still contain logs and binaries.
Use new directories for future builds.

## Recover old evidence

The active run, the November 11 cases and the pre-pause checkpoint stay on disk.
The local checkpoint and D: mirror both have an adjacent
`D3-PRE-PAUSE-20261111.json` with the original live observations. Treat those
observations as historical. Preserve both evidence stores when moving machines.

Each of the following directories holds a private archive of older test runs.

- `D:\EECH-Migration-Evidence\Paused-20261227`
- `d3-evidence\Paused-20261227` under the workspace, covering both d2-evidence and d3-evidence

Keep `historical-runs.zip`, `verified.sha256`, `archived-runs.txt` and `restore.py`
together. A [copy of restore.py](restore.py) is tracked here for recovery.
The ZIP stores each distinct payload by SHA-256 and uses manifest.json
to map original paths and modification times. The inventory lists retired paths.
With Python 3.11 or later in the archive directory, run `python restore.py`
to list runs. Select one listed relative path and use
`python restore.py --output D:\EECH-Recovered "relative/path/from/list"`.
Without a path, --output restores the whole archive. Use an empty destination
and verify the original input manifests before relying on restored evidence.
Treat restored captures as historical. The original directories remain consumed.
The original NTFS file IDs, creation times and permissions cannot be inferred
from a restored copy.

Each store also holds `old-build-outputs.zip` with a SHA-256 in
`old-build-outputs.sha256`. This standard ZIP holds ignored target files from
old source copies. Extract only the required files under a fresh destination.
Paths start at the workspace root on C: and at EECH-Migration-Evidence on D:.
The source inventory is relative to those same roots. Use the hashes in the
original evidence to check any binary before reuse. The two archives and
their private inputs live on this computer. Git holds the instructions and
source history. Keep the archives private when copying them to another host.

The separate November rotor control draft is on
`archive/eech-rotor-review-20261101` at `ddbe9b64e`. It is unbuilt and unreviewed.
Check later environment work before considering reuse. This draft is independent
of the active collision branch. The dedicated EECH-D2-Build WSL distribution was
reimported after clearing Cargo build outputs. Verify the Docker environment and
rebuild any required target on resumption. The old cold build roots are disposable.

## Local archive checksums

Use PowerShell `Get-FileHash -Algorithm SHA256 <path>` before restoring from a relocated store.

- C: `historical-runs.zip`  `43e17ab10e88d055290f35038eeb0ad15b01c8b290c7d2b69ba22db5cc7d8ef7`
- C: `old-build-outputs.zip`  `e6cc0189bdb09f1189bd8674ff4c18565b9723c03d26af539d8755aab33e9206`
- C: `retired-worktree-targets.zip`  `82c5ce29eef4087f19f4e266cb4a80314eab60fcbe52863e841b3b642cadf30d`
- D: `historical-runs.zip`  `83a3a8e0ae13ef9f3f7059662e7ec85f3c2d6f0b76df052e63b7b95cf9f99172`
- D: `old-build-outputs.zip`  `40aab97db76aaafa13cd44d294850f4a4ec94a1cc68bf4cb388c2bd3ba63f442`
