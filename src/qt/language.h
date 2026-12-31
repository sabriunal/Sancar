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

/* The language of the application, which can be another one than that of
 * the desktop: it is chosen in the settings. Qt and the libraries of KDE
 * read it only once, so the application starts again to change it. */

#pragma once

#include <QVariantList>

/* what can be chosen, each with a "value" and a "text": the language of
 * the system, whose value is empty, English, and those translated */
QVariantList sancarLanguages ();

/* uses the language of the settings; before the QApplication is made */
void sancarApplyLanguage ();

/* the language sancarApplyLanguage has found, empty for the system's */
QString sancarCurrentLanguage ();

/* quits, for sancarRestartIfWanted to start the application again */
void sancarRestart ();

/* after the QApplication is gone; returns only if no restart is wanted,
 * or if it fails */
void sancarRestartIfWanted (const char *program);
