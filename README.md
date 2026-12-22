# Microsoft Solitaire 3.10 – port till Windows, webb och Android

Harpanen från Windows 3.11, dekompilerad ur `SOL.EXE` och återskapad med originalets kort, regler och poäng.
Privat projekt: korten, hjälptexten och originalfilerna är Microsofts och får inte spridas.

| Färdig fil | Plattform |
|---|---|
| `SOL/build/Solitaire.exe` | Windows (64-bit) |
| `SOL/build/Solitaire.html` | webbläsare, en fil, utan internet |
| `SOL/build/Solitaire.apk` | Android 8 eller nyare, touch och handkontroll |

## Bygga
- Windows: `tools\build_sol.cmd` (Visual Studio 2022)
- Webb: `python tools\build_sol_web.py`
- Webb + Android: `python tools\build_sol_android.py` (Android SDK, JDK 17+ i `SOL_JDK`, `~/.android/debug.keystore`)
- Bilder och hjälptext ur originalet: `python tools\extract_sol.py SOL\win311\SOL.EXE SOL\src\res SOL\win311\SOL.HLP`

Test: `SOL\build\Solitaire.exe --selftest`

## Mappar
- `SOL/src/sol.c` – Windows-versionen, `SOL/src/web` – webbversionen, `SOL/src/android` – appskalet
- `SOL/win311` – originalfilerna, `SOL/decomp` – Ghidras utskrift
- `SOL/DECOMP.md` – reglerna ur koden, handkontrollens knappar och medvetna skillnader
