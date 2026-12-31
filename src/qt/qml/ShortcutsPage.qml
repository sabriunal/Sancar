// Sancar -- a puzzle game about atoms and molecules.
// SPDX-License-Identifier: GPL-2.0-or-later

// The keyboard shortcuts.

import QtQuick
import QtQuick.Controls as Controls
import QtQuick.Layouts
import org.kde.kirigami as Kirigami
import org.kde.kirigamiaddons.formcard as FormCard
import io.github.sabriunal.Sancar

FormCard.FormCardPage {
    id: page

    // the window the page is shown in
    readonly property Window dialog: Window.window

    title: i18n("_Keyboard Shortcuts").replace("_", "")

    readonly property var sections: [
        {
            title: i18nc("shortcut window", "Game"),
            shortcuts: [
                [i18nc("shortcut window", "New game"), ["Ctrl+N"]],
                [i18nc("shortcut window", "Pause or continue the game"), ["Ctrl+P", "Pause"]],
                [i18nc("shortcut window", "Select level"), ["Ctrl+L"]],
                [i18nc("shortcut window", "Undo move"), ["Ctrl+Z"]],
                [i18nc("shortcut window", "Redo move"), ["Ctrl+Shift+Z", "Ctrl+Y"]],
                [i18nc("shortcut window", "Show or hide the statistics"), ["F9"]]
            ]
        },
        {
            title: i18nc("shortcut window", "Play with keyboard"),
            shortcuts: [
                [i18nc("shortcut window", "Move the cursor or the selected atom"), ["Left", "Up", "Right", "Down"]],
                [i18nc("shortcut window", "Go to the next or the previous atom"), ["Tab", "Shift+Tab"]],
                [i18nc("shortcut window", "Select or release an atom"), ["Return", "Space"]],
                [i18nc("shortcut window", "Release the selected atom"), ["Esc"]]
            ]
        },
        {
            title: i18nc("shortcut window", "General"),
            shortcuts: [
                [i18nc("shortcut window", "Toggle main menu"), ["F10"]],
                [i18nc("shortcut window", "Toggle fullscreen"), ["F11"]],
                [i18n("Settings"), ["Ctrl+,"]],
                [i18nc("shortcut window", "Keyboard shortcuts"), ["Ctrl+?"]],
                [i18nc("shortcut window", "About"), ["Shift+F1"]],
                [i18nc("shortcut window", "Close window"), ["Ctrl+W"]],
                [i18nc("shortcut window", "Quit"), ["Ctrl+Q"]]
            ]
        }
    ]

    Repeater {
        model: page.sections

        delegate: ColumnLayout {
            id: section

            required property var modelData

            Layout.fillWidth: true
            spacing: 0

            FormCard.FormHeader {
                title: section.modelData.title
            }
            FormCard.FormCard {
                Repeater {
                    model: section.modelData.shortcuts

                    delegate: FormCard.FormTextDelegate {
                        id: shortcut

                        required property var modelData

                        text: modelData[0]
                        trailing: Controls.Label {
                            text: shortcut.modelData[1].map(keys => Game.keyText(keys)).join(" / ")
                            color: Kirigami.Theme.disabledTextColor
                        }
                    }
                }
            }
        }
    }
}
