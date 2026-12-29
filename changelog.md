# 3.1.3

- Connections from unidentified apps now default to Ask: they will prompt you for permission instead of being allowed automatically.

# 3.1.2

- Fixed icon / banner / screenshots from not showing on Sileo (was building on a private repo to avoid the action runner hangs from github macOS high demand).

# 3.1.1

- Debloated duplicate screenshots in deb build (deb is now only 3mb instead of 10mb)
- Updated the screenshot within the readme.md to include the new options.

# 3.1.0

- Fixed Firewall setup on iOS 15. The saved Firewall switch can now stay On after reboot, even when the stock-boot fallback setting is unavailable.
- NetShield2 now warns when it cannot verify that fallback. Network access after rebooting without the jailbreak may be unavailable.
- Failed setup or upgrade attempts no longer block a later retry.

# 3.0.7

- Moved Allow third-party traffic directly below Block iOS system telemetry in Firewall settings.
- Block iOS system telemetry is now on by default for new installations and after Reset Settings or Remove Filter & Settings. Other defaults are unchanged, and updating keeps your saved choices.

# 3.0.6

- Added Allow third-party traffic in Firewall. Turn it on to let third-party apps connect without prompts, including apps you previously blocked. Global Rules still take priority.
- Your saved App Rules stay intact and take effect again when you turn the option off. App Rules editing is locked while it is on.
- The option starts off and returns to off after resetting settings. It requires Filter System Sockets.

# 3.0.5

- Tap Global Rules to collapse or expand its rules and Add a Custom Rule option. Your choice is remembered after reopening NetShield2.
- Empty rule sections now keep their titles visible. Clear appears beside a section title only when the section is expanded and has entries.
- Touch and hold System Rules, App Rules, or Recent Activity to copy the entire section, with a brief confirmation.
- Touch and hold a Global Rule to copy its details. Tap it to edit as before.
- Touch and hold a recent connection to open a custom rule with its process, domain or IP, protocol, and the correct incoming or outgoing port. This also works with grouped connections.
- Custom rules opened from network permission prompts now use the domain alone when available, falling back to the IP when needed.
- Centered the app version, iOS version, and package type above Check for Updates.

# 3.0.4

- Added Reddit Link below GitHub Link in Support to open the developer’s Reddit profile.
- Changed the Donate label from blue to green.
- Updated the dashboard footer to show the app version, iOS version, and package type (Rootless, RootHide, or Rootful), and removed the author byline.

# 3.0.3

- System Rules, App Rules, and Recent Activity now remember whether they are expanded or collapsed after you close and reopen NetShield2.
- All collapsible sections start expanded on a clean install and after Reset Settings or Remove Filter & Settings.

# 3.0.2

- Tap System Rules, App Rules, or Recent Activity to collapse or expand each section. Your search and section choices are kept during dashboard refreshes.
- Custom rules opened from permission prompts or a single Recent Activity connection now prefill the local port for incoming connections or the remote port for outgoing connections, leaving the other port blank.
- Touch and hold a connection to copy its details, an App/System rule to create a custom rule for that process, or a Global Rule to edit it.
- Reduced unnecessary switch and scroll updates during dashboard refreshes.

# 3.0.1

- Recognizes more iOS system processes.
- Adds an option to block 20 telemetry processes.
- Keeps system rules visible and restores your saved choices.

# 3.0.0

- Fixed swipe removal in Global Rules so only the selected rule disappears without displaying an incorrect “Default Rule” label.
- Added batch app entry to Global Rules by separating identities with commas (invalid lists add nothing).
- Added crash protection and prevented opening the wrong rule when tapping during rule removal or refresh.
- “Add app by identity” now accepts names with or without a leading period (e.g., `networkd`), deduplicating matching spellings while preserving original spelling and rejecting blank or overly long names.

# 2.8

- Added **Import Rules** below Export with atomic replacement across Global, App, and System rules and reporting for rejected entries.
- Added **Ask Me** mode for unidentified connections (Allow remains default) with direction-aware permission cards/notifications, a **Not Now** queue in *Waiting for Your Decision*, and a 30-second auto-block timeout. Decisions with usable connection details save a cross-app global rule; those without apply once.
- Added IPv4/IPv6 CIDR and numeric port range/list support without interval expansion, unified validation across editors and imports, preserved endpoint `AND` conditions and independent local/remote ports, and distinguished `Any` protocol from `TCP & UDP`.
- Rejected intersecting global rules regardless of Allow/Block action.
- Refined process name sanitization: stripped leading periods in sheets/copied details, required both periods for `.com.` namespace removal, and appended ` (main)` when prefixes before `.com.` (including `Apple.com.` and `.Apple.com.`) contain alphanumeric characters.
- Updated the App picker in Add/Edit Custom Rule to show shortened app names and refresh checkmarks immediately on selection on iOS 16–18 (rebuilding menus on dismissal to mitigate scroll resets).
- Gave the FIREWALL fallback footer a constrained view with stable snapshots, updated update labels/descriptions, and refreshed screenshots/example images.

# 2.7

- Fixed first-time Firewall setup so approving the iOS content filter activates from a single **On** action, complete with setup progress and separated state/health indicators.
- Hardened shared app-group storage (`/var` and `/private/var`), preference write ownership/readbacks, DNS refresh scheduling, reverse-address matching, and provider lifecycle queues/deadlines.
- Added icons to **Check for Updates** and **GitHub Link**, renamed *Support the Developer* to **Donate** (with a coin icon), and shortened the link-opening prompt.
- Locked NetShield2 to portrait on iPhone and iPad, with full-screen mode on iPad.
- Updated Ask Me banners to show the requested domain (or remote IP), refresh when the peer changes, and display `"Long press to Allow or Block"`.
- Expanded Global rules using `UDP & TCP` to cover all protocols delivered by iOS (including non-TCP/UDP and metadata-less traffic), while keeping TCP-only and UDP-only protocol-specific.
- Improved UI clarity and density: hid empty App Rules, System Rules, and *Waiting for Your Decision* sections; showed immediate checkmarks in App/System Rule sheets; moved Domain and IP below Process name in connection details; simplified healthy Firewall status; and shortened custom-rule and Firewall descriptions.
- Improved Recent Activity transport/outcome grouping, byte totals, and cleared-history persistence; moved storage off the main thread; and hardened uninstall/respring cleanup, GitHub package/signature verification, and build provenance.

# 2.6

- **FilterGate Fixed:** Included the guarded stock-boot fallback policy by default across RootHide, rootless, and rootful variants with typed runtime access to `disableDefaultDrop` and persistence checks.
- Fixed export staging using the shared app-group cache.
- Fixed uninstall failing on the first attempt when Firewall was enabled by waiting for shared-state locks to release after filter removal.
- Updated update instructions, labels, and UI.

# 2.5

- Renamed the iOS content filter to **Firewall & Monitor** and renamed *Reset Settings* to **CONFIGURATION**.
- Replaced reset options with **Reset Settings** and **Remove Filter & Settings**, and ensured all settings and filters are removed on uninstallation.
- Added daily-on-launch update checks by default, renamed *Check for Update* to **Check for Updates** (above GitHub Link), and scheduled one automatic respring after successful installs (plus a main-app sandbox exemption to fix in-app resprings and uninstall resprings).
- Enabled independent incoming/outgoing decisions within a single App/System rule row, restricted prompts/notifications to the active direction, and migrated directional blocks so the opposite direction follows the Default Rule.
- Renamed *Block In & Out* to **Block**, sorted App/System Rules alphabetically, placed System Rules before App Rules, and moved Global Rules clearing above saved rules.
- Improved Recent Activity: prevented clearing when enabling the firewall, added a search bar with improved keyboard dismissal/clearing, opened action sheets at half-screen height, and copied only displayed values on tap.
- Hid Clear buttons on empty sections, standardized section titles, and removed duplicate process names in detail popups.
- Named release `.deb` files with the control-file version and jailbreak architecture suffix (`rootful`, `rootless`, or `roothide`).

# 2.4

- Added **Add Custom Rule** (renamed from Global Rule labels) with support for **Allow Outgoing** and **Allow Incoming**, protocol-only rules (applying to all apps, destinations, and ports), and prefilled details from connection menus.
- Enabled searching Recent Activity by connection details and full process identities, and added confirmed **Clear** buttons for Recent Activity and all rule sections.
- Added **Copy to Clipboard** to copy all connection details and full process identities on one line, and displayed unsanitized identities in rule/activity popups and selectors.
- Offered all six direction choices across App Rules, permission prompts, and Recent Activity menus, while allowing identical global-rule conditions in opposing directions and rejecting overlapping ones.
- Refined process display names by stripping the prefix through the first period along with all remaining `com.` and `org.` segments.
- Overhauled popup and rule row styling: increased action-row height, adjusted font sizing and centering, highlighted only selected rows with high-contrast checkmarks/text in light and dark modes, and matched **Add a Global Rule** to the system active-green accent.
- Automated version pulling from the control file in the build script and removed the Notifications section description.

# 2.3

- Added a unified **Add a Global Rule** editor at the top of Global Rules supporting multiple apps, comma-separated domains/IP ranges, remote/local ports, protocol selection (`UDP & TCP` / `UDP` / `TCP`), and validation requiring at least one condition before saving.
- Restyled rule editor selectors with native rounded controls, moved Action to the top, changed the default for new rules to **Allow** (renamed from *Allow In & Out*), and added a shared color-coded action picker across editors and Ask Me prompts.
- Replaced *Use Default Rule* with a red **Remove Rule** action, moved *Edit Rule* below it, capped global rule previews at 5 entries (`...`), and fixed swipe removal so removed apps stay hidden across refreshes and relaunches.
- Reorganized settings and footers: renamed *Advanced Settings* to **Reset Settings**, renamed reset actions to **Reset Settings & Filter**, grouped export/reset options cleanly, and expanded the *Allow network access?* sheet height by default.
- Updated app menus and saved rules to display shortened names while retaining exact iOS identities for filtering.
