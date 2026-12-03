# SQLite Database Plugin for Open Salamander

A high-performance SQLite database viewer plugin for **Altap Salamander / Open Salamander**.

Current version: **1.1** (release tag `v1.1`). The `FileVersion` of `sqlite.spl` is set in `src\versinfo.rh2` and must match the release tag. Releases `v0.1` and `v0.2` already carried the file version 1.0, so the numbering continues with 1.1 to keep the version order in the plugin catalog.

## Authors & Credits
- **Authors**: Open Salamander Authors, Red Salamander Authors, Ondřej Kotas ([KRtkovo-eu-AI/salamander](https://github.com/KRtkovo-eu-AI/salamander))
- **Dark Mode implementation**: Based on the Dark Mode host policy from [KRtkovo-eu-AI/salamander](https://github.com/KRtkovo-eu-AI/salamander) fork by Ondřej Kotas
- **Ported to Open Salamander framework by**: fila73

## Features

- **File Viewer (`F3` / Quick View)**:
  - Automatic detection of SQLite format 3 databases (`"SQLite format 3\000"` header check).
  - Associated file extensions: `.db`, `.sqlite`, `.sqlite3`, `.db3`, `.s3db`, `.sl3`, `.sqlite2`.
- **Interactive Data Grid View**:
  - Virtual ListView (`LVS_OWNERDATA`) with double buffering, grid lines, and full row selection.
  - Paged table reading with fast pagination (`<< First`, `< Prev`, `Next >`, `Last >>`).
  - Configurable page size (50, 100, 200, 500, 1000, All).
  - Live in-table search and filtering.
  - Column sorting (click column headers to sort ASC/DESC).
  - Clean rendering of `NULL` values (`[NULL]` in dimmed italic) and BLOB values (`<BLOB X B>`).
  - Correct text vs numeric alignment.
- **Schema & DDL Inspection**:
  - Full table and index DDL (`CREATE TABLE ...`, `CREATE INDEX ...`) in syntax viewer.
  - Column details list: name, declared type, not-null constraints, default values, primary keys.
  - Foreign key relations and index listings.
- **SQL Query Editor**:
  - Execute arbitrary `SELECT` queries with safety guards and row caps.
  - Results displayed in high-speed virtual grid with execution time reporting (ms).
- **Clipboard & Data Export**:
  - Copy cell, row, or all rows to clipboard (formatted as Text, CSV, or TSV).
  - Export entire table to standard CSV file (with UTF-8 BOM).
- **Dark Mode Support**:
  - Compatible with Dark Mode in the [KRtkovo-eu-AI/salamander](https://github.com/KRtkovo-eu-AI/salamander) fork (`PluginDarkMode` / WinLib theme engine).
- **Localization**:
  - English (`english.slg`) and Czech (`czech.slg`).
- **Help**:
  - Built-in user guide (`sqlite.chm`) in English and Czech: **F1** in the viewer, **Help | Contents**, the Help button of the configuration dialog, the **Help** item of the plugin menu and F1 on the plugin menu items.
- **Plugin menu**: **Plugins | SQLite Viewer | Open SQLite Database...** opens a database file in a new viewer window; **Help** opens the user guide.

## Building

### MSVC (MSBuild)
Requires Visual Studio 2022+ (C++ desktop workload) and the Open Salamander plugin SDK. The workspace layout is `salamander\plugins\salamander-sqlite-plugin` (this repo) and the SDK in `salamander\samandarin\src\plugins\shared`; the SDK is found automatically, or pass `/p:SalamanderSdkDir=<path to the dir containing plugins\shared>`.

```cmd
MSBuild src\vcxproj\sqlite.vcxproj /p:Configuration=Release /p:Platform=x64
MSBuild src\vcxproj\lang_sqlite.vcxproj /p:Configuration=Release /p:Platform=x64
MSBuild src\vcxproj\lang_sqlite_cs.vcxproj /p:Configuration=Release /p:Platform=x64
```

Outputs in `build\Release_x64\`:
- `sqlite.spl` - Plugin DLL (x64, static CRT)
- `lang\english.slg` - English language module
- `lang\czech.slg` - Czech language module

Use `/p:Configuration=Debug` for a debug build (`build\Debug_x64\`). The projects can also be opened in Visual Studio.

### Building help
The help sources are in `src\help\english` and `src\help\czech` (HTML Help Workshop projects `sqlite.hhp`). Install HTML Help Workshop (`hhc.exe`, searched in `%LOCALAPPDATA%\Programs\HTML Help Workshop` and `C:\Program Files (x86)\HTML Help Workshop`) and run:

```cmd
src\help\compile.bat
```

The script compiles both languages and writes `build\Release_x64\help\english\sqlite.chm` and `build\Release_x64\help\czech\sqlite.chm`. The `.chm` files are build output and are not committed. Note that `hhc.exe` itself returns exit code 1 on success.

The plugin locates and opens the help itself (`src\help.cpp`, `HtmlHelpW` from `hhctrl.ocx`), not through the host's `OpenHtmlHelp`. The language is taken from the language module the plugin loaded (`czech.slg` gives `czech`, anything else `english`), and the first existing file of this list is opened:

1. `<plugin folder>\help\<language>\sqlite.chm`
2. `<plugin folder>\help\english\sqlite.chm`
3. `<host folder>\help\<language>\sqlite.chm`
4. `<host folder>\help\english\sqlite.chm`

If none exists, the plugin shows a message with the folder where the file is expected (item 1).

### Release package layout

The release zip contains the folder `sqlite` (the build output `build\Release_x64\` after `src\help\compile.bat`, without `obj` and the `.lib`/`.exp`/`.pdb` files):

```
sqlite\sqlite.spl
sqlite\lang\english.slg, sqlite\lang\czech.slg
sqlite\help\english\sqlite.chm, sqlite\help\czech\sqlite.chm
```

## Installation

1. Copy the folder `sqlite` (`sqlite.spl`, `lang\english.slg`, `lang\czech.slg`, `help\english\sqlite.chm`, `help\czech\sqlite.chm`) into the `plugins` folder of Open Salamander, so that the plugin is `plugins\sqlite\sqlite.spl`.
2. Start Open Salamander, go to **Plugins -> Plugins Manager -> Add...** and select `sqlite.spl`.
3. The help stays in `plugins\sqlite\help\<language>\`; nothing has to be copied into the host's own `help` folder (see the help lookup above).
4. Press `F3` on any `.db` or `.sqlite` file to view it!
