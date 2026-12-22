# Microsoft Solitaire 3.10 – dekompilering och port

Original: `win311\SOL.EXE` (Windows 3.1x, Wes Cherry) och `SOL.HLP`, kopierade 2026-12-22 från
Unraid `Roms/Dosbox/Win 3.11/WINDOWS`. Dekompilerat med Ghidra 12.1.4: `decomp\sol311_ghidra.c`.

- Källa: `src\sol.c`, `src\sol.rc`, `src\res\` (hämtas ur originalet med `..\tools\extract_sol.py`:
  `python extract_sol.py SOL.EXE <ut> SOL.HLP`).
- Bygg: `..\tools\build_sol.cmd` -> `build\Solitaire.exe`. Självtest: `Solitaire.exe --selftest`.
- Inställningar: `%APPDATA%\Solitaire\SOL.INI`, samma nycklar som originalet (`Options`, `Back`).

## Regler ur koden
- Kort-id = valör*4 + färg (klöver, ruter, hjärter, spader). Bild = färg*13 + valör + 1. Baksidor 54–65.
- Blandning (1020:0E89): fem varv, varje kort byter plats med `rand() % 52`. Frö = tid & 0x7FFF.
- Standard: +10 till färghög, +5 lek->rad, +5 vänt kort, -15 färghög->rad, -2 per 10 s, Undo -2.
  Nytt varv: -100 (Draw One) eller -20 från fjärde (Draw Three). Bonus 20000/sekunder*35, 0 under 30 s.
- Vegas: -52 per spel, +5 per kort hemma, ett varv (Draw One) eller tre (Draw Three).
- Ctrl+Alt+Skift + klick på leken vänder ett kort även i Draw Three.
- Baksidorna 56 (robot), 63 (slott), 64 (strand), 65 (ärm) är animerade, men bara i startat spel på tid.

## Medvetna skillnader
- Kortregnet vid vinst går i 100 steg/s; originalet gick så fort datorn hann.
- Hjälpen visas i eget fönster (WinHelp finns inte längre); "How to Use Help" är grå.
- Rättat från originalet: fönsterbyte av storlek före Undo flyttade korten fel; flera kort kunde tas
  ur en färghög via kanten; första musklicket efter att ett kort vänts med tangentbordet ignorerades.
- Originalet har inte körts som jämförelse; allt bygger på dekompilering och resurser.

## HTML och Android
- `src/web/game.js` är reglerna ur `sol.c` rad för rad, `ui.js` + `page.html` är skärm, mus, touch och menyer.
- `tools/build_sol_web.py` -> `build/Solitaire.html` (en fil, allt inbakat). `tools/build_sol_android.py` bygger båda,
  även `build/Solitaire.apk` (WebView-skal i `src/android`, inga behörigheter, Android 8+). Kräver Android SDK och
  JDK 17+ (`SOL_JDK`), signeras med `~/.android/debug.keystore`.
- `src/web/trace.js` spelar 2000 slumpade spel; kontrollsummorna var identiska med `sol.c` (tillfälligt testbygge).
- Skiljer sig: bilden skalas till skärmen, pågående spel sparas, tangentbord/handkontroll visar en egen pil,
  hjälpen är en dialog. Exit finns bara i appen.
- Handkontroll: styrkors flyttar, A tar/lägger, B avbryter, X Undo, Y vänder från leken, L1/R1 byter högtyp, Start meny.
