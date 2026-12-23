# This repo is a fork: never push to upstream (owner, 2026-12-23, standing)

Owner's words: "never push to upstream". Upstream is the project this repo was forked from. All work stays in
`living-relation/Twisted_Builds_Harness_Designer`.

- Never push a branch, a tag or a release to upstream, and never open a pull request, an issue or a comment there.
- Never add upstream as a remote that can be pushed to. A read-only remote is added only when the owner asks for an
  upstream sync, and then with its push address disabled (`git remote set-url --push upstream DISABLED`).
- Every pull request's base repo is `living-relation/Twisted_Builds_Harness_Designer` and its base branch is `main`.
  GitHub's web form and some tools default a fork's pull request to upstream: set the base repo by hand, and read it
  back right after opening (`gh api repos/living-relation/Twisted_Builds_Harness_Designer/pulls/<n>` shows
  `base.repo.full_name`). A pull request opened against upstream by mistake is closed at once and the owner is told.
- Pulling upstream changes into this fork is the owner's decision: ask first.
- Workflows here never publish outside this repo. `release.yml` makes a draft release in this repo only.

Enforcer: none in CI (review). The check is the read-back of the base repo after a pull request opens, and
`git remote -v` showing only `origin` (this fork) with a push address.
