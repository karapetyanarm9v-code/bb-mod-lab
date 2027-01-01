# BB Mod Lab

A browser-local preflight tool for developers of **Battle Brothers** mods. Inspect ZIP archives, compile Squirrel source with a WebAssembly runtime, detect likely dependency/path conflicts, and investigate crash logs before starting the game.

This is an independently developed tool, not affiliated with Overhype Studios or the Reforged maintainers. It is not a game engine and does not guarantee in-game compatibility.

## Quick start

Requires a current Chromium browser and Python 3 (or another static HTTP server).

```sh
python3 -m http.server 8000 --directory dist
```

Open <http://localhost:8000>. Try the built-in synthetic demo first, then select your own ZIP files. Archives are parsed locally; the application does not send them to a server. Compilation is performed in a Web Worker. Reports are downloaded as JSON.

## Features and limits

- ZIP structure, CRC32, nested archive and path safety checks, with bounded decompression.
- Duplicate mod IDs, colliding files, overlapping hooks/keybinds and explicitly declared dependency versions. Detection is heuristic and covers supported patterns, not every possible mod loader.
- Squirrel 3.2 WASM syntax checks and an original synthetic regression fixture, separate from the Battle Brothers API.
- A selectable Reforged 0.10.0 dependency profile. No game files or Reforged code are distributed here.
- Crash log parsing with heuristic troubleshooting hints and two illustrative rule models.
- Limits: 100 MiB per imported ZIP, 160 MiB total decompressed data, at most 12,000 ZIP directory entries per archive, two levels of nested archives, no ZIP64 or encrypted archives. Untrusted source may still cause expensive computation or a browser crash. Do not upload sensitive logs; use local files only.

## Tests

Node.js 22+ (includes built-in Web APIs). No third-party npm packages are required.

```sh
node --check dist/app.js
node --check dist/lab.js
node --check dist/sq-worker.js
node test.cjs
```

The release source passed 22 automated checks in Node 24, including real WASM compilation (valid and invalid input) and execution of a small synthetic fixture. Browser UI and game integration still need dedicated validation for this sanitized release.

## Source and dependencies

`dist/` contains the static application, `src/sqbridge.cpp` is the C++ bridge for the Squirrel runtime. The included `squirrel.wasm` is the compiler/runtime binary from the existing BB Mod Lab build; its license is preserved in `dist/SQUIRREL-LICENSE.txt`. The runtime identifies itself as Squirrel 3.2 stable (upstream: <https://github.com/albertodemichelis/squirrel>). The exact historical compiler flags have not been independently reproduced. SHA-256: `834a8eb4a066b18ba07ffd605977e56e60000e931a538ab2bf3ed53db25a225f`.

The demo ZIP is an original synthetic example. This is an early public release; external usage and adoption have not yet been measured.

## Contributing

Report a minimal synthetic reproduction rather than uploading licensed game files, personal save data, or sensitive logs. Contributions should include a test demonstrating the bug and a description of whether a real in-game test was performed. Avoid attaching complete third-party mods unless their license permits redistribution.

## License

The original BB Mod Lab code, documentation and synthetic fixtures are available under the [MIT License](LICENSE). The Squirrel runtime retains its separate [upstream MIT license and copyright notice](dist/SQUIRREL-LICENSE.txt). Battle Brothers and Reforged are not part of this software.
