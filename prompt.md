# Handoff Prompt — Execute NetShield2 3.1.3 Changes

You are working on NetShield2, an iOS 15+ jailbreak tweak (firewall / network monitor / content filter for roothide, rootless and rootful environments). The project lives in this session's working directory.

## Your task
A previous session completed all investigation and wrote `plan.md` in the project root. Your job is to **review `plan.md` and execute it exactly**, making the code/file changes it describes and running its verification checklist. Do not re-investigate the background — the decisions in `plan.md` are final. If you find a genuine conflict between `plan.md` and the actual file contents, stop and report it rather than improvising.

## Environment constraints (hard rules)
- Work locally in the project directory only.
- NO remote operations: no git push, no tags, no commits unless the user explicitly asks.
- NO local `.deb` package builds; no on-device testing. The user handles those manually and will report issues.
- Do NOT modify `README.md` or `ProjectOverview.md` under any circumstances.
- Do NOT create new test files or test suites. Only update existing test assertions that encode the old default behavior, as specified in `plan.md`.
- If anything in the task becomes ambiguous, stop and ask clarifying questions before proceeding.

## Summary of the change (what `plan.md` details)
1. Change the default value of the "Unidentified" setting from `"allow"` to `"ask"`. Source of truth: `Shared/NSPolicy.m`, method `+ (NSDictionary *)defaultDocument` (~line 58): `@"unattributed" : @"allow"` -> `@"ask"`. This single line covers both fresh installs and settings-reset flows.
2. Update three test assertions in `Tests/RegressionTests.m` (~lines 81, 1879, 2327) that assert the default `unattributed` equals `@"allow"` — they must now expect `@"ask"`. Do not touch test lines that explicitly set a non-default value.
3. Bump `control` line 3: `Version: 3.1.2` -> `Version: 3.1.3`.
4. Prepend a `# 3.1.3` section to the top of `changelog.md` in the existing format, written in simple end-user terms (see `plan.md` for the suggested wording).
5. Sync the same changelog entry into the embedded Changelog markdown string in `depiction.json` (~line 65), preserving the file's existing JSON-escaped single-line style and minimal diff.

## Definition of done
Every item in the `plan.md` "Verification checklist for the executing session" passes. In particular:
- No test assertion remains that expects the default `unattributed` to be `"allow"` (grep `Tests/` to confirm).
- `depiction.json` still parses as valid JSON.
- `git status` shows only the five intended files modified (`Shared/NSPolicy.m`, `Tests/RegressionTests.m`, `control`, `changelog.md`, `depiction.json`) plus the new `plan.md`/`prompt.md` documents; `README.md` and `ProjectOverview.md` unchanged.

When finished, summarize the changes made and paste the results of the verification checklist. Do not push, tag, commit, or build anything.