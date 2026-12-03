# SQLite Plugin pro Open Salamander

Výkonný prohlížeč SQLite databází pro souborového správce **Altap Salamander / Open Salamander**.

Aktuální verze: **1.1** (značka vydání `v1.1`). `FileVersion` souboru `sqlite.spl` se nastavuje v `src\versinfo.rh2` a musí odpovídat značce vydání. Vydání `v0.1` a `v0.2` už měla verzi souboru 1.0, proto číslování pokračuje verzí 1.1, aby pořadí verzí v katalogu pluginů sedělo.

## Autoři a poděkování
- **Autoři**: Open Salamander Authors, Red Salamander Authors, Ondřej Kotas ([KRtkovo-eu-AI/salamander](https://github.com/KRtkovo-eu-AI/salamander))
- **Implementace Dark Mode**: Využívá podporu a host policy tmavého režimu z forku [KRtkovo-eu-AI/salamander](https://github.com/KRtkovo-eu-AI/salamander) od Ondřeje Kotase
- **Port do frameworku Salamander**: fila73

## Funkce a vlastnosti

- **Prohlížeč souborů (`F3` / Rychlý náhled)**:
  - Automatická detekce formátu SQLite 3 podle hlavičky souboru (`"SQLite format 3\000"`).
  - Podpora přípon: `.db`, `.sqlite`, `.sqlite3`, `.db3`, `.s3db`, `.sl3`, `.sqlite2`.
- **Prohlížení dat v tabulkách a pohledech**:
  - Rychlý virtuální seznam (`LVS_OWNERDATA`) s dvojitým bufferingem, mřížkou a výběrem celých řádků.
  - Stránkování dat (`<< První`, `< Předchozí`, `Další >`, `Poslední >>`).
  - Nastavitelná velikost stránky (50, 100, 200, 500, 1000, Vše).
  - Rychlé živé vyhledávání a filtrování řádků v tabulce.
  - Řazení podle sloupců (kliknutím na záhlaví sloupce vzestupně/sestupně).
  - Zřetelné zobrazení hodnot `NULL` (`[NULL]`) a binárních dat BLOB (`<BLOB X B>`).
  - Správné zarovnání textu a čísel.
- **Prohlížeč schématu a DDL**:
  - Zobrazení kompletního SQL DDL pro tabulku a indexy (`CREATE TABLE ...`, `CREATE INDEX ...`).
  - Přehled sloupců: název, datový typ, NOT NULL omezení, výchozí hodnota, primární klíč (PK).
  - Seznam cizích klíčů a indexů.
- **SQL Editor dotazů**:
  - Možnost spouštění libovolných `SELECT` dotazů s bezpečnostním omezením počtu řádků.
  - Výsledky se zobrazují přímo v gridu s měřením doby provádění v milisekundách.
- **Export a schránka**:
  - Kopírování buňky, řádku nebo všech řádků do schránky (jako text, CSV nebo TSV).
  - Export celé tabulky do standardního CSV souboru (s UTF-8 BOM).
- **Podpora tmavého režimu (Dark Mode)**:
  - Plná integrace s tmavým režimem ve forku [KRtkovo-eu-AI/salamander](https://github.com/KRtkovo-eu-AI/salamander) (`PluginDarkMode` / WinLib tématické jádro).
- **Lokalizace**:
  - Angličtina (`english.slg`) a čeština (`czech.slg`).
- **Nápověda**:
  - Vestavěná uživatelská příručka (`sqlite.chm`) v angličtině a češtině: **F1** v prohlížeči, **Nápověda | Obsah**, tlačítko Nápověda v konfiguračním dialogu, položka **Nápověda** v nabídce pluginu a F1 na položkách nabídky pluginu.
- **Nabídka pluginu**: **Pluginy | Prohlížeč SQLite | Otevřít databázi SQLite...** otevře soubor databáze v novém okně prohlížeče; **Nápověda** otevře uživatelskou příručku.

## Sestavení (Build)

### MSVC (MSBuild)
Vyžaduje Visual Studio 2022+ (C++ desktop workload) a SDK pluginů Open Salamanderu. Očekávané uspořádání: `salamander\plugins\salamander-sqlite-plugin` (tento repozitář) a SDK v `salamander\samandarin\src\plugins\shared`; SDK se najde automaticky, jinak zadejte `/p:SalamanderSdkDir=<cesta k adresáři obsahujícímu plugins\shared>`.

```cmd
MSBuild src\vcxproj\sqlite.vcxproj /p:Configuration=Release /p:Platform=x64
MSBuild src\vcxproj\lang_sqlite.vcxproj /p:Configuration=Release /p:Platform=x64
MSBuild src\vcxproj\lang_sqlite_cs.vcxproj /p:Configuration=Release /p:Platform=x64
```

Výstupní soubory v `build\Release_x64\`:
- `sqlite.spl` - Plugin DLL (x64, statické CRT)
- `lang\english.slg` - Anglický jazykový modul
- `lang\czech.slg` - Český jazykový modul

Pro ladicí sestavení použijte `/p:Configuration=Debug` (`build\Debug_x64\`). Projekty lze otevřít i ve Visual Studiu.

### Sestavení nápovědy
Zdroje nápovědy jsou v `src\help\english` a `src\help\czech` (projekty HTML Help Workshop `sqlite.hhp`). Nainstalujte HTML Help Workshop (`hhc.exe`, hledá se v `%LOCALAPPDATA%\Programs\HTML Help Workshop` a `C:\Program Files (x86)\HTML Help Workshop`) a spusťte:

```cmd
src\help\compile.bat
```

Skript přeloží obě jazykové verze a vytvoří `build\Release_x64\help\english\sqlite.chm` a `build\Release_x64\help\czech\sqlite.chm`. Soubory `.chm` jsou výstup sestavení a do repozitáře se neukládají. Samotný `hhc.exe` při úspěchu vrací kód 1.

Plugin nápovědu hledá a otevírá sám (`src\help.cpp`, `HtmlHelpW` z `hhctrl.ocx`), ne přes hostitelovo `OpenHtmlHelp`. Jazyk určí podle jazykového modulu, který načetl (`czech.slg` znamená `czech`, cokoli jiného `english`), a otevře první existující soubor z tohoto seznamu:

1. `<složka pluginu>\help\<jazyk>\sqlite.chm`
3. Nápověda zůstává v `plugins/sqlite/help/<jazyk>/`; do vlastní složky `help` hostitele se nic kopírovat nemusí (viz hledání nápovědy výše).
3. `<složka hostitele>\help\<jazyk>\sqlite.chm`
4. `<složka hostitele>\help\english\sqlite.chm`

Pokud žádný neexistuje, plugin zobrazí hlášení se složkou, kde soubor očekává (bod 1).

### Struktura instalačního balíčku

Zip vydání obsahuje složku `sqlite` (výstup sestavení `build\Release_x64\` po spuštění `src\help\compile.bat`, bez `obj` a souborů `.lib`/`.exp`/`.pdb`):

```
sqlite\sqlite.spl
sqlite\lang\english.slg, sqlite\lang\czech.slg
sqlite\help\english\sqlite.chm, sqlite\help\czech\sqlite.chm
```

## Instalace do Salamanderu

1. Zkopírujte složku `sqlite` (`sqlite.spl`, `lang/english.slg`, `lang/czech.slg`, `help/english/sqlite.chm`, `help/czech/sqlite.chm`) do složky `plugins` Open Salamandera, aby plugin ležel v `plugins/sqlite/sqlite.spl`.
2. Spusťte Open Salamander, otevřete **Plugins -> Plugins Manager -> Add...** a vyberte `sqlite.spl`.
3. Zkopírujte soubory nápovědy do složky `help` hostitelského programu (vedle jeho spustitelného souboru) tak, aby je plugin našel jako `help\english\sqlite.chm` a `help\czech\sqlite.chm`. Hostitel vybírá podsložku podle aktuálního jazykového modulu a jinak použije `help\english`.
4. Stiskněte `F3` na libovolném `.db` nebo `.sqlite` souboru pro okamžité zobrazení!
