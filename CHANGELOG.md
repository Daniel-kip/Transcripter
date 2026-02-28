# TECHCORE HUB — Changelog

All notable changes to TECHCORE HUB are documented here.
Format: `[version] — Date — Summary`

---

## [v6.0] — 2025 — Current Release

### Added
- **Bookmarks system** — `bookmark add <n> <url>`, `bookmark list`, `bookmark go <n>`, `bookmark del <n>` (alias: `bm`). Bookmarks persist to `techcorehub_bookmarks.dat` on disk and reload automatically on each launch.
- **Command history** — `history` shows all commands typed this session (up to 64). Ring buffer wraps when full.
- **AI query deep-linking** — `ai <model> <query>` now routes your query directly into the AI's search URL for models that support it (Perplexity, You.com, Phind, Kagi, Consensus, Elicit, HuggingFace, Replicate, Ollama). For models without deep-link support, the homepage opens and the query is shown on screen for easy copy-paste.
- **Domain-scoped search** — `search <domain.com> <query>` generates a `site:domain.com` Google search automatically.
- **Domain auto-detection** — if `search` is given a dot-containing argument with no spaces, it opens as a URL directly (`search anthropic.com` → visits anthropic.com).
- **10 new search engines**: arXiv, Amazon, eBay, Twitter/X, LinkedIn, Dev.to, and aliases.
- **15 new AI models**: Ideogram, Adobe Firefly, Canva AI, HeyGen, Udio, NotebookLM, Notion AI, Jasper AI, Consensus, Elicit, Kagi, Groq, Together AI, LM Studio, DeepMind.
- **2 new themes**: BLOOD (deep dark red), ICE (pale arctic blue/white). Total now 7 themes.
- **Live clock** in the status header bar (HH:MM:SS updated each redraw).
- **Animated block progress bar** in the routing panel using Unicode █ characters.
- **Categorized `ailist`** — models now grouped by category (chat, search, coding, image, video, audio, research, hub, local, infra) with a QUERY column showing deep-link support.

### Changed
- **`clear` command** now calls `system("cls")` for a true full screen wipe including scrollback buffer. After clearing, the terminal stays at a plain prompt — no logo/header redraw until the next main loop cycle.
- **Logo renamed** from T3CHCORE to TECHCORE HUB throughout all UI elements (title bar, header, prompt, tagline, help screen).
- **Prompt updated** from `root@T3CHCORE` to `root@TECHCOREHUB`.
- **`ai` command** now accepts an optional second argument as a query.
- **`search` command** now handles domain-detection logic before falling through to standard query search.
- **Routing animation panel** upgraded with a block-fill progress bar and subtitle line.

### Fixed
- `clear` previously used `continue` in the main loop which only skipped re-drawing by going back to the top of the while loop — it did not truly clear the screen. Now uses `system("cls")`.

---

## [v5.0] — 2025

### Added
- **`search <query>`** — Google search in default browser with URL percent-encoding.
- **`search @<engine> <query>`** — search engine selection via `@alias` (15 engines: Google, Bing, DuckDuckGo, Brave, Startpage, Yahoo, Yandex, GitHub, Reddit, YouTube, Google Maps, Wikipedia, Stack Overflow, npm, PyPI).
- **`visit <domain>`** — opens any domain or URL in default browser. Auto-prepends `https://` if missing. Alias: `goto`.
- **`ai <model>`** — opens 35+ AI model homepages by name. Unknown names fall back to `https://<n>.ai`.
- **`ailist`** — full table of all known AI models with maker and description.
- **`engines`** — lists all search engine aliases.
- **URL percent-encoding** — all search queries are properly encoded before being sent to the browser.
- **Routing animation panel** — displayed before every browser launch with URL preview.
- **`ShellExecuteA`** fallback for `open` — falls back to `system("start ...")` if ShellExecute fails.

### Changed
- Console title updated to reflect web capabilities.
- `open` command hardened with dual launch strategy.

---

## [v4.1] — Initial Release

### Added
- **Full ANSI RGB color** via Windows Virtual Terminal Processing.
- **7 color themes** (5 at launch: MATRIX, CRIMSON, CYAN, VOID, AMBER).
- **ASCII logo** (T3CHCORE block art) with animated per-line draw.
- **Matrix rain animation** on boot and between prompts.
- **Status header** showing current working directory.
- **Filesystem commands**: `ls` (with size display), `cd`, `pwd`, `mkdir`, `rm`, `rmdir`, `cat`, `cp`, `mv`. Alias: `dir` for `ls`.
- **Process commands**: `open`/`launch`, `close`/`kill`, `ps`/`procs`.
- **System info**: `sys`/`sysinfo` — hostname, user, OS version, CPU brand (via `__get_cpuid`), core count, RAM.
- **`settings`/`config`** panel for live theme switching.
- **`help`** command with categorized command reference.
- **`exit`/`quit`** with animated shutdown sequence.
- **Console resize** on launch to 150×45 columns.
- **GCC-compatible build** — uses `__get_cpuid` instead of MSVC `__cpuid`, removes MSVC-only pragmas.
- **`BUILD.bat`** compilation helper script.
