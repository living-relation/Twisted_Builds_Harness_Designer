# Agent guide for Twisted Builds Harness Designer

Desktop app (C++20, Qt 6, CMake) for drawing wiring harnesses: schematic, layout, wire lengths, BOM, `.tbh` files.
This is the one agent instruction file; `CLAUDE.md` is a one-line pointer to it (`DECISIONS.md` D-2026-12-23-state-setup).

## Read first, before starting work or asking
Read in order: (1) this guide, (2) `DECISIONS.md`, then `docs/PROJECT_PLAN.md` (the spec), (3) live state in this repo:
`STATE.md` at the repo root, this branch's `STATE-<slug>.md` (on `claude/integration`: `STATE-claude-integration.md`),
`BACKLOG.md` and `archives/`, (4) the notes in the memory store (pointer below). If a rule or note already answers a
question, act on it and cite it.
No HANDOFF or handoffs/ files; STATE-<slug>.md is the handoff.

Project memory: <Projects>\_claude\Claude Projects\Working Memory\memory\twisted-builds-harness-designer\INDEX.md

## Where things are (role table)
"Read when" tells an agent when it needs that file, so it reads the right one instead of every file.
| Role | Location | Read when |
|---|---|---|
| Router | `AGENTS.md` | every session, first |
| Decisions (why) | `DECISIONS.md`; earlier ones stay where they were written: `docs/PROJECT_PLAN.md` section 2, `docs/V0.1.1_PLAN.md` "Decisions" | every session (session-start), and before changing behavior |
| Rules (how) | this file ("Project rules", "Branches and merging", "Conventions in the code") and `.claude/rules/` (Cursor copies generated) | before any edit or commit |
| SPEC (done criteria) | `docs/PROJECT_PLAN.md` (milestones: section 12), `docs/V0.1.1_PLAN.md`, `docs/file-format.md` (the file schema) | before calling a feature done |
| Data (values) | `resources/default-library/library.json` (seed library, approximate, never authoritative); registry `.claude/sot.json` | before using or changing a value |
| Feature map | `docs/FEATURE_MAP.md` (what each finished feature does and where its code lives) | before changing a feature or looking for its code; keep it current in the same pull request |
| Live state | `STATE.md` (trunk), `STATE-<slug>.md` (committed on its branch), `archives/` at the repo root | every session; `archives/` only for history |
| Backlog | `BACKLOG.md` at the repo root | picking the next task, or recording an after-merge step |
| Notes | store `twisted-builds-harness-designer/INDEX.md` (preferences, machine facts, gotchas; no status) | before asking the maintainer anything |
| Branch checklist | `TASK.md` at the worktree root, git-ignored | while working the branch |
| Repo profile | `repo-profile.json` (code / docs, the branch mode, the `autopilot` block, and `template_id`; committed; a rerun uses it) | when rerunning state-init |
| Front page | `README.md` (for people, not agents); packaging notes in `packaging/README.md` | when a user-facing feature, command or file changes |

## Project rules

Rules for working in this repository. This is their one home; section 13 of `docs/PROJECT_PLAN.md` points here.

- Read `docs/PROJECT_PLAN.md` first. Do not expand scope beyond the current milestone.
- Plan before coding on each milestone: list the files you will add/change and ask if anything
  is ambiguous. Prefer small, reviewable PRs.
- C++20, Qt 6, CMake. Follow Qt naming conventions. No raw `new`/`delete` outside Qt's parent-child
  ownership; prefer value types and smart pointers in `tbh_core`.
- `tbh_core` may link `Qt6::Core` only. Never include Widgets/Gui headers there.
- No network code, no telemetry, no analytics, no auto-update checks - ever. Build-time downloads
  (CMake FetchContent) are fine; runtime network access is not.
- Every user-visible edit is a `QUndoCommand`. Every calculation has unit tests with
  hand-computed expected values written in comments.
- Never present seeded library data (wire ODs, sleeving sizes) as authoritative.
- Every source file carries `// SPDX-License-Identifier: GPL-3.0-or-later`.
- All user-visible strings use `tr()`.
- Keep `docs/file-format.md` updated whenever the schema changes, and bump `schemaVersion` with a
  migration whenever a change is not backward compatible.
- Run the full test suite before declaring a milestone done. Report what was and was not verified.

## Build and test

```sh
cmake --preset debug -DCMAKE_PREFIX_PATH=/path/to/Qt/6.x/gcc_64
cmake --build --preset debug
ctest --preset debug
```

Release build: same commands with the `release` preset. Tests need `QT_QPA_PLATFORM=offscreen`
(the test presets set it). Optional screenshots for visual checks: set `TBH_SCREENSHOT_DIR` and
run the `screenshots`/`screenshot` test functions in `tests/app`.


## State and close-out checks

```sh
bash .github/state-files-gate.sh HEAD
bash .github/state-fresh.sh origin/main HEAD
sh scripts/fetch-gitleaks.sh && sh scripts/run-gitleaks.sh
```

After a merge: `python <workstation>/skills/git-checker/hooks/pr-closeout-check.py --repo
living-relation/Twisted_Builds_Harness_Designer --pr <n>`; quote its last line (`close-out: ...`) in the report.
State lint: `python <workstation>/scripts/state/state_lint.py --repo .`.

## User preferences

- Inches by default (mm/cm optional, set in Edit > Preferences); integration
  mode (user 2026-12-22: "You merge all when green. Never ask me to merge. Cleanup as needed. Use
  integration mode"), saved in `repo-profile.json`; see "Branches and merging" below.

## Branches and merging

- Every session commits straight to the one shared branch `claude/integration`, from its own clone
  or worktree. No side branches and no second PR. This replaces "a branch per milestone".
- `git pull --ff-only` before you start. If a push is rejected, fetch and merge, then push again;
  never force-push. Push only finished work that builds and passes the tests.
- One batched PR from `claude/integration` into `main` stays open while there is unmerged work (open
  it if there is none). CI still runs only on pull requests and by hand.
- The session that pushed last merges the PR itself, with a merge commit (never squash or rebase),
  once Linux, Windows and macOS have all passed on the current head and the current `main`. Never
  ask the user to merge. A macOS job that GitHub cancelled for lack of a runner has not passed:
  re-run it.
- Right after the merge, bring the branch up to date (`git fetch origin main && git merge
  origin/main`, then push). `claude/integration` is never deleted; other merged branches are.
- **Never push to upstream (owner, 2026-12-23, standing).** This repo is a fork. Never push to the project it was
  forked from, never open a pull request there, never add it as a push remote. Every pull request's base is
  `living-relation/Twisted_Builds_Harness_Designer` `main`: read the base repo back right after opening one. Rule:
  `.claude/rules/fork-no-upstream.md`.
- The batch's live notes are in `STATE-claude-integration.md` at the repo root (`state_manager.py new-branch` makes
  the stub). Each session writes only its own `[NEXT]` line there. The batch's last commit before the merge runs
  `python <workstation>/scripts/state/state_manager.py archive-branch` and, in the same commit, updates `STATE.md`
  (its own `[NEXT]` line, `Updated`, `Last_Verified_SHA`). More work after that: `git mv` the file back, update it,
  archive again. A one-commit batch writes and archives it in that commit.
- Close-out is checked (`.github/pr-closeout-check.py`, check `pr-closeout`): a batch PR needs a `State:` line in its
  body, the archived batch state file, and a `STATE.md` that keeps the state format; a PR that changes code also
  rewrites `STATE.md` (check `state-fresh`). Never add the `no-state-change` label to turn a check green.
- Workflows run on pull requests and by hand only. If a pull request's checks have not started a few minutes after
  a push, start `CI` by hand on `claude/integration` (Actions > CI > Run workflow) and run the state checks above
  locally; a check that never ran has not passed.

## Conventions in the code

- Model entities (Connector, Wire, Splice, LayoutNode, LayoutSegment, BomExtra) are edited only
  through `HarnessModel::insert/update/remove<T>` from undo commands
  (`app/commands/EntityCommands.h`). Compound edits that must keep references valid live in
  `app/commands/EditOps.*` (e.g. removing a connector clears layout node refs and deletes its
  wires). `io::deserializeHarness` rejects dangling references, so every edit must leave a
  loadable harness.
- Lengths are stored in mm; display/parse through `ui/Format.h` (`formatLength`, `parseLength`).
- Calculations live in `tbh_core/calc` and `tbh_core/bom` with hand-calculated tests; the shared
  fixture is `tests/core/SampleHarness.h`.
- Translations: QObject classes use `tr()`. Non-QObject files declare a local
  `class Tr { Q_DECLARE_TR_FUNCTIONS(<context>) };` and call `Tr::tr()` so `lupdate` sees the
  context. After adding plural (`%n`) strings run the `update_translations` target and fill the
  English forms in `translations/twisted-harness-designer_en.ts`.
- Tests that touch QSettings or app data call `QStandardPaths::setTestModeEnabled(true)` and use a
  `tbh-tests` organization name. Tests that create a `MainWindow` must clear
  `Autosave::recoveryDirectory()` first, or a leftover recovery file opens a modal dialog.
- Selection is shared across views via `SelectionModel`; highlight/dim is driven by
  `Highlighter` from it. Scenes never own data.
