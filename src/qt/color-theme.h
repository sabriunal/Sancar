/* Sancar -- a puzzle game about atoms and molecules.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301, USA.
 */

/* The colour themes of the window, those of Çivi and Çakı: Breeze, light
 * and dark, and themes known from editors, whose colours are written into
 * a colour scheme of KDE. */

#pragma once

#include <QString>
#include <QVariantList>
#include <QVariantMap>

/* whether the colour schemes of Breeze are installed, which all the
 * themes need */
bool colorThemesAvailable ();

/* "light" and "dark" of Breeze, and the others */
bool colorThemeExists (const QString &id);

/* whether the theme, which exists, has a dark background */
bool colorThemeIsDark (const QString &id);

/* the light or the dark themes, Breeze first, each with a "value", a
 * "text" and a "preview" */
QVariantList colorThemeList (bool dark);

/* the colours to draw a small picture of the theme with */
QVariantMap colorThemePreview (const QString &id);

/* gives the window the colours of the theme; false if it cannot */
bool colorThemeApply (const QString &id);
