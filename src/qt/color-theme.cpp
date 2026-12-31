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

#include "color-theme.h"

#include <KColorScheme>
#include <KConfig>
#include <KConfigGroup>
#include <KSharedConfig>
#include <QApplication>
#include <QColor>
#include <QDir>
#include <QPalette>
#include <QStandardPaths>
#include <kconfig_version.h>

#include <memory>

struct ColorTheme
{
  const char *id;
  const char *name;
  const char *background;
  const char *text;
  const char *accent;
  const char *negative;
  const char *neutral;
  const char *positive;
};

static const ColorTheme themes[] = {
  { "atom-one-dark", "Atom One Dark", "#282c34",
    "#abb2bf", "#61afef", "#f44747", "#d19a66", "#98c379" },
  { "atom-one-light", "Atom One Light", "#fafafa",
    "#383a42", "#4078f2", "#e45649", "#986801", "#50a14f" },
  { "ayu-dark", "Ayu Dark", "#0a0e14",
    "#b3b1ad", "#59c2ff", "#ff3333", "#e6b450", "#c2d94c" },
  { "ayu-light", "Ayu Light", "#fafafa",
    "#575f66", "#399ee6", "#f51818", "#fa8d3e", "#86b300" },
  { "ayu-mirage", "Ayu Mirage", "#1f2430",
    "#cbccc6", "#73d0ff", "#ff3333", "#ffcc66", "#bae67e" },
  { "catppuccin-frappe", "Catppuccin Frappé", "#303446",
    "#c6d0f5", "#8caaee", "#e78284", "#ef9f76", "#a6d189" },
  { "catppuccin-latte", "Catppuccin Latte", "#eff1f5",
    "#4c4f69", "#1e66f5", "#d20f39", "#fe640b", "#40a02b" },
  { "catppuccin-macchiato", "Catppuccin Macchiato", "#24273a",
    "#cad3f5", "#8aadf4", "#ed8796", "#f5a97f", "#a6da95" },
  { "catppuccin-mocha", "Catppuccin Mocha", "#1e1e2e",
    "#cdd6f4", "#89b4fa", "#f38ba8", "#fab387", "#a6e3a1" },
  { "dracula", "Dracula", "#282a36",
    "#f8f8f2", "#bd93f9", "#ff5555", "#ffb86c", "#50fa7b" },
  { "falcon", "Falcon", "#223333",
    "#ddddcc", "#7799cc", "#ee2222", "#ffaa33", "#88ee33" },
  { "github-dark", "GitHub Dark", "#24292e",
    "#e1e4e8", "#79b8ff", "#f97583", "#ffab70", "#85e89d" },
  { "github-light", "GitHub Light", "#ffffff",
    "#24292e", "#005cc5", "#d73a49", "#e36209", "#22863a" },
  { "gruvbox-dark", "Gruvbox Dark", "#282828",
    "#ebdbb2", "#83a598", "#fb4934", "#fe8019", "#b8bb26" },
  { "gruvbox-light", "Gruvbox Light", "#fbf1c7",
    "#3c3836", "#076678", "#cc241d", "#af3a03", "#79740e" },
  { "homunculus", "Homunculus", "#f7f3f3",
    "#303030", "#5317ac", "#bf0303", "#aa5500", "#006e28" },
  { "monokai", "Monokai", "#272822",
    "#f8f8f2", "#66d9ef", "#f92672", "#fd971f", "#a6e22e" },
  { "nord", "Nord", "#2e3440",
    "#d8dee9", "#88c0d0", "#bf616a", "#d08770", "#a3be8c" },
  { "oblivion", "Oblivion", "#201f1f",
    "#d3d7c1", "#729fcf", "#e85848", "#edd400", "#30a100" },
  { "printing", "Printing", "#ffffff",
    "#000000", "#0057ae", "#bf0303", "#b08000", "#006e28" },
  { "radical", "Radical", "#141322",
    "#7c9c9e", "#d5358f", "#ff427b", "#ffd000", "#a8ffdb" },
  { "solarized-dark", "Solarized Dark", "#002b36",
    "#93a1a1", "#268bd2", "#dc322f", "#cb4b16", "#859900" },
  { "solarized-light", "Solarized Light", "#fdf6e3",
    "#586e75", "#268bd2", "#dc322f", "#cb4b16", "#859900" },
  { "tokyo-night", "Tokyo Night", "#1a1b26",
    "#a9b1d6", "#7aa2f7", "#db4b4b", "#ff9e64", "#9ece6a" },
  { "tokyo-night-light", "Tokyo Night Light", "#d5d6db",
    "#343b58", "#34548a", "#bd4040", "#965027", "#485e30" },
  { "tokyo-night-storm", "Tokyo Night Storm", "#24283b",
    "#a9b1d6", "#7aa2f7", "#db4b4b", "#ff9e64", "#9ece6a" },
  { "vim-dark", "Vim Dark", "#000000",
    "#b2b2b2", "#5fd7ff", "#ff0000", "#ffaa00", "#87ffaf" },
  { "vscodium-dark", "VSCodium Dark", "#1f1f1f",
    "#d4d4d4", "#569cd6", "#f44747", "#ce9178", "#6a9955" },
};

static const ColorTheme *findTheme (const QString &id)
{
  for (const ColorTheme &theme : themes)
    if (id == QLatin1String (theme.id))
      return &theme;

  return nullptr;
}

static QColor color (const char *name)
{
  return QColor (QLatin1String (name));
}

static bool isDark (const QColor &background)
{
  return background.lightness () < 128;
}

static QColor mix (const QColor &a, const QColor &b, float amount)
{
  auto part = [amount] (float x, float y) { return x + (y - x) * amount; };

  return QColor::fromRgbF (part (a.redF (), b.redF ()), part (a.greenF (), b.greenF ()),
                           part (a.blueF (), b.blueF ()));
}

static QColor windowColor (const QColor &background, const QColor &text)
{
  /* black cannot get any darker */
  return isDark (background) && background != QColor (Qt::black)
         ? mix (background, Qt::black, 0.15F) : mix (background, text, 0.06F);
}

/* the file of the colour scheme of Breeze, light or dark */
static QString breezePath (bool dark)
{
  return QStandardPaths::locate (QStandardPaths::GenericDataLocation,
                                 dark ? QStringLiteral ("color-schemes/BreezeDark.colors")
                                      : QStringLiteral ("color-schemes/BreezeLight.colors"));
}

static void writeColors (KConfigGroup group, const ColorTheme &theme, const QColor &base)
{
  const QColor text = color (theme.text);
  const QColor accent = color (theme.accent);

  group.writeEntry ("BackgroundNormal", base);
  group.writeEntry ("BackgroundAlternate", mix (base, text, 0.04F));
  group.writeEntry ("ForegroundNormal", text);
  group.writeEntry ("ForegroundInactive", mix (text, base, 0.25F));
  for (const char *key : { "ForegroundActive", "ForegroundLink", "DecorationFocus", "DecorationHover" })
    group.writeEntry (key, accent);
  group.writeEntry ("ForegroundVisited", mix (accent, text, 0.4F));
  group.writeEntry ("ForegroundNegative", color (theme.negative));
  group.writeEntry ("ForegroundNeutral", color (theme.neutral));
  group.writeEntry ("ForegroundPositive", color (theme.positive));
}

/* writes a colour scheme of KDE for the theme, based on that of Breeze */
static bool writeScheme (const ColorTheme &theme, const QString &path)
{
  const QColor background = color (theme.background);
  const QColor text = color (theme.text);
  const bool dark = isDark (background);
  const QColor window = windowColor (background, text);
  const QColor header = mix (window, text, 0.05F);
  const std::pair<QString, QColor> backgrounds[] = {
    { QStringLiteral ("View"), background },
    { QStringLiteral ("Window"), window },
    { QStringLiteral ("Header"), header },
    { QStringLiteral ("Button"), mix (background, text, 0.08F) },
    { QStringLiteral ("Selection"), mix (background, color (theme.accent), dark ? 0.4F : 0.3F) },
    { QStringLiteral ("Tooltip"), window },
    { QStringLiteral ("Complementary"), window },
  };
  const KConfig breeze (breezePath (dark), KConfig::SimpleConfig);
  const std::unique_ptr<KConfig> scheme (breeze.copyTo (path));

  for (const auto &[kind, base] : backgrounds)
    {
      const KConfigGroup group = scheme->group (QStringLiteral ("Colors:") + kind);

      writeColors (group, theme, base);
      for (const QString &state : group.groupList ())
        writeColors (scheme->group (group.name ()).group (state), theme, base);
    }

  KConfigGroup titleBar = scheme->group (QStringLiteral ("WM"));
  titleBar.writeEntry ("activeBackground", header);
  titleBar.writeEntry ("inactiveBackground", header);
  titleBar.writeEntry ("activeForeground", text);
  titleBar.writeEntry ("inactiveForeground", mix (text, window, 0.4F));

  KConfigGroup general = scheme->group (QStringLiteral ("General"));
  general.deleteGroup ();
  general.writeEntry ("ColorScheme", QStringLiteral ("Sancar") + QLatin1String (theme.id));
  general.writeEntry ("Name", QString::fromUtf8 (theme.name));

#if KCONFIG_VERSION >= QT_VERSION_CHECK (6, 33, 0)
  return scheme->syncNow ();
#else
  return scheme->sync ();
#endif
}

/* the file of the colour scheme of a theme, empty if there is none */
static QString schemePath (const QString &id)
{
  const ColorTheme *theme = findTheme (id);

  if (!colorThemesAvailable () || !colorThemeExists (id))
    return QString ();
  if (theme == nullptr)
    return breezePath (colorThemeIsDark (id));

  const QDir cache (QStandardPaths::writableLocation (QStandardPaths::CacheLocation)
                    + QStringLiteral ("/color-schemes"));
  const QString path = cache.filePath (id + QStringLiteral (".colors"));

  return cache.mkpath (QStringLiteral (".")) && writeScheme (*theme, path) ? path : QString ();
}

bool colorThemesAvailable ()
{
  return !breezePath (false).isEmpty () && !breezePath (true).isEmpty ();
}

bool colorThemeExists (const QString &id)
{
  return id == QLatin1String ("light") || id == QLatin1String ("dark") || findTheme (id) != nullptr;
}

bool colorThemeIsDark (const QString &id)
{
  const ColorTheme *theme = findTheme (id);

  return theme != nullptr ? isDark (color (theme->background)) : id == QLatin1String ("dark");
}

QVariantList colorThemeList (bool dark)
{
  auto choice = [] (const QString &id, const QString &name) {
    return QVariantMap { { QStringLiteral ("value"), id }, { QStringLiteral ("text"), name },
                         { QStringLiteral ("preview"), colorThemePreview (id) } };
  };
  QVariantList list;

  if (!colorThemesAvailable ())
    return list;

  list.append (dark ? choice (QStringLiteral ("dark"), QStringLiteral ("Breeze Dark"))
                    : choice (QStringLiteral ("light"), QStringLiteral ("Breeze Light")));
  for (const ColorTheme &theme : themes)
    if (isDark (color (theme.background)) == dark)
      list.append (choice (QLatin1String (theme.id), QString::fromUtf8 (theme.name)));

  return list;
}

QVariantMap colorThemePreview (const QString &id)
{
  auto describe = [] (const QColor &background, const QColor &window, const QColor &text,
                      const QColor &accent, const QVariantList &marks) {
    return QVariantMap {
      { QStringLiteral ("background"), background },
      { QStringLiteral ("window"), window },
      { QStringLiteral ("text"), text },
      { QStringLiteral ("accent"), accent },
      { QStringLiteral ("marks"), marks },
    };
  };

  if (const ColorTheme *theme = findTheme (id))
    {
      const QColor background = color (theme->background);
      const QColor text = color (theme->text);

      return describe (background, windowColor (background, text), text, color (theme->accent),
                       { color (theme->negative), color (theme->neutral), color (theme->positive) });
    }

  const KConfig breeze (breezePath (colorThemeIsDark (id)), KConfig::SimpleConfig);
  const KConfigGroup view = breeze.group (QStringLiteral ("Colors:View"));
  const KConfigGroup window = breeze.group (QStringLiteral ("Colors:Window"));
  auto read = [] (const KConfigGroup &group, const char *key) { return group.readEntry (key, QColor ()); };

  return describe (read (view, "BackgroundNormal"), read (window, "BackgroundNormal"),
                   read (view, "ForegroundNormal"), read (view, "DecorationFocus"),
                   { read (view, "ForegroundNegative"), read (view, "ForegroundNeutral"),
                     read (view, "ForegroundPositive") });
}

/* Does what KColorSchemeManager does, which only takes schemes that are
 * installed. The property tells KDE Frameworks, and with it Kirigami,
 * which colours to use. */
bool colorThemeApply (const QString &id)
{
  const QString path = schemePath (id);

  if (path.isEmpty ())
    return false;

  qApp->setProperty ("KDE_COLOR_SCHEME_PATH", path);
  qApp->setPalette (KColorScheme::createApplicationPalette (KSharedConfig::openConfig (path, KConfig::SimpleConfig)));
  return true;
}
