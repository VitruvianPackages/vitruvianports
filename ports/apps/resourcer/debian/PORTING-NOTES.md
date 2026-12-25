# Resourcer on V\OS — porting notes

Upstream: <https://github.com/HaikuArchives/Resourcer>, commit
`e68701a3eec66b91557fe652eaeca05395444bf6` (2019-12-15), BSD-3-clause.

## What is built

Upstream has no Makefile at the tree root: `main/makefile` builds the
application, `editors/makefile` builds one add-on at a time from
`EDITOR_NAME`, and `editors/WIND/makefile` builds the window editor. The
packaging adds a top-level Makefile-Engine project file
(`debian/patches/0009-add-top-level-makefile-engine-project.patch`) that
states the application for the engine from the tree root, where `debian/`
lives, and drives the add-on builds as extra targets.

Shipped, under `system/apps/`:

* `Resourcer` — the application.
* `editors/` — 31 add-ons: APPF APPV BOOL BYTE CHAR CSTR CURS DBLE FLOT
  ICON LLNG LONG MICN MIME MIMS MSGG OFFT PATN RECT RGBC SHRT SIZT SSZT
  TEXT TIME UBYT ULLG ULNG USHT WIND bits unknown.

The application looks an editor up as `editors/<type code>` next to the
binary and falls back to `editors/unknown` (a hex editor) when there is
none, so every type stays editable.

## What is not built

* `editors/nois` (sound resources) — includes `<media/MediaDefs.h>`,
  `<media/Sound.h>`, `<media/SoundPlayer.h>`, the legacy Media Kit. V\OS
  ships media2 only; porting this editor is a media2 rewrite, not a
  compatibility shim.
* `editors/MOOV` (movie resources) — same Media Kit dependency
  (`MediaView.cpp`, `AudioOutput.cpp`), and it has no makefile upstream
  either (only Metrowerks `.proj` files).
* `reslib/` (`ResourceLib`) — nothing in the application or in the
  add-ons links it; the shared library is unused upstream.

Both editors fall back to the hex editor at runtime.

## Source changes

All under `debian/patches/`, DEP-3 headers, no upstream code vendored:

| patch | why |
| --- | --- |
| 0001, 0002 | `BMessage::what` is `uint32` (as on Haiku); the private negative message codes are narrowing errors in `switch`. |
| 0003 | `__declspec(dllexport)` is not a gcc spelling. |
| 0004 | `__INTEL__` is a Metrowerks macro; `flipcode` was never declared on x86_64. |
| 0005 | default argument repeated in a definition. |
| 0006 | `BResources::GetResourceInfo(type, name, int32*, size_t*)` is the matching overload. |
| 0007 | a global variable named `main` is illegal in C++. |
| 0008 | `stdc++.r4` is the legacy Metrowerks library name. |
| 0009 | top-level Makefile-Engine project file. |

No `suspend_thread()` / `kill_thread()` use anywhere in the ported code,
so no cooperative-stop replacements were needed.

## Not verified here

Build and `ldd -r` only. The package was not installed and the
application was not launched; that needs the VM runner.
