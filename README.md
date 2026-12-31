# Sancar

_Sancar is a fork of GNOME Atomix, with an interface made with Qt and
Kirigami. It is not an official GNOME application._

![Sancar with the light style](data/screenshots/desktop-light.png)

---

Sancar is a puzzle game in which you build molecules out of single atoms.
Once you push an atom in a direction, it keeps moving until it hits a wall
or another atom.

It is made with Qt Quick and Kirigami for the KDE desktop, and is played on
any other desktop too, or on a phone.

The game is named in honor of [Aziz Sancar](https://en.wikipedia.org/wiki/Aziz_Sancar),
the Turkish biochemist who shared the 2015 Nobel Prize in Chemistry for his
studies of DNA repair: a game about building molecules is dedicated to a
scientist who spent his life on them.

Sancar is not affiliated with the GNOME project and is maintained
separately from the upstream repository.

## Playing in the browser

Sancar can be played at <https://sabriunal.github.io/Sancar/play/>, on a
computer or on a phone, without installing anything. Its scores and its
saved game are kept in the browser.

## Installing

Each release is published in a Flatpak repository of its own, from which
Sancar is installed, with its runtime from Flathub:

```
flatpak install --user https://sabriunal.github.io/Sancar/io.github.sabriunal.Sancar.flatpakref
```

It is updated with `flatpak update`. Its bundle is among the files of each
release on GitHub.

Up to 1.3.2 this application was called `io.github.sabriunal.Sancar-qt`,
which is no longer updated: install `io.github.sabriunal.Sancar` instead.

## Building

```
flatpak run org.flatpak.Builder --user --install --force-clean build-dir io.github.sabriunal.Sancar.yaml
flatpak run io.github.sabriunal.Sancar
```

Building the Flatpak runs the tests too.

## Development

How the code is laid out, and how to test it, change the themes, update
the translations and make a release, is written in
[AGENTS.md](AGENTS.md).

## Credits

- Based on GNOME Atomix by _Jens Finke_, _Guilherme de S. Pastore_, _Robert Roth_, _Jakub Steiner_ and many contributors and translators. 
- Licensed under the GNU General Public License, version 2 or later.

## Screenshots

![Sancar with the light style](data/screenshots/desktop-light.png)

![Sancar with the dark style](data/screenshots/desktop-dark.png)

![Sancar with high contrast](data/screenshots/desktop-high-contrast.png)

![Sancar on a phone](data/screenshots/mobile-light.png)

![Sancar on a phone, with the dark style](data/screenshots/mobile-dark.png)

![Sancar on a phone, with high contrast](data/screenshots/mobile-high-contrast.png)
