// Sancar -- a puzzle game about atoms and molecules.
// SPDX-License-Identifier: GPL-2.0-or-later

// The settings. The style is chosen in the main menu.

import QtQuick
import QtQuick.Controls as Controls
import QtQuick.Layouts
import org.kde.kirigami as Kirigami
import org.kde.kirigamiaddons.formcard as FormCard
import io.github.sabriunal.Sancar

FormCard.FormCardPage {
    id: page

    title: i18n("Settings")

    data: Kirigami.PromptDialog {
        id: resetDialog

        // for the tests
        objectName: "resetDialog"
        title: i18n("Reset Settings")
        subtitle: i18n("Do you want to set all settings back to how they were at first, including the style and the language? The scores, the saved game and the finished levels stay.")
        standardButtons: Kirigami.Dialog.Cancel
        customFooterActions: Kirigami.Action {
            text: i18n("Reset")
            icon.name: "edit-reset"
            onTriggered: {
                resetDialog.close()
                Game.resetSettings()
            }
        }
    }

    FormCard.FormCard {
        Layout.topMargin: Kirigami.Units.largeSpacing

        FormCard.FormComboBoxDelegate {
            id: languageSetting

            function showChosen() {
                currentIndex = Math.max(0, indexOfValue(Game.language))
            }

            // for the tests
            objectName: "languageSetting"
            text: i18n("Language")
            displayMode: FormCard.FormComboBoxDelegate.ComboBox
            textRole: "text"
            valueRole: "value"
            model: Game.languages
            Component.onCompleted: showChosen()
            onActivated: Game.language = currentValue
        }
        FormCard.FormButtonDelegate {
            // for the tests
            objectName: "restartButton"
            visible: Game.languageNeedsRestart
            text: i18n("Restart Now")
            description: i18n("The language changes when Sancar starts again. A game played for points is saved, and can be continued then.")
            icon.name: "system-reboot"
            onClicked: Game.restart()
        }
    }

    FormCard.FormHeader {
        title: i18n("Appearance")
    }
    FormCard.FormCard {
        FormCard.FormSwitchDelegate {
            id: actionTextSetting

            // for the tests
            objectName: "actionTextSetting"
            text: i18n("Show text beside the icons")
            description: i18n("For the buttons of the tool bar")
            checked: Game.showActionText
            onToggled: Game.showActionText = checked
        }
        FormCard.FormDelegateSeparator {}
        FormCard.FormSwitchDelegate {
            id: contrastSetting

            text: i18n("High Contrast")
            description: i18n("For the board")
            checked: Game.highContrast
            onToggled: Game.highContrast = checked
        }
    }

    FormCard.FormCard {
        Layout.topMargin: Kirigami.Units.largeSpacing * 2

        FormCard.FormButtonDelegate {
            // for the tests
            objectName: "resetSettings"
            text: i18n("Reset Settings…")
            icon.name: "edit-reset"
            onClicked: resetDialog.open()
        }
    }

    // a setting no longer follows Game once it was changed here
    Connections {
        target: Game
        function onSettingsChanged() {
            languageSetting.showChosen()
            actionTextSetting.checked = Game.showActionText
        }
        function onAppearanceChanged() {
            contrastSetting.checked = Game.highContrast
        }
    }
}
