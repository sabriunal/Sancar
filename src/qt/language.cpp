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

#include "config.h"

#include "language.h"

#include "core.h"

#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QLocale>
#include <QVariantMap>

#include <optional>

#include <unistd.h>

static QString usedLanguage;
/* LANGUAGE as it was, if it was changed */
static std::optional<QByteArray> systemLanguage;
static bool restartWanted = false;

static QStringList languageCodes ()
{
  QStringList codes { QStringLiteral ("en") };
  const QDir dir (QStringLiteral (GNOMELOCALEDIR));

  for (const QString &code : dir.entryList (QDir::Dirs | QDir::NoDotAndDotDot, QDir::Name))
    if (code != QLatin1String ("en")
        && QFile::exists (dir.filePath (code + QStringLiteral ("/LC_MESSAGES/" GETTEXT_PACKAGE ".mo"))))
      codes.append (code);

  return codes;
}

QVariantList sancarLanguages ()
{
  auto choice = [] (const QString &value, const QString &text) {
    return QVariantMap { { QStringLiteral ("value"), value }, { QStringLiteral ("text"), text } };
  };
  QVariantList list { choice (QString (), QString::fromUtf8 (_("Follow System"))) };

  for (const QString &code : languageCodes ())
    {
      /* in the language itself, so that it can be found; Qt has
       * "American English" */
      QString name = code == QLatin1String ("en") ? QStringLiteral ("English")
                                                  : QLocale (code).nativeLanguageName ();

      list.append (choice (code, name.isEmpty () ? code : name.first (1).toUpper () + name.sliced (1)));
    }

  return list;
}

void sancarApplyLanguage ()
{
  g_autoptr (GSettings) settings = g_settings_new (APP_ID);
  g_autofree gchar *chosen = g_settings_get_string (settings, "language");
  QString code = QString::fromUtf8 (chosen);

  if (!languageCodes ().contains (code))
    return;

  usedLanguage = code;
  systemLanguage = qgetenv ("LANGUAGE");
  qputenv ("LANGUAGE", code.toUtf8 ());
  /* numbers as they are written in the country of the user */
  QLocale::setDefault (QLocale (QLocale (code).language (), QLocale::system ().territory ()));
}

QString sancarCurrentLanguage ()
{
  return usedLanguage;
}

void sancarRestart ()
{
  restartWanted = true;
  QCoreApplication::quit ();
}

void sancarRestartIfWanted (const char *program)
{
  char *arguments[] = { const_cast<char *> (program), nullptr };

  if (!restartWanted)
    return;

  /* the new one reads the settings that this one has written */
  g_settings_sync ();
  if (systemLanguage && systemLanguage->isEmpty ())
    qunsetenv ("LANGUAGE");
  else if (systemLanguage)
    qputenv ("LANGUAGE", *systemLanguage);

  /* the same process goes on: a sandbox ends with its first one */
  execv ("/proc/self/exe", arguments);
  g_warning ("Sancar could not start again");
}
