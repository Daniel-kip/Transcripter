# TECHCORE HUB — Complete Documentation
### Shadow Terminal v6.0 · Windows Native C · Root Access

---

```
  ████████╗███████╗ ██████╗██╗  ██╗ ██████╗ ██████╗ ██████╗     ██╗  ██╗██╗   ██╗██████╗
     ██║   ██╔════╝██╔════╝██║  ██║██╔════╝██╔═══██╗██╔══██╗    ██║  ██║██║   ██║██╔══██╗
     ██║   █████╗  ██║     ███████║██║     ██║   ██║██████╔╝    ███████║██║   ██║██████╔╝
     ██║   ██╔══╝  ██║     ██╔══██║██║     ██║   ██║██╔══██╗    ██╔══██║██║   ██║██╔══██╗
     ██║   ███████╗╚██████╗██║  ██║╚██████╗╚██████╔╝██║  ██║    ██║  ██║╚██████╔╝██████╔╝
     ╚═╝   ╚══════╝ ╚═════╝╚═╝  ╚═╝ ╚═════╝ ╚═════╝ ╚═╝  ╚═╝    ╚═╝  ╚═╝ ╚═════╝ ╚═════╝
```

---

## Table of Contents

1. [Overview](#1-overview)
2. [Files in this Package](#2-files-in-this-package)
3. [Installation](#3-installation)
4. [First Launch](#4-first-launch)
5. [Command Reference](#5-command-reference)
   - 5.1 [Web Search](#51-web-search)
   - 5.2 [AI Model Launcher](#52-ai-model-launcher)
   - 5.3 [Bookmarks](#53-bookmarks)
   - 5.4 [Filesystem](#54-filesystem)
   - 5.5 [Process Management](#55-process-management)
   - 5.6 [System Information](#56-system-information)
   - 5.7 [Terminal Control](#57-terminal-control)
6. [Search Engines Reference](#6-search-engines-reference)
7. [AI Models Reference](#7-ai-models-reference)
8. [Themes Reference](#8-themes-reference)
9. [Tips & Tricks](#9-tips--tricks)
10. [Troubleshooting](#10-troubleshooting)
11. [Building from Source](#11-building-from-source)
12. [Changelog](#12-changelog)

---

## 1. Overview

**TECHCORE HUB** is a custom Windows terminal built in native C. It runs directly on Windows with no runtime dependencies beyond the standard Windows system libraries. It combines traditional filesystem navigation and process control with a built-in web search engine, an AI model launcher, a bookmark manager, and a visual command history — all rendered with full RGB color themes and animated ASCII art.

**Key capabilities at a glance:**

- Launch any website or AI model directly from the command line
- Search Google, Bing, YouTube, GitHub, Reddit, Stack Overflow, and 25+ other engines
- Open 50+ AI models and platforms instantly by name
- Query AI models that support deep-linking directly from the terminal
- Navigate your filesystem with `ls`, `cd`, `pwd`, `mkdir`, `rm`, `cp`, `mv`, `cat`
- Launch and kill Windows applications and processes by name
- Save and recall bookmarks that persist between sessions
- View command history for the current session
- Switch between 7 color themes live
- Full RGB ANSI color via Windows Virtual Terminal

---

## 2. Files in this Package

| File | Purpose |
|---|---|
| `techcorehub.c` | Full source code — the entire terminal in one C file |
| `BUILD.bat` | Compile the source into `techcorehub.exe` |
| `INSTALL.bat` | One-click installer — detects GCC, compiles, and launches |
| `DOCS.md` | This documentation file |
| `CHANGELOG.md` | Version history and changes |

**Generated at runtime (in the same folder as the .exe):**

| File | Purpose |
|---|---|
| `techcorehub_bookmarks.dat` | Saved bookmarks (plain text, auto-created) |

---

## 3. Installation

### Step 1 — Install GCC (one time only)

You need a C compiler. The easiest option for Windows is **TDM-GCC**:

1. Go to **https://jmeubank.github.io/tdm-gcc/**
2. Click **"Download tdm64-gcc"**
3. Run the installer — click **Create**, keep all defaults, click **Install**
4. GCC is now on your PATH. No reboot needed, but open a fresh terminal window.

To verify:
```
gcc --version
```
You should see something like: `gcc (tdm64-...) 13.x.x`

> **Alternative:** If you use MSYS2, run `pacman -S mingw-w64-x86_64-gcc` in the UCRT64 shell and add `C:\msys64\ucrt64\bin` to your system PATH.

---

### Step 2 — Build

Put all files in the same folder, then either:

- **Double-click `INSTALL.bat`** — detects GCC, compiles, and launches automatically
- **Double-click `BUILD.bat`** — compiles only, then launches

Or manually in a command prompt:
```
gcc techcorehub.c -o techcorehub.exe -lpsapi -lshell32 -O2 -Wno-deprecated-declarations -Wno-unknown-pragmas
```

---

### Step 3 — Run

Double-click `techcorehub.exe`. You only need to build once — after that, just run the `.exe` directly.

**Optional — Pin to taskbar:**
Right-click `techcorehub.exe` → **Pin to taskbar**

**Optional — Best visual experience:**
Install **Windows Terminal** from the Microsoft Store (free). Set it as your default terminal in Settings → Default terminal application → Windows Terminal. Use a font like **JetBrains Mono** or **Cascadia Code** for perfect box-drawing characters.

---

## 4. First Launch

On launch you will see:

1. **Matrix rain animation** — a scrolling rain of characters
2. **TECHCORE HUB ASCII logo** — the name in block characters
3. **Boot message** — confirming all cores are online
4. **Main interface** — logo + status header + rain strip + prompt

The prompt shows your current working directory:
```
  ┌─[root@TECHCOREHUB:C:\Users\You]
  └──>
```

Type `help` to see all commands. Type `ailist` to browse all 50+ AI models. Type `engines` to see all search engine shortcuts.

---

## 5. Command Reference

### 5.1 Web Search

#### `search <query>`
Searches Google (default) and opens results in your default browser.

```
search how to exit vim
search best mechanical keyboards 2025
search windows 11 registry tweaks
```

#### `search @<engine> <query>`
Searches on a specific engine using an `@alias`.

```
search @bing nvidia rtx 5090 review
search @youtube lofi hip hop playlist
search @github react component library
search @reddit best linux distro 2025
search @stackoverflow segmentation fault in C
search @wiki Alan Turing
search @pypi pandas
search @npm lodash
search @arxiv transformer attention mechanism
search @amazon mechanical keyboard
```

See [Section 6](#6-search-engines-reference) for all available engine aliases.

#### `search <domain.com> <query>`
Searches within a specific website using Google's `site:` operator.

```
search github.com C terminal emulator
search stackoverflow.com reverse a linked list
search reddit.com mechanical keyboards
```

#### `search <domain.com>`
If your search argument looks like a domain (contains a dot, no spaces), it opens that domain directly.

```
search anthropic.com
search github.com
```

#### `engines`
Lists all available search engine `@aliases`.

#### `visit <domain>`
Opens any domain or URL directly in your default browser.

```
visit github.com
visit anthropic.com
visit https://docs.python.org
visit localhost:3000
```

---

### 5.2 AI Model Launcher

#### `ai <model>`
Opens the homepage of an AI model or platform in your default browser. Shows an animated routing panel before launching.

```
ai claude
ai gpt
ai gemini
ai grok
ai mistral
ai perplexity
ai midjourney
ai suno
ai cursor
ai ollama
```

#### `ai <model> <query>`
For AI models that support deep-link queries (Perplexity, You.com, Phind, Kagi, HuggingFace, Replicate, Ollama, Consensus, Elicit), this opens the model directly to your search query.

```
ai perplexity how does TCP/IP work
ai phind React useEffect cleanup
ai ollama llama3.2
ai huggingface stable diffusion
ai consensus does coffee improve cognition
```

For models that don't support deep-linking (Claude, ChatGPT, Gemini, etc.), the terminal opens the homepage and displays your query text so you can paste it in.

#### `ailist`
Shows a full categorized table of all 50+ known AI models with their maker, description, and whether they support query deep-linking.

Categories shown:
- **chat** — Claude, ChatGPT, Gemini, Grok, Mistral, Meta AI, Pi, Poe, Character.AI
- **reasoning** — ChatGPT o3
- **search** — Perplexity, You.com, Phind, Kagi, Consensus, Elicit
- **coding** — Cursor, GitHub Copilot, Codeium, Replit
- **image** — Midjourney, DALL-E, Ideogram, Stability AI, Adobe Firefly, Canva
- **video** — Sora, Runway, HeyGen
- **audio** — ElevenLabs, Suno, Udio
- **research** — NotebookLM, Notion AI
- **writing** — Jasper AI
- **hub** — HuggingFace, Replicate
- **local** — Ollama, LM Studio
- **infra** — Groq, Together AI
- **multi** — Poe

---

### 5.3 Bookmarks

Bookmarks are saved to `techcorehub_bookmarks.dat` in the same folder as the `.exe` and persist between sessions.

#### `bookmark list` or `bm list`
Shows all saved bookmarks.

```
bookmark list
bm list
```

#### `bookmark add <name> <url>`
Saves a new bookmark. The name cannot contain spaces. The URL can be anything.

```
bookmark add github https://github.com
bookmark add myproject https://github.com/me/project
bookmark add docs https://docs.python.org/3
bm add claude https://claude.ai
```

#### `bookmark go <name>`
Opens a saved bookmark in your default browser.

```
bookmark go github
bm go docs
```

#### `bookmark del <name>`
Deletes a saved bookmark.

```
bookmark del github
bm del docs
```

---

### 5.4 Filesystem

All filesystem commands operate on the real Windows filesystem. The current working directory is shown in the header and in the prompt.

#### `ls [path]`
Lists the contents of the current directory or a specified path. Directories are shown in the prompt color; files show their size.

```
ls
ls C:\Users
ls Documents
ls "C:\Program Files"
```

Alias: `dir`

#### `cd <path>`
Changes the current working directory. Supports absolute and relative paths.

```
cd Documents
cd C:\Users\Username\Desktop
cd ..
cd ..\..
```

#### `pwd`
Prints the full path of the current working directory.

#### `mkdir <name>`
Creates a new directory.

```
mkdir projects
mkdir "My Folder"
```

#### `rm <file>`
Deletes a file permanently (no recycle bin).

```
rm notes.txt
rm "old file.txt"
```

#### `rmdir <directory>`
Removes an empty directory. The directory must be empty.

```
rmdir oldfolder
```

#### `cat <file>`
Prints the contents of a text file to the terminal. Press any key to return after reading.

```
cat README.txt
cat config.ini
```

#### `cp <source> <destination>`
Copies a file.

```
cp notes.txt notes_backup.txt
cp C:\file.txt D:\backup\file.txt
```

#### `mv <source> <destination>`
Moves or renames a file.

```
mv old_name.txt new_name.txt
mv file.txt C:\backup\file.txt
```

---

### 5.5 Process Management

#### `open <app>` / `launch <app>`
Launches an application using Windows `ShellExecute`. This works for:
- Applications on your PATH (e.g., `notepad`, `chrome`, `code`, `spotify`)
- Full paths to `.exe` files
- Documents (opens with associated application)
- URLs (opens in browser)

```
open notepad
open chrome
open spotify
open "C:\Program Files\VLC\vlc.exe"
launch code
launch winamp
```

#### `close <name>` / `kill <name>`
Terminates a running process by its executable name. The `.exe` extension is optional. If multiple instances are running, all are killed.

```
close notepad
kill chrome
close notepad.exe
kill spotify.exe
```

#### `ps` / `procs`
Lists all currently running processes with their PID and thread count. Press any key to return after viewing.

---

### 5.6 System Information

#### `sys` / `sysinfo`
Displays a summary of your system hardware and OS:

- Hostname and logged-in user
- Windows version and build number
- CPU model name (from CPUID)
- Number of CPU cores
- Total and available RAM in MB

---

### 5.7 Terminal Control

#### `history`
Shows the command history for the current session (up to 64 commands).

#### `settings` / `config`
Opens the settings panel where you can switch color themes. At the `config>` prompt, type `theme 1` through `theme 7` to switch. Type `back` to return.

```
settings
config
```

Inside settings:
```
theme 1    → MATRIX (green)
theme 2    → CRIMSON (pink/red)
theme 3    → CYAN (blue/cyan)
theme 4    → VOID (purple/white)
theme 5    → AMBER (orange/yellow)
theme 6    → BLOOD (deep red)
theme 7    → ICE (pale blue/white)
back       → return to main terminal
```

#### `clear`
Clears the entire screen including scrollback history (equivalent to `cls`). After clearing, you are left at a plain prompt. Typing any command continues normally. Typing `clear` again clears again. The full interface (logo + header) returns on the next main-loop cycle.

#### `help`
Displays the complete command reference table categorized by function.

#### `exit` / `quit`
Plays an exit animation and closes the terminal.

---

## 6. Search Engines Reference

Use these aliases with `search @<alias> <query>`:

| Alias | Engine | Best for |
|---|---|---|
| `google` | Google | General search (default) |
| `bing` | Bing | Microsoft ecosystem |
| `ddg` | DuckDuckGo | Privacy-focused search |
| `brave` | Brave Search | Independent index |
| `startpage` | Startpage | Anonymous Google results |
| `yahoo` | Yahoo | General |
| `yandex` | Yandex | Russian / European results |
| `github` | GitHub | Code, repos, issues |
| `reddit` | Reddit | Community discussions |
| `youtube` | YouTube | Videos |
| `maps` | Google Maps | Locations, directions |
| `wiki` | Wikipedia | Encyclopedia |
| `stack` | Stack Overflow | Programming Q&A |
| `npm` | npm | Node.js packages |
| `pypi` | PyPI | Python packages |
| `arxiv` | arXiv | Academic papers (CS, physics, math) |
| `amazon` | Amazon | Products |
| `ebay` | eBay | Marketplace |
| `twitter` | Twitter/X | Social media |
| `linkedin` | LinkedIn | Professional network |
| `devto` | Dev.to | Developer articles |

---

## 7. AI Models Reference

Use `ai <command>` to open. Commands marked **QUERY** support `ai <command> <your question>`.

### Chat & General

| Command | Model | Maker | Query |
|---|---|---|---|
| `ai claude` | Claude | Anthropic | — |
| `ai gpt` | ChatGPT | OpenAI | — |
| `ai o3` | ChatGPT o3 | OpenAI | — |
| `ai gemini` | Gemini | Google | — |
| `ai grok` | Grok | xAI | — |
| `ai mistral` | Le Chat | Mistral | — |
| `ai meta` | Meta AI | Meta | — |
| `ai llama` | Llama | Meta | — |
| `ai pi` | Pi | Inflection | — |
| `ai poe` | Poe | Quora | — |
| `ai character` | Character.AI | C.AI | — |

### AI Search

| Command | Model | Maker | Query |
|---|---|---|---|
| `ai perplexity` | Perplexity AI | Perplexity | **YES** |
| `ai you` | You.com | You.com | **YES** |
| `ai phind` | Phind | Phind | **YES** |
| `ai kagi` | Kagi AI | Kagi | **YES** |
| `ai consensus` | Consensus | Consensus | **YES** |
| `ai elicit` | Elicit | Elicit | **YES** |

### Coding AI

| Command | Model | Maker | Query |
|---|---|---|---|
| `ai cursor` | Cursor | Cursor | — |
| `ai copilot` | GitHub Copilot | GitHub/MS | — |
| `ai codeium` | Codeium | Codeium | — |
| `ai replit` | Replit AI | Replit | — |

### Image AI

| Command | Model | Maker | Query |
|---|---|---|---|
| `ai midjourney` | Midjourney | Midjourney | — |
| `ai dalle` | DALL-E | OpenAI | — |
| `ai ideogram` | Ideogram | Ideogram | — |
| `ai stability` | Stability AI | Stability | — |
| `ai firefly` | Adobe Firefly | Adobe | — |
| `ai canva` | Canva AI | Canva | — |

### Video & Audio AI

| Command | Model | Maker | Query |
|---|---|---|---|
| `ai sora` | Sora | OpenAI | — |
| `ai runway` | Runway | Runway | — |
| `ai heygen` | HeyGen | HeyGen | — |
| `ai elevenlabs` | ElevenLabs | ElevenLabs | — |
| `ai suno` | Suno | Suno | — |
| `ai udio` | Udio | Udio | — |

### Open / Local / Hub

| Command | Model | Maker | Query |
|---|---|---|---|
| `ai huggingface` | HuggingFace | HuggingFace | **YES** |
| `ai replicate` | Replicate | Replicate | **YES** |
| `ai ollama` | Ollama | Ollama | **YES** |
| `ai lmstudio` | LM Studio | LM Studio | — |
| `ai groq` | Groq | Groq | — |
| `ai together` | Together AI | Together | — |
| `ai deepmind` | DeepMind | Google | — |

### Productivity & Research

| Command | Model | Maker | Query |
|---|---|---|---|
| `ai notebooklm` | NotebookLM | Google | — |
| `ai notion` | Notion AI | Notion | — |
| `ai jasper` | Jasper AI | Jasper | — |

> **Tip:** If you type `ai <name>` and the model isn't in the list, TECHCORE HUB will attempt to open `https://<name>.ai` as a fallback.

---

## 8. Themes Reference

Switch themes with `settings` → `theme <number>`.

| # | Name | Primary Color | Best for |
|---|---|---|---|
| 1 | **MATRIX** | Bright green | Classic hacker aesthetic |
| 2 | **CRIMSON** | Pink / hot red | Warm, vibrant look |
| 3 | **CYAN** | Electric blue / cyan | Cold, tech feel |
| 4 | **VOID** | Purple / soft white | Dark, ethereal |
| 5 | **AMBER** | Orange / gold | Retro terminal look |
| 6 | **BLOOD** | Deep red / dark | Dramatic, dark |
| 7 | **ICE** | Pale blue / white | Clean, minimal cold |

All themes use full 24-bit RGB color via ANSI escape codes. Best rendered in **Windows Terminal** with a modern font.

---

## 9. Tips & Tricks

**Search within a site:** Use `search <domain> <query>` to scope results to any website, not just the ones in the engines list.
```
search docs.microsoft.com Windows Terminal settings
search developer.mozilla.org flex grid layout
```

**AI with query shortcut:** For supported models, you can query from one command:
```
ai phind how to center a div in CSS
ai perplexity what is the difference between TCP and UDP
ai ollama mistral:7b
```

**Chained browsing:** Open multiple things in sequence — each opens a new browser tab.
```
ai claude
ai perplexity compare Claude vs GPT
visit anthropic.com
```

**Open apps from anywhere:** The `open` command uses Windows ShellExecute so it searches your PATH. You can open anything you can launch from Run (Win+R).
```
open taskmgr
open calc
open mspaint
open control
open devmgmt.msc
```

**Quick file preview:** Use `cat` to preview config files, READMEs, or scripts without leaving the terminal.

**Bookmarks for daily tools:**
```
bm add work https://company.sharepoint.com
bm add docs https://docs.internal.io
bm add ci https://jenkins.company.com
bm go work
```

**Persistent bookmarks:** The file `techcorehub_bookmarks.dat` is saved next to your `.exe`. Back it up or sync it to keep your bookmarks across reinstalls.

**Clear stays clean:** After `clear`, you remain at a bare prompt. No logo redraw, no header. Just a clean prompt. Type any command normally — it executes, then the full interface returns on the next cycle.

---

## 10. Troubleshooting

### Box-drawing characters look like garbage / symbols broken

Enable UTF-8 in your console:
- Use **Windows Terminal** (best option)
- Or in Command Prompt: right-click title bar → Properties → uncheck "Use legacy console"
- Or run `chcp 65001` before launching

### Colors don't work / everything is white

Enable Virtual Terminal processing:
- Use **Windows Terminal** or a modern console host
- Legacy `cmd.exe` on older Windows may not support ANSI colors
- On Windows 10/11 with Windows Terminal, colors work automatically

### `open <app>` does nothing

- Confirm the app is on your PATH: open a regular CMD and type the app name
- Use the full path: `open "C:\Program Files\App\app.exe"`
- Some apps require elevation — open TECHCORE HUB as Administrator

### `close <name>` says "not found"

- Check the exact process name with `ps` first
- Some system processes require Administrator privileges to terminate
- Try both `chrome` and `chrome.exe`

### BUILD.bat closes instantly with errors

- Run BUILD.bat by right-clicking → **Run as administrator** if in a protected folder
- Or open a Command Prompt, `cd` to your folder, and run `BUILD.bat` manually to see full error output

### `sys` shows wrong Windows version

This is a known quirk of `GetVersionEx` on Windows 8.1+ — it requires an application manifest declaring compatibility to return the real version. The build number shown is always correct.

### Bookmarks not saving

The bookmark file is saved next to `techcorehub.exe`. Make sure the `.exe` is in a folder where you have write permission (not `C:\Program Files`). Your Desktop or Documents folder is ideal.

---

## 11. Building from Source

The entire terminal is a single C file: `techcorehub.c`

### Compile command

```bash
gcc techcorehub.c -o techcorehub.exe -lpsapi -lshell32 -O2 -Wno-deprecated-declarations -Wno-unknown-pragmas
```

### Flags explained

| Flag | Purpose |
|---|---|
| `-lpsapi` | Links the Windows Process Status API (for process listing) |
| `-lshell32` | Links the Windows Shell API (for `ShellExecuteA` URL/app opening) |
| `-O2` | Optimize for speed |
| `-Wno-deprecated-declarations` | Suppresses warning about `GetVersionEx` (intentionally used) |
| `-Wno-unknown-pragmas` | Suppresses MSVC pragma warnings that GCC doesn't understand |

### Dependencies

All dependencies are Windows built-ins — no third-party libraries needed:

| Header | Purpose |
|---|---|
| `windows.h` | Core Win32 API |
| `tlhelp32.h` | Process snapshot API |
| `psapi.h` | Process status API |
| `direct.h` | `_getcwd`, `_chdir`, `_mkdir` |
| `cpuid.h` | CPU brand string via `__get_cpuid` |

### Source structure

| Section | Lines | Purpose |
|---|---|---|
| VT / ANSI setup | ~10 | Enables ANSI color codes in Windows console |
| Themes | ~20 | 7 color theme structs |
| Logo + draw | ~20 | ASCII art + animation |
| Rain + Header | ~40 | Visual elements |
| History | ~30 | 64-entry session command history |
| Bookmarks | ~80 | Persistent bookmark manager |
| URL engine | ~50 | URL encoding + browser launch + animation panel |
| Search engines | ~60 | 25+ engine aliases + search dispatch |
| Visit | ~15 | Domain opener |
| AI models | ~200 | 50+ AI model definitions + query routing |
| Filesystem | ~120 | ls, cd, pwd, mkdir, rm, rmdir, cat, cp, mv |
| Processes | ~80 | open, close, ps |
| Sysinfo | ~30 | CPU/RAM/OS display |
| Settings | ~30 | Theme switcher |
| Help | ~60 | Command reference display |
| Main loop | ~180 | Boot sequence + input dispatch |

---

## 12. Changelog

### v6.0 — Current
- Added **bookmarks** system with persistent storage (`bookmark add / list / go / del`)
- Added **command history** (`history` command, 64-entry session ring buffer)
- Added **`ai <model> <query>`** — direct query routing for models that support deep-link URLs
- Added **`search <domain.com> <query>`** — site-scoped Google search
- Added domain auto-detection in `search` (if arg looks like a domain, visits it directly)
- Added AI categories in `ailist` display (chat, search, coding, image, video, audio, etc.)
- Added 10 new search engines: arXiv, Amazon, eBay, Twitter/X, LinkedIn, Dev.to
- Added 15 new AI models: Ideogram, Adobe Firefly, Canva, HeyGen, Udio, NotebookLM, Notion AI, Jasper, Consensus, Elicit, Kagi, Groq, Together AI, LM Studio, DeepMind
- Added 2 new themes: **BLOOD** (deep red), **ICE** (pale blue)
- Added live clock display in the status header
- Added animated progress bar in the routing panel (block character fill)
- `clear` now calls `system("cls")` for a true full wipe including scrollback; stays at plain prompt

### v5.0
- Added **web search** (`search`) with 15+ engine aliases
- Added **AI model launcher** (`ai`, `ailist`) with 35+ models
- Added **`visit`** domain command
- Added **search engines list** (`engines`)
- Added URL percent-encoding for search queries
- Added routing animation panel with progress bar

### v4.1 — Initial public release
- Core filesystem commands: `ls`, `cd`, `pwd`, `mkdir`, `rm`, `rmdir`, `cat`, `cp`, `mv`
- Process management: `open`, `close`, `ps`
- System info: `sys`
- 5 color themes: MATRIX, CRIMSON, CYAN, VOID, AMBER
- Animated boot sequence with matrix rain
- Windows Virtual Terminal color support
- T3CHCORE ASCII logo (renamed to TECHCORE HUB in v6.0)
