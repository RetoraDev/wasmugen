# wasmugen

**wasmugen** is a web port of M.U.G.E.N (mugen-unleashed 1.1b1) built with Emscripten and SDL2. It runs the classic M.U.G.E.N engine in the browser and loads game assets from a generated manifest.

## The name

**wasmugen** is a little word game. It is **WASM + MUGEN**: WebAssembly meets the classic fighting engine, running right in your browser.

Read it again and it also says **"was MUGEN"** — a warm, nostalgic nod to the pre-2000s legacy of the engine so many players remember. Think of it as a tiny time capsule: the old fighter is still here, just wearing a shiny new web-shaped coat.

Inside the game, the name appears as **WASMUGEN**.

## Try it right in the browser

Open <https://retoradev.github.io/wasmugen/dist/> to run the built web app in your browser.

## Requirements

- Emscripten SDK (`emcc`, `em++`)
- `zip`
- Python 3 (for the local web server)

## Build the web app

```sh
./build.sh
```

The build output is in `dist/`. A debug build with the eruda console is available with:

```sh
./build.sh --eruda
```

The build also copies two helper tools into `dist/`:

- `manifest.sh` — regenerates `assets-manifest.json` from `assets/`
- `serve.sh` — starts a local static web server with the right MIME types for `.wasm`

Serve the built app with:

```sh
./tools/serve.sh dist
```

or:

```sh
cd dist
./serve.sh
```

By default the server listens on `http://127.0.0.1:8080/`. Use `PORT` and `HOST` to change it:

```sh
PORT=9000 HOST=0.0.0.0 ./tools/serve.sh dist
```

## Test Content menu

The built web app shows a small **Test** dropdown in the top-right corner. Its **Test Content** action accepts any M.U.G.E.N content as multiple files, a folder, or a zip. Zips are unzipped into the in-memory filesystem with JSZip, plain files are written directly, and the loaded content is detected:

- a single character
- multiple characters
- a character and a stage
- a storyboard
- unrecognized content (ignored)

The detected content is then used for the matching quick test. Drag-and-drop of files and folders is also supported while the menu is enabled.

To hide the Test menu in a build, pass the inline build argument:

```sh
./build.sh --no-test-menu
```

When debug is enabled in `mugen.cfg`, a second row of debug-key labels (`F1` `F2` `F3` `F4` `F5` `F12` and Ctrl-key shortcuts) is shown under the Test menu items.

## Pack a game into `www.zip`

`packer.sh` combines the built web app with another game's assets:

```sh
./packer.sh /path/to/game-folder
```

By default this writes `www.zip` in the current directory. To choose a different output path:

```sh
./packer.sh /path/to/game-folder out/my-game.zip
```

To include only files the game actually uses, pass `--clean`:

```sh
./packer.sh --clean /path/to/game-folder
```

The clean pass starts from the engine entry points (`data/mugen.cfg`, `data/init.lua`, `data/select.def`, and the motif `system.def`) and keeps only reachable files:

- characters and stages selected in `select.def` (including `music=` references and `[ExtraStages]`)
- `StartStage` and `motif` references from `mugen.cfg`
- system, fight, storyboard, font, character, and stage `.def` files and every file they reference
- Lua modules required from `data/init.lua` and from kept Lua files
- `data/mugen.cfg`, `data/init.lua`, and `data/select.def`

Unused character/stage folders, unused `.def` files, `readme.txt`, and unreferenced data files (such as unused Lua scripts or shaders) are removed from the packed copy only; the source folder is never modified. Missing references are ignored. Files loaded by custom engine code outside this whitelist are not detected and will be removed by `--clean`.

The input folder can be either:

- an **assets tree**, containing `data/mugen.cfg` plus `chars/`, `stages/`, `font/`, `sound/`, etc. (like `src/assets/`)
- a **M.U.G.E.N root**, containing `mugen.cfg` or `mugen.exe` plus the usual game folders; a root `mugen.cfg` is copied to `assets/data/mugen.cfg` and `mugen.exe` is omitted from the pack

The resulting zip is self-contained: the web app is at the zip root, assets are under `assets/`, and `manifest.sh` and `serve.sh` are included.

To run a packed game:

```sh
mkdir my-game
cd my-game
unzip ../www.zip
./serve.sh
```

## Regenerating the assets manifest

The web app loads every file listed in `assets-manifest.json`. After adding, removing, or renaming files in `assets/`, regenerate the manifest:

```sh
./manifest.sh              # run from dist/ or an unpacked pack
./tools/manifest.sh dist   # run from the repository root against dist/
```

## Configuration notes

- `src/assets/data/mugen.cfg` contains the bundled engine configuration. `EscapeBehavior` controls what Escape / the touch Back button does in-game: `1` is the original behavior, `2` opens a pause menu in battle, and `3` uses the pause menu for battle Escape.
- A `mugen.cfg` stored in browser `localStorage` overrides the bundled `assets/data/mugen.cfg` on startup. If config changes in a new build do not appear, clear the site's local storage or remove the `mugen.cfg` entry in the browser devtools.
- Screenshots captured with the in-game screenshot key are downloaded as timestamped PNG files by the browser.

## Repository layout

- `src/` — C engine sources, JavaScript glue, web shell, and bundled assets
- `tools/` — portable `manifest.sh` and `serve.sh` helpers
- `build.sh` — builds `dist/`
- `packer.sh` — builds a self-contained game zip
- `dist/` — generated build output, used for the GitHub Pages site

## Assets and licensing

wasmugen is a fan-made web port. M.U.G.E.N and the bundled character/stage assets belong to Elecbyte and their original authors. Check the original asset licenses before redistributing a packed game.
