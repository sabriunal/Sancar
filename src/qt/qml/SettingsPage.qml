// Sancar -- a puzzle game about atoms and molecules.
// SPDX-License-Identifier: GPL-2.0-or-later

// The settings: the general ones, and the dark and the light themes.
// Whether the window follows the system or is light or dark is chosen in
// the main menu.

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

    // the scroll bar takes room on the right; with the same on the left, the
    // settings are below the tabs
    readonly property real scrollBarWidth: width - flickable.width

    header: Item {
        implicitHeight: tabs.implicitHeight

        Controls.TabBar {
            id: tabs

            // for the tests
            objectName: "settingsTabs"
            // over the settings, which are in the middle of a wide window
            anchors.horizontalCenter: parent.horizontalCenter
            width: Math.min(Kirigami.Units.gridUnit * 30, parent.width)
            // from the top, once the other tab has its place
            onCurrentIndexChanged: Qt.callLater(() => {
                page.flickable.contentY = page.flickable.originY - page.flickable.topMargin
            })

            Controls.TabButton {
                width: tabs.width / tabs.count
                text: i18n("General")
            }
            Repeater {
                model: page.themeGroups

                Controls.TabButton {
                    required property var modelData

                    width: tabs.width / tabs.count
                    text: modelData.title
                }
            }
        }
    }

    // empty where the colour schemes of Breeze are not installed
    readonly property var themeGroups: [
        { title: i18n("Dark Themes"), themes: Game.darkThemes },
        { title: i18n("Light Themes"), themes: Game.lightThemes }
    ].filter(group => group.themes.length > 0)

    ColumnLayout {
        Layout.fillWidth: true
        Layout.leftMargin: page.scrollBarWidth
        spacing: 0
        visible: tabs.currentIndex === 0

        FormCard.FormCard {
            maximumWidth: tabs.width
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
            maximumWidth: tabs.width
            title: i18n("Appearance")
        }
        FormCard.FormCard {
            maximumWidth: tabs.width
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
            maximumWidth: tabs.width
            Layout.topMargin: Kirigami.Units.largeSpacing * 2

            FormCard.FormButtonDelegate {
                // for the tests
                objectName: "resetSettings"
                text: i18n("Reset Settings…")
                icon.name: "edit-reset"
                onClicked: resetDialog.open()
            }
        }
    }

    Repeater {
        model: page.themeGroups

        ColumnLayout {
            id: group

            required property int index
            required property var modelData

            Layout.fillWidth: true
            Layout.leftMargin: page.scrollBarWidth
            spacing: 0
            visible: tabs.currentIndex === index + 1

            FormCard.FormCard {
                maximumWidth: tabs.width
                Layout.topMargin: Kirigami.Units.largeSpacing

                GridLayout {
                    Layout.fillWidth: true
                    Layout.margins: Kirigami.Units.largeSpacing
                    columns: Math.max(1, Math.floor(width / (Kirigami.Units.gridUnit * 8)))
                    columnSpacing: Kirigami.Units.largeSpacing
                    rowSpacing: Kirigami.Units.largeSpacing
                    uniformCellWidths: true

                    Repeater {
                        model: group.modelData.themes

                        ThemeCard {
                            required property var modelData

                            // for the tests
                            objectName: "theme-" + modelData.value
                            Layout.fillWidth: true
                            theme: modelData
                            checked: Game.colorTheme === modelData.value
                            onClicked: Game.colorTheme = modelData.value
                        }
                    }
                }
            }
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
