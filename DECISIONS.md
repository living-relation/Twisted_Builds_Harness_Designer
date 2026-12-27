# Decisions

Append only. A change is a new entry that names the one it supersedes. Newest at the bottom.

Entry format: `## D-YYYY-MM-DD-<slug>: <title>`, then ID, Status, Context, Decision, Rejected, Supersedes, Reopen if.

Earlier decisions stay where they were written and still bind: `docs/PROJECT_PLAN.md` section 2 ("Decisions already
made") and `docs/V0.1.1_PLAN.md` ("Decisions (user answers, 2026-11-16)" and the dated user requests in its steps).

## D-2026-12-22-integration-mode: one shared branch, agents merge when every check has passed
- **ID:** D-2026-12-22-integration-mode
- **Status:** accepted, 2026-12-22 (owner: "You merge all when green. Never ask me to merge. Cleanup as needed. Use
  integration mode")
- **Context:** several agent sessions work this repo at once; a branch and pull request per change made conflicts and
  left pull requests waiting for the owner.
- **Decision:** every session commits to `claude/integration`; one batched pull request into `main`, merged by the
  session that pushed last, with a merge commit, once Linux, Windows and macOS have passed on the current head and
  the current `main`. The branch is refreshed from `main` after each merge and never deleted. Saved in
  `repo-profile.json`; the steps are in `AGENTS.md` "Branches and merging".
- **Rejected:** a branch per milestone (the earlier rule); squash or rebase merges.
- **Supersedes:** "a branch per milestone" in the old `CLAUDE.md`.
- **Reopen if:** the owner changes the branch mode.

## D-2026-12-23-no-upstream: never push to upstream
- **ID:** D-2026-12-23-no-upstream
- **Status:** accepted, 2026-12-23 (owner: "That's fine as you as long as you never push to upstream")
- **Context:** this repo is a fork, and tools often default a fork's pull request to the project it came from.
- **Decision:** no push, pull request, issue or comment ever goes to upstream. Every pull request's base is this
  repo's `main`. Pulling from upstream is the owner's call. Rule: `.claude/rules/fork-no-upstream.md`.
- **Rejected:** none.
- **Supersedes:** none.
- **Reopen if:** the owner asks for a change to go upstream.

## D-2026-12-23-state-setup: workstation-core layout added, existing rules kept
- **ID:** D-2026-12-23-state-setup
- **Status:** accepted, 2026-12-23 (owner answered question H3 with a: "Add them"; the card said the new files keep
  the repo's existing rules and the app does not change)
- **Context:** the repo was on integration mode with no state file, agent guide or decisions file, so the
  workstation-core close-out check reported missing marks on its pull requests.
- **Decision:** the workstation-core Full layout, fitted to what the repo already had:
  - `AGENTS.md` is the agent guide. Every rule of the old `CLAUDE.md` moved into it word for word; its "Status"
    section is now "What is built", and its "Still open" line moved to `BACKLOG.md`.
  - `CLAUDE.md` stays as one line, `@AGENTS.md`, so Claude Code keeps loading the guide by itself. Agent's pick,
    following the owner's answer to the same question in his other repo (st185-link-ecu-config, B2 a, 2026-11-20).
    Session-start, state-init and repo-cleanup leave that file alone. The template's `no-claude-md` check is
    therefore not installed.
  - The spec is `docs/PROJECT_PLAN.md` (with `docs/V0.1.1_PLAN.md` and `docs/file-format.md`); no second spec file.
  - Live state: `STATE.md`, `STATE-claude-integration.md` per batch, `BACKLOG.md`, `archives/`.
  - Checks on pull requests: `state-files-gate`, `state-fresh`, `pr-closeout`, `secret-scan`. The secret scan does
    not run on pushes to `main` here, because this repo's workflows run on pull requests and by hand only.
  - The template copies (`.github/state-files-gate.sh`, `.github/state-fresh.sh`, `.github/pr-closeout-check.py`,
    their workflows, `scripts/fetch-gitleaks.sh`, `scripts/run-gitleaks.sh`, `.gitleaks.toml`) are kept as shipped
    so a later template refresh can replace them. They are tooling, not app source, and carry no SPDX line.
  - Not installed: the local git hook pack and the optional base-branch watcher (both need the owner's yes).
- **Rejected:** deleting `CLAUDE.md` (Claude Code would stop loading the rules by itself); a new `SPEC.md` beside the
  project plan (two files for one role).
- **Supersedes:** none.
- **Reopen if:** the owner wants `CLAUDE.md` gone, or the template layout changes.

## D-2026-12-23-mac-check-intel: the pull-request Mac build runs on GitHub's Intel Mac machine
- **ID:** D-2026-12-23-mac-check-intel
- **Status:** accepted, 2026-12-23 (agent's pick on the project coordinator's suggestion; easy to change back; the
  owner was told in the thread report and can reverse it)
- **Context:** on 2026-12-23 GitHub cancelled the macOS job of `ci.yml` 7 times out of 10 after 15 minutes with "The
  job was not acquired by Runner of type hosted" and a notice about macOS arm64 capacity, while its status page
  showed no incident. The `macos-15` label is not retired (retirement starts 2027-08, actions/runner-images issue
  15456); the Apple-chip machines were just not free. Each cancel held a merge for an hour or more.
- **Decision:** the macOS job of `ci.yml` runs on `macos-15-intel` (a free standard machine for public repos; same
  macOS 15 image family and Xcode, Intel processor). The Mac build and tests still have to pass before a merge.
  `release.yml` stays on `macos-15` and still builds the universal (Apple chip + Intel) dmg.
- **Rejected:** retrying only (four more cancels after the first pass of the day); `macos-26` (same short Apple-chip
  pool, and a newer Xcode that Qt 6.8.3 was not checked against); dropping the Mac check or a paid larger machine
  (owner's call, not asked).
- **Supersedes:** none.
- **Reopen if:** GitHub's Apple-chip machines are reliable again (move back, so pull requests test on the chip most
  Macs have), the Intel build fails where the Apple-chip one passed, or GitHub retires the Intel image (2027-08).

## D-2026-12-27-feature-map: the feature map moves out of the agent guide
- **ID:** D-2026-12-27-feature-map
- **Status:** accepted, 2026-12-27 (agent's pick in the clean-up the owner asked for; easy to change back)
- **Context:** `AGENTS.md` is loaded in full in every session and was over the 16,000-character limit. More than half
  of it was the "What is built" list, which is only needed when a feature is changed. The project rules were also
  written twice, word for word, in `AGENTS.md` and in section 13 of `docs/PROJECT_PLAN.md`.
- **Decision:** the list is now `docs/FEATURE_MAP.md`, moved word for word (two outdated lines on the v0.1.1 release
  corrected or dropped). `AGENTS.md` names it in the role table. The project rules live only in `AGENTS.md`; section
  13 of the plan points there. No rule was changed or dropped.
- **Tests:** `.github/pr-closeout-check.py` (its rule-once and rule-length marks, on every pull request).
- **Rejected:** shortening the list (it would lose where the code lives).
- **Supersedes:** "its 'Status' section is now 'What is built'" in D-2026-12-23-state-setup (same text, new home).
- **Reopen if:** agents keep missing the map because it is not loaded by itself.
