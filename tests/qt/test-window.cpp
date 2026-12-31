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

/* The window of the application and its shortcuts: the statistics on
 * a narrow window, the main menu, the level list, the keyboard
 * shortcuts and closing the window */

#include "config.h"

#include "sancar-test.h"

#include <QQmlProperty>

class WindowTest : public QObject
{
  Q_OBJECT

  TestWindow w;

  /* an object of the window: an item, or a popup, as the panel of the
   * statistics is, which is not an item of the window */
  static QObject *findObject (QObject *object, const QString &name)
  {
    if (object->objectName () == name)
      return object;
    for (QObject *child : object->children ())
      if (QObject *found = findObject (child, name))
        return found;
    if (auto *item = qobject_cast<QQuickItem *> (object))
      for (QQuickItem *child : item->childItems ())
        if (QObject *found = findObject (child, name))
          return found;
    return nullptr;
  }

  /* the item of a dialog that has a window of its own */
  static QQuickItem *findInWindows (const char *name)
  {
    for (QWindow *window : QGuiApplication::topLevelWindows ())
      if (auto *quick = qobject_cast<QQuickWindow *> (window); quick != nullptr && quick->isVisible ())
        if (QQuickItem *found = TestWindow::findItem (quick->contentItem (), QLatin1String (name)))
          return found;
    return nullptr;
  }

  QObject *findObject (const char *name) const
  {
    return findObject (w.window, QLatin1String (name));
  }

  /* the button of the main menu whose menu is open, as Kirigami makes it */
  static QQuickItem *openMenuButton (QQuickItem *item)
  {
    if (item->isVisible ()
        && QByteArray (item->metaObject ()->className ()).startsWith ("PrivateActionToolButton")
        && item->property ("checked").toBool ())
      {
        QObject *menu = item->property ("menu").value<QObject *> ();

        if (menu != nullptr && menu->property ("visible").toBool ())
          return item;
      }
    for (QQuickItem *child : item->childItems ())
      if (QQuickItem *found = openMenuButton (child))
        return found;
    return nullptr;
  }

  QQuickItem *openMenuButton () const
  {
    return openMenuButton (w.window->contentItem ());
  }

private Q_SLOTS:
  void initTestCase ()
  {
    QVERIFY (w.load ());
  }

  /* each test starts with the first level, played for practice, on a
   * wide window */
  void init ()
  {
    w.window->resize (1000, 700);
    if (w.game->paused ())
      w.game->togglePause ();
    w.game->endGame ();
    w.game->practiceLevel (0);
    QTRY_VERIFY (w.game->running ());
    QVERIFY (w.idle ());
    QTRY_VERIFY (w.board ()->hasActiveFocus ());
  }

  /* on a narrow window the statistics are in a panel, which F9 shows and
   * hides, and Escape hides */
  void statisticsPanel ()
  {
    QObject *panel;

    w.window->resize (360, 640);
    panel = findObject ("statsPanel");
    QVERIFY (panel != nullptr);
    QVERIFY (!panel->property ("opened").toBool ());
    /* the page of the game, which holds the panel, takes the narrow
     * layout */
    QTRY_VERIFY (!panel->parent ()->property ("sidebar").toBool ());
    /* without a screen, the window takes keys again a moment after it
     * is resized */
    QTest::qWait (300);

    w.key (Qt::Key_F9);
    QTRY_VERIFY (panel->property ("opened").toBool ());
    w.key (Qt::Key_F9);
    QTRY_VERIFY (!panel->property ("visible").toBool ());

    w.key (Qt::Key_F9);
    QTRY_VERIFY (panel->property ("opened").toBool ());
    w.key (Qt::Key_Escape);
    QTRY_VERIFY (!panel->property ("visible").toBool ());
  }

  /* on a wide window the statistics are beside the board, and F9 does not
   * show the panel */
  void statisticsBeside ()
  {
    QObject *panel = findObject ("statsPanel");

    QVERIFY (panel != nullptr);
    w.key (Qt::Key_F9);
    QTest::qWait (300);
    QVERIFY (!panel->property ("visible").toBool ());
  }

  /* F10 opens the main menu, whose button has the icon of a menu, and
   * Escape closes it */
  void mainMenu ()
  {
    QVERIFY (openMenuButton () == nullptr);

    w.key (Qt::Key_F10);
    QTRY_VERIFY (openMenuButton () != nullptr);

    QCOMPARE (QQmlProperty::read (openMenuButton (), "action.icon.name").toString (),
              QStringLiteral ("application-menu"));

    QObject *menu = openMenuButton ()->property ("menu").value<QObject *> ();

    /* the style is chosen at its top, and the menu stays open */
    for (const char *style : { "dark", "light", "system" })
      {
        QQuickItem *button = nullptr;

        QTRY_VERIFY ((button = w.findItem (QByteArray ("quick-").append (style).constData ())) != nullptr);
        QTRY_VERIFY (button->isVisible () && button->width () > 0);
        QTest::qWait (200);
        QTest::mouseClick (w.window, Qt::LeftButton, Qt::NoModifier,
                           button->mapToScene (QPointF (button->width () / 2, button->height () / 2)).toPoint ());
        QTRY_COMPARE (w.game->themes ()->mode (), QLatin1String (style));
        QVERIFY (menu->property ("visible").toBool ());
      }

    w.key (Qt::Key_Escape);
    QTRY_VERIFY (!menu->property ("visible").toBool ());
  }

  /* the shortcuts of the actions in the menu work while it is closed */
  void menuShortcuts ()
  {
    QVERIFY (w.game->practice ());
    w.key (Qt::Key_N, Qt::ControlModifier);
    QTRY_VERIFY (w.game->running () && !w.game->practice ());
  }

  /* Ctrl+, shows the settings in a window, which are changed there and reset */
  void settings ()
  {
    QObject *button = nullptr;

    w.key (Qt::Key_Comma, Qt::ControlModifier);
    QTRY_VERIFY (findInWindows ("settingsPage") != nullptr);
    /* in a window of their own */
    QQuickWindow *dialog = findInWindows ("settingsPage")->window ();
    QVERIFY (dialog != w.window);
    QCOMPARE (dialog->transientParent (), w.window);
    QVERIFY (QTest::qWaitForWindowActive (dialog));

    QVERIFY (w.game->showActionText ());
    button = findInWindows ("actionTextSetting");
    QVERIFY (button != nullptr);
    QVERIFY (button->property ("checked").toBool ());
    QVERIFY (QMetaObject::invokeMethod (button, "toggle"));
    QVERIFY (QMetaObject::invokeMethod (button, "toggled"));
    QTRY_VERIFY (!w.game->showActionText ());

    /* the restart is offered once another language is chosen */
    QQuickItem *restart = findInWindows ("restartButton");
    QVERIFY (restart != nullptr);
    QVERIFY (!restart->isVisible ());
    w.game->setLanguage (QStringLiteral ("en"));
    QTRY_VERIFY (restart->isVisible ());
    QCOMPARE (findInWindows ("languageSetting")->property ("currentIndex").toInt (), 1);

    /* a theme chosen on the tab of the dark ones colours the window, and
     * is that of the dark style from then on */
    QVERIFY (findInWindows ("settingsTabs")->setProperty ("currentIndex", 1));
    QQuickItem *card = findInWindows ("theme-dracula");
    QVERIFY (card != nullptr);
    QTRY_VERIFY (card->isVisible () && card->width () > 0);
    QVERIFY (QMetaObject::invokeMethod (card, "click"));
    QCOMPARE (w.game->themes ()->current (), QStringLiteral ("dracula"));
    QCOMPARE (w.game->themes ()->mode (), QStringLiteral ("dark"));
    QCOMPARE (QGuiApplication::palette ().color (QPalette::Base), QColor (0x28, 0x2a, 0x36));
    QVERIFY (card->property ("checked").toBool ());
    QVERIFY (w.game->floorSource ().contains (QLatin1String ("default-dark")));
    w.game->themes ()->setMode (QStringLiteral ("light"));
    QCOMPARE (w.game->themes ()->current (), QStringLiteral ("light"));
    QVERIFY (!w.game->floorSource ().contains (QLatin1String ("default-dark")));
    w.game->themes ()->setMode (QStringLiteral ("dark"));
    QCOMPARE (w.game->themes ()->current (), QStringLiteral ("dracula"));
    QVERIFY (findInWindows ("settingsTabs")->setProperty ("currentIndex", 0));
    QTRY_VERIFY (restart->isVisible ());

    w.game->setHighContrast (true);
    w.game->resetSettings ();
    QTRY_VERIFY (!restart->isVisible ());
    QCOMPARE (findInWindows ("languageSetting")->property ("currentIndex").toInt (), 0);
    QVERIFY (button->property ("checked").toBool ());
    QVERIFY (w.game->showActionText ());
    QVERIFY (!w.game->highContrast ());
    QCOMPARE (w.game->themes ()->mode (), QStringLiteral ("system"));
    w.game->themes ()->setMode (QStringLiteral ("dark"));
    QCOMPARE (w.game->themes ()->current (), QStringLiteral ("dark"));
    w.game->themes ()->setMode (QStringLiteral ("system"));

    QTest::keyClick (dialog, Qt::Key_Escape);
    QTRY_VERIFY (findInWindows ("settingsPage") == nullptr);
    /* what a window manager does by itself: the game has the keys again */
    w.window->requestActivate ();
    QVERIFY (QTest::qWaitForWindowActive (w.window));
    QVERIFY (w.game->running ());
    QTRY_VERIFY (w.board ()->hasActiveFocus ());
  }

  /* Ctrl+L shows the level list, and the level chosen in it is played
   * for practice, in place of the list */
  void levelList ()
  {
    QQuickItem *row = nullptr;

    w.key (Qt::Key_L, Qt::ControlModifier);
    QTRY_VERIFY (w.findItem ("levelsPage") != nullptr);
    QTRY_VERIFY ((row = w.findItem ("level-2")) != nullptr);

    /* the row is clicked once the page has slid in, where it stays */
    QPointF place;
    QTRY_VERIFY_WITH_TIMEOUT ([&] () {
                                QPointF now = row->mapToScene (QPointF (row->width () / 2, row->height () / 2));
                                bool still = now == place && row->height () > 0;
                                place = now;
                                QTest::qWait (100);
                                return still;
                              } (), 5000);
    QTest::mouseClick (w.window, Qt::LeftButton, Qt::NoModifier, place.toPoint ());
    QTRY_COMPARE (w.game->levelName (), QStringLiteral ("Methanol"));
    QVERIFY (w.game->practice ());
    QTRY_VERIFY (w.findItem ("levelsPage") == nullptr);
  }

  /* the keyboard shortcuts and About have a window of their own each,
   * which Escape closes */
  void dialogs_data ()
  {
    QTest::addColumn<QKeySequence> ("keys");
    QTest::addColumn<QByteArray> ("page");
    QTest::newRow ("shortcuts") << QKeySequence (Qt::CTRL | Qt::SHIFT | Qt::Key_Slash) << QByteArray ("shortcutsPage");
    QTest::newRow ("about") << QKeySequence (Qt::SHIFT | Qt::Key_F1) << QByteArray ("aboutPage");
  }

  void dialogs ()
  {
    QFETCH (QKeySequence, keys);
    QFETCH (QByteArray, page);

    QTest::keySequence (w.window, keys);
    QTRY_VERIFY (findInWindows (page.constData ()) != nullptr);
    QQuickWindow *dialog = findInWindows (page.constData ())->window ();
    QVERIFY (dialog != w.window);
    QVERIFY (QTest::qWaitForWindowActive (dialog));

    QTest::keyClick (dialog, Qt::Key_Escape);
    QTRY_VERIFY (findInWindows (page.constData ()) == nullptr);
    w.window->requestActivate ();
    QVERIFY (QTest::qWaitForWindowActive (w.window));
  }

  /* Ctrl+W closes the window, as Ctrl+Q does; the last test, since the
   * window does not come back */
  void closeWindow ()
  {
    w.key (Qt::Key_W, Qt::ControlModifier);
    QTRY_VERIFY (!w.window->isVisible ());
  }
};

SANCAR_TEST_MAIN (WindowTest)

#include "test-window.moc"
