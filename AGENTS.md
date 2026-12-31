# Developing Sancar

Sancar is a puzzle game in which molecules are built out of single atoms.
An atom that is pushed slides until it hits a wall or another atom. It is
a fork of GNOME Atomix 44.0. This file is for the people and the coding
agents that work on it.

The application, `sancar`, is written in C++ and QML with Qt Quick and
Kirigami, on a core in C with GLib, which holds the rules, the levels, the
themes and the scores.

It can be played in the browser too, with a page written in HTML and
JavaScript, in `src/web/`, which is published with each release at
<https://sabriunal.github.io/Sancar/play/>. It has the same levels, themes
and translations, but not the core: its rules are written again. The path
of that address is case-sensitive.

Up to 1.3.2 there were two applications: this one was called `sancar-qt`
(`io.github.sabriunal.Sancar-qt`), and `sancar` was one made with GTK 4 and
libadwaita. That one was removed when GNOME Atomix itself chose GTK 4.

- Application ID: `io.github.sabriunal.Sancar`
- Flatpak manifest: `io.github.sabriunal.Sancar.yaml`
- SDK: `org.kde.Sdk//6.12`
- Branch: `master`
- License: GPL-2.0-or-later

## Building and testing

The colour themes are in the submodule `subprojects/civit`, whose README
tells how to work on it and to take a change of it over. A clone needs
`git submodule update --init`, and Civit is pushed before Sancar, whose
workflows would not find its commit otherwise. The archives of the source
that GitHub makes do not have it.

`tools/dev.sh` does what follows with one command, from the top folder of
the sources, in the KDE SDK, in build folders that are kept between runs:

```
tools/dev.sh build         # build the application and test it, in _build
tools/dev.sh web           # the game in the browser, played in Firefox, in _web
tools/dev.sh sanitize      # the tests with the sanitizers
tools/dev.sh po            # the translations again, and what is left
tools/dev.sh flatpak       # the Flatpak with its tests, not installed
```

With Flatpak, which runs the tests too:

```
flatpak run org.flatpak.Builder --user --install --force-clean build-dir io.github.sabriunal.Sancar.yaml
flatpak run io.github.sabriunal.Sancar
```

With Meson, in the KDE SDK:

```
flatpak run --devel --filesystem="$PWD" --command=sh org.kde.Sdk//6.12
meson setup _build
meson compile -C _build
meson test -C _build
```

It needs GLib ≥ 2.80, Qt ≥ 6.10 (Core, Gui, Widgets, Qml, Quick,
QuickControls2 and Svg, and Test for its tests), and from KDE Frameworks
KI18n, KConfig, KCoreAddons and KColorScheme ≥ 6.19; Kirigami and
Kirigami Addons are needed to run it. It is drawn with the style of the
KDE desktop (`org.kde.desktop`), unless `QT_QUICK_CONTROLS_STYLE` chooses
another.

The SDK has no `appstreamcli` since 6.12, so Meson leaves the test of the
metainfo out there; `tools/dev.sh build` and GitHub validate it with that
of flatpak-builder. The version of the SDK is in the manifest,
`tools/dev.sh`, `tools/screenshots.sh`, the workflows and this file; after
a change of it, the build folders are set up again with
`meson setup --wipe`.

With `-Db_sanitize=address,undefined -Db_lundef=false` on `meson setup`,
the tests run with the address and undefined behaviour sanitizers, as a
job on GitHub does (`.github/workflows/ci.yml`), beside the one that builds
the Flatpak with its tests.

## Source layout

The code is in three parts:

- The core of the game, in `src/core/`, a library without a user
  interface: the play field and the rules of moving and scoring, the
  levels, the themes and the scores, and the game itself (`game.c`),
  which is played on a view (`game-view.h`). It is built with GLib,
  GObject and GIO only, not with Qt; its tests are built the same way
- The application, in `src/qt/`: an object that holds the game and is
  the view of it, the drawing of the themes, and the pages and dialogs
  in QML
- The game in the browser, in `src/web/`

The types of the core keep the `Atomix` prefix of the original game
(`AtomixGame`, `AtomixGameView`, ...); those of the application have the
prefix `Sancar`.

### The core

| File | Contents |
| --- | --- |
| `src/core/game.c`, `src/core/game-view.h` | `AtomixGame`: the game state, scoring, best times and the saved game, played on an `AtomixGameView` |
| `src/core/scores.c` | The scores of the games, in the file `~/.local/share/sancar/scores/atomix`, which libgnome-games-support wrote for the earlier versions |
| `src/core/rules.h` | The time limit of a level and the points for the seconds left |
| `src/core/undo.c` | The move history |
| `src/core/level*.c`, `src/core/goal.c`, `src/core/playfield.c`, `src/core/tile.c`, `src/core/xml-util.c` | Loading levels, the molecule to build, and the board model |
| `src/core/theme.c`, `src/core/theme-manager.c` | Loading themes: the size of their tiles, and which image files make a tile and with which opacity, without drawing them |
| `src/core/file-util.c` | Reading the files of the user, which may be anything: only regular ones, up to a size |

### The application

| File | Contents |
| --- | --- |
| `src/qt/main.cpp` | Starts the application: its translations, the About data and the QML engine |
| `src/qt/application.cpp` | Sets up the translations of the QML, the style of the controls, and the game and the images of the theme for the QML engine, for the application and its tests |
| `src/qt/sancar-game.cpp` | `SancarGame`: the game for the QML, and its view: the level, the atoms and their moves, the clock, the appearance, the scores and the size of the window |
| `subprojects/civit/` | The colour themes of the window, which Çivi and Çakı have too: a submodule of git |
| `src/qt/language.cpp` | The language chosen in the settings: set before Qt starts, so a change of it starts the application again |
| `src/qt/view-bridge.c` | `SancarViewBridge`: a GObject that implements `AtomixGameView` and passes the calls of the game to `SancarGame` |
| `src/qt/core.h` | The headers of the core, for C++ |
| `src/qt/tile-image-provider.cpp` | Draws the images of a theme with QtSvg, for the `image://tile/` sources of the QML |
| `src/qt/qml/Main.qml`, `src/qt/qml/GamePage.qml` | The window and its page: the main menu and its shortcuts, the start card, the board, and the sidebar or the panel of the statistics |
| `src/qt/qml/Board.qml`, `src/qt/qml/GoalView.qml`, `src/qt/qml/StatsCard.qml` | The board, with its moves, the selector and the celebration; the molecule preview; the statistics of the game |
| `src/qt/qml/StartCard.qml`, `src/qt/qml/LevelsPage.qml` | The card shown while no game is played, with the saved game; the level list |
| `src/qt/qml/SettingsPage.qml` | The settings; the cards of the colour themes in it, and the buttons at the top of the main menu, are those of Civit |
| `src/qt/qml/ScoresDialog.qml`, `src/qt/qml/ShortcutsPage.qml` | The best scores and the keyboard shortcuts; the About page is that of Kirigami Addons |

Its desktop file, metainfo, icons and settings schema are in `data/`. The
QML is built into the program from `src/qt/sancar.qrc`.

The main menu and the settings are made as those of Çivi and Çakı, by the
same author. The style, that of the system, light or dark, is chosen with
the round buttons at the top of the menu only, and the colour themes on
two tabs of the settings. The settings, the keyboard shortcuts and About
each have a window of their own (`openDialog` in `Main.qml`). The menu shows no shortcuts, so its actions have
theirs in a `Shortcut` in `GamePage.qml`; each is listed in
`ShortcutsPage.qml`. A new setting also goes into
`SancarGame::resetSettings`. The Flatpak has all the translations in it
(`separate-locales: false`), since the language can be chosen.

The setting `style` is that of the system, light or dark; `light-theme`
and `dark-theme` tell which colour theme each of the two has, Breeze or
another one. `SancarGame` keeps them for `civit::Themes`, which gives
the window its colours. With the style of the system, the window has the
user's own colour scheme on the desktop of KDE, and Breeze elsewhere.
The board only follows whether the window is light or dark, and high
contrast changes only the board.

### The game in the browser

| File | Contents |
| --- | --- |
| `src/web/rules.js` | The rules of the core, written again: where atoms slide to, when the molecule is built, and the points |
| `src/web/game.js` | The states of the game, the board and its controls, the dialogs, and what is kept in the browser |
| `src/web/index.html`, `src/web/style.css` | The page and its style, with the colours of the page of the Flatpak repository |
| `src/web/sw.js`, `src/web/manifest.webmanifest` | Let the page be installed, and played without a network |
| `tools/build-web.py` | Builds the page, with the levels, the images of the themes and the Turkish texts in it |

`tools/build-web.py` builds it into `_web/`, whose `index.html` can be
opened as a file. It needs nothing but Python, and the page loads nothing
from elsewhere. Its texts are those of the application where it can use
them, with their translations in `po/tr.po`: one that is not translated
there stops the build. A text in `game.js` is found when it is given to
`translate`, `format`, `plural` or `text` as a string.

The page of the Flatpak repository, `data/flatpak/index.html.in`, has its
texts in English and in Turkish in itself, side by side in elements with
`lang="en"` and `lang="tr"`: a change of one is made in the other too. The
language chosen there or in the game, at first that of the browser, is
kept in the browser for both.

A change of the rules in the core is made in `rules.js` as well; the test
`web-rules` compares the two.

## Tests

The tests are in `tests/`, in three parts, as the sources are, and
`tests/check-release.py`, which checks that the version in `meson.build`,
`NEWS`, the releases of the metainfo and their
dates agree, and that the Turkish translation is whole:

- `tests/core/`: the play field, the rules, the undo history, the themes,
  the scores, all the levels and the game on a view made for the tests,
  and the settings schema
- `tests/qt/`: the board of the application, played with the keys, its
  best scores, and its window with its shortcuts, the panel of the
  statistics, the main menu and the level list, shown without a screen
  (Qt's offscreen platform, with Qt Test), and the validation of its
  desktop file and metainfo
- `tests/web/`: `check-rules.py`, which makes the same pushes on every
  level with the core and with `rules.js`, run by the JavaScript engine of
  Qt (`run-module.cpp`), and compares them; and `play.py`, which plays the
  page in Firefox with `tools/dev.sh web`, as GitHub does, and is not a
  test of Meson

## Levels

The levels are in `data/level`, one file for each molecule, and are built
into the application. `data/level/sequence` gives their order.

`tools/solve-level.py` finds the fewest moves that build the molecule of
a level, to finish a level in a test or in a screenshot; it is quick on
the small levels, as `water.atomix.xml.in`.

## Themes

The tiles in `data/themes` are generated: the default theme, and its dark
and high contrast variants (`default-dark`, `default-hc` and
`default-hc-dark`), which have their own floor. Do not edit the SVG files
by hand: change `tools/generate-theme.py` and run it, then commit the
script and the files it wrote:

```
tools/generate-theme.py
```

The script also writes `data/themes/themes.gresource.xml`, which builds the
themes into the application, as the levels are. The SVG tiles are drawn at
four times their size, with QtSvg, so they stay sharp on a larger board.

## Levels and themes of your own

Levels and themes in `~/.local/share/sancar/level` and
`~/.local/share/sancar/themes` take the place of those of Sancar with the
same name. The Flatpak keeps its own data directory, so there they are in
`~/.var/app/io.github.sabriunal.Sancar/data/sancar/`, in `level` and
`themes`. A file that cannot be read is left out, with a warning that
tells what is wrong in it.

They may have been made by anyone, so nothing in them is trusted: the
core reads them with `load_file` of `src/core/file-util.c`, not with the
functions of GLib, and checks what the application then uses:

- A level has at most 15 rows and columns, those of the floor, and atoms
  in its goal. Its formula has no other markup than `<sub>` and `<sup>`;
  one with other markup is shown as it is written
- The images of a theme are SVG or PNG, in the directory of the themes,
  and refer to no other files. Its tiles have at most 128 pixels on a
  side, and its PNG images 1024
- A text from a file is shown as plain text, not as markup: in QML with
  `textFormat: Text.PlainText`

## Translations

Turkish is the only translation (`po/tr.po`). The translations of the
upstream project were removed out of respect for their translators, and
the Turkish one was made anew from the start, as its header says. Do
not take translations from those of GNOME Atomix.

The application and the game in the browser are translated from the same
catalogue. The C and C++ code uses gettext; the QML uses KI18n, whose
`i18n` and `i18nc` calls are keywords of xgettext, which reads the QML
files as C and warns that it does not know their extension. The texts of
`src/web/game.js` are read where they are marked with `text`; its others
are those of the application.

After a change of the texts, the template and the translations are made
again from the sources listed in `po/POTFILES.in`, in the SDK:

```
meson compile -C _build sancar-pot sancar-update-po
```

The description in the metainfo is translated; its release notes, the name
of the application and that of its developer are marked `translate="no"`;
leave those marks as they are.

## Screenshots

The screenshots of the metainfo and the README are in
`data/screenshots/`: a level chosen with the level list, not played
through, with the light and dark styles and high contrast, on a desktop
and on a phone. The metainfo links to them on GitHub at the tag of the
version in `meson.build`, which `data/meson.build` puts in their links, so
that each release shows its own screenshots; they are seen there once that
tag is pushed.

They are taken again with `tools/screenshots.sh all`, which overwrites
them; look at them before committing them. They are taken under a KWin of
its own, without a screen, so that they have the title bar and the buttons
KWin draws: do not take them with Qt's offscreen platform, which leaves
the window without them, nor draw a title bar on them. KWin and Spectacle
are needed for them, on the desktop of KDE.

`tools/screenshots/steps.cpp`, loaded with `LD_PRELOAD`, drives the window
of the application from a list of steps, and saves it; it is how a change
of the interface can be looked at without a screen, as
`tools/screenshots.sh` does.

## Style

- The style of the code is written in `.editorconfig`: two spaces in C
  and C++, four in Python and QML, no tabs.
- C and C++ follow the GNU brace style, with a space before the
  parenthesis of a call.
- Commit messages have a short subject in the imperative, and a body that
  tells why the change is made.

## Releases

A release changes the version in `meson.build`, adds its changes to
`NEWS`, and adds a release to the metainfo, with its
main changes and a link to `NEWS`, all with the same date, as
`tests/check-release.py` checks. Its
commit is tagged with the version alone, as `1.2.1`, with a tag that
has a short message and is signed (`git tag -s`), if the maintainer has
a key for it, so that distributions can check where the sources come
from.

Once the release is published on GitHub, from its tag, the workflow
`.github/workflows/release.yml` builds the Flatpak
with its tests, and publishes on GitHub Pages a Flatpak
repository signed with the key of GPG in the secret
`FLATPAK_GPG_PRIVATE_KEY`, with a `.flatpakref` and a page
that tells how to install it; it adds its bundle and `.flatpakref` file to
the release. The game in the browser is put in the
folder `play/` of the same site. The key is only given to a job that
signs what another one built, and that builds nothing itself.
`tools/flatpak-release.sh` does the work, from the templates in
`data/flatpak/`, and can be run here, as
`tools/flatpak-release.sh all KEY-ID file:///some/folder`, with a key of
one's own, to try the repository it makes. The repository is made anew
for each release.

The actions of the workflows are given by their commit, with their
version in a comment; Dependabot asks for the new ones
(`.github/dependabot.yml`).

## Packaging for a distribution

`meson setup _build` builds all there is to install. A package takes the
place of those of `sancar`, `sancar-qt` and what they shared, up to 1.3.2.

Outside of Flatpak, the application uses `~/.local/share/sancar`, and no
sandbox holds it: what is said in
[Levels and themes of your own](#levels-and-themes-of-your-own) is what
keeps a file in it from doing harm.

## Working with coding agents

What the people who develop Sancar have settled, for the agents that
work on it with them:

- Commit only when asked to, and never push: the maintainer pushes.
- `.claude/settings.json` lets Claude Code run the tools, the tests and
  the commands of git that read without asking; other commands are asked
  for.
- A commit or a tag that is pushed is not changed: before amending a
  commit, rebasing or moving a tag, see with `git status -sb` and `git
  ls-remote origin` that it is not on GitHub yet; if it is, make a new
  commit.
- Changes in the working tree that are not yours, as those of the Flatpak
  manifests, are kept as they are.
- Choosing a level to practice ends the scored game, and keeps its score.
  It is not paused so that the game could be continued after: a level
  would then be practiced, without a clock, before it is played for
  points. Ask before changing this.
- A change of the interface is made in the browser too, where it has a
  counterpart there; a change of the rules is made in the core and in
  `src/web/rules.js`.
- A change of the interface is looked at, not only tested: with the tests
  of `tests/qt`, which play the board with the keys, and with screenshots,
  as `tools/screenshots.sh` takes them.
- The translations of GNOME Atomix are not used, as Translations tells; a
  new text is translated into Turkish with it, and `tools/dev.sh po` tells
  what is left.
- Programs and services of the desktop that the agent did not start are
  left alone. Something that runs in a bus of D-Bus of its own, as the
  KWin of the screenshots, runs the applications of Flatpak with `flatpak
  run --no-documents-portal`: its document portal would take the place of
  the one of the desktop, and Flatpak would fail on the desktop when it
  ends.