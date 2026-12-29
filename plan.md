# NetShield2 3.1.3 Plan: Default "Unidentified" Setting -> Ask + Version Bump

## Environment constraints (apply to all work)
- Work locally in the project directory only. No git push/tags/commits, no `.deb` builds.
- Do NOT modify `README.md` or `ProjectOverview.md`.
- Avoid creating new test suites; only update existing tests that encode the old default.

## Background / decisions already made (do not re-investigate)
- The setting the user calls "Unidentified" is stored under the policy key `unattributed`.
  Valid values are the strings `"allow"`, `"block"`, `"ask"` (validated in `Shared/NSPolicy.m`).
- The single source of truth for the default value is `+ (NSDictionary *)defaultDocument` in
  `Shared/NSPolicy.m` (around line 58). It currently contains `@"unattributed" : @"allow"`.
  Fresh installs AND settings-reset flows both derive from this document, so changing this one
  line covers both requirements in the task.
- `defaultDocument` already sets `@"filterSockets" : @YES`, so the "Ask" unidentified mode
  (which requires filter activation) is safe as a fresh-install default — no migration code needed.
- No other file defines the default. All other occurrences of `unattributed` in the codebase either
  read the current value for UI display (`NSDashboard+Table.m`), write it when the user picks an
  option (`NSPermissionQueue.m` / `NSPolicy.m`), or explicitly set a non-default value in tests.

## Steps (order may be adjusted for efficiency; all are required)

### Step 1 — Change the default: `Shared/NSPolicy.m`
In `+ (NSDictionary *)defaultDocument`, change:
```objc
@"unattributed" : @"allow",
```
to:
```objc
@"unattributed" : @"ask",
```

### Step 2 — Update the test assertions that encode the old default: `Tests/RegressionTests.m`
Three assertions compare the default document's `unattributed` value to `@"allow"`; all must become `@"ask"`:
1. Line ~81 (`TestPolicyAndCache`, fresh-install document check):
   `CHECK([first.document[@"unattributed"] isEqual:@"allow"]);` -> `isEqual:@"ask"`
2. Line ~1879 (`TestUnidentifiedExactRules`, asserts the legacy default before overriding it):
   `CHECK([legacy[@"unattributed"] isEqual:@"allow"]);` -> `isEqual:@"ask"`
3. Line ~2327 (reset-behavior test):
   reset assertion `[reset[@"unattributed"] isEqual:@"allow"]` -> `isEqual:@"ask"`

Do NOT change test lines that explicitly SET `unattributed` to `"block"`/`"ask"` (e.g. `HardeningTests.m`,
other RegressionTests spots) — those set values on purpose, independent of the default.

After editing, verify no remaining test assertion expects the default `unattributed` to be `"allow"`:
search `Tests/` for `unattributed` and eyeball each hit (most should be explicit sets, not default checks).

### Step 3 — Bump version: `control`
Change line 3 from `Version: 3.1.2` to `Version: 3.1.3`. Leave every other field untouched.

### Step 4 — Changelog: `changelog.md`
Prepend a new section at the very top, matching the existing format (`# X.Y.Z` heading, `- ` bullets):
```markdown
# 3.1.3

- Connections from unidentified apps now default to Ask: they will prompt you for permission instead of being allowed automatically.

```
(followed by a blank line before the existing `# 3.1.2` section). Keep the wording brief and end-user-friendly;
avoid internal jargon like "unattributed", "policy document", or key names.

### Step 5 — Sync depiction: `depiction.json`
Line ~65 contains the Changelog tab's `DepictionMarkdownView` whose `markdown` string mirrors
`changelog.md` as a JSON-escaped single-line string (it starts with `# 3.1.2\n\n- ...`).
Prepend the identical 3.1.3 section into that string, using the same JSON escaping style
(`\n` for newlines, no literal line breaks), so it reads `# 3.1.3\n\n- Connections from...\n\n# 3.1.2\n\n- ...`.
Do not restructure or reformat the rest of the JSON file; make the smallest possible edit.

### Step 6 — Explicitly do NOT touch
- `README.md`, `ProjectOverview.md` (per user instruction).
- Any remote operations (git push/tags), `.deb` package builds, or on-device testing — the user handles those manually.

## Verification checklist for the executing session
- [ ] `Shared/NSPolicy.m` `defaultDocument` has `@"unattributed" : @"ask"`.
- [ ] `Tests/RegressionTests.m` has no remaining assertion expecting the default `unattributed` to equal `@"allow"` (grep to confirm).
- [ ] `control` shows `Version: 3.1.3` and nothing else changed.
- [ ] `changelog.md` starts with the `# 3.1.3` section, followed by the untouched prior sections.
- [ ] `depiction.json` remains valid JSON (parse check, e.g. `python -m json.tool` or equivalent) and its Changelog tab markdown now begins with the 3.1.3 entry.
- [ ] `README.md` and `ProjectOverview.md` are byte-for-byte unchanged (`git status` should not list them).
- [ ] No other files modified than the five listed above.