// Sancar -- a puzzle game about atoms and molecules.
// SPDX-License-Identifier: GPL-2.0-or-later

// The first entry of the main menu: round buttons to follow the style of
// the system, or to be light or dark. The menu stays open, so that the
// change is seen.

import QtQuick
import QtQuick.Controls as Controls
import org.kde.kirigami as Kirigami
import io.github.sabriunal.Sancar

Kirigami.Action {
    displayComponent: Item {
        id: item

        readonly property real buttonSize: Kirigami.Units.gridUnit * 2.25

        implicitWidth: 3 * buttonSize + 4 * Kirigami.Units.gridUnit
        implicitHeight: row.implicitHeight + 2 * Kirigami.Units.largeSpacing

        Row {
            id: row

            anchors.centerIn: parent
            // the menu may be too narrow for the whole space
            spacing: Math.min(Kirigami.Units.gridUnit, (item.width - 3 * item.buttonSize) / 4)

            Repeater {
                // the colours are those of the lists of Breeze
                model: [
                    { style: "system", name: i18n("Follow System"), colors: ["#ffffff", "#141618"] },
                    { style: "light", name: i18n("Light"), colors: ["#ffffff"] },
                    { style: "dark", name: i18n("Dark"), colors: ["#141618"] }
                ]

                delegate: Controls.AbstractButton {
                    id: button

                    required property var modelData

                    // for the tests
                    objectName: "style-" + modelData.style
                    implicitWidth: item.buttonSize
                    implicitHeight: implicitWidth
                    text: modelData.name
                    hoverEnabled: true
                    checked: Game.style === modelData.style
                    onClicked: Game.style = modelData.style
                    Accessible.role: Accessible.RadioButton
                    Accessible.checkable: true
                    Accessible.checked: checked

                    Controls.ToolTip.text: text
                    Controls.ToolTip.visible: hovered
                    Controls.ToolTip.delay: Kirigami.Units.toolTipDelay

                    contentItem: Item {
                        Canvas {
                            anchors.fill: parent
                            onPaint: {
                                const colors = button.modelData.colors
                                const context = getContext("2d")
                                const middle = width / 2
                                context.reset()
                                context.fillStyle = colors[0]
                                context.beginPath()
                                context.arc(middle, middle, middle - 1, 0, 2 * Math.PI)
                                context.fill()
                                if (colors.length > 1) { // the lower right half
                                    context.fillStyle = colors[1]
                                    context.beginPath()
                                    context.arc(middle, middle, middle - 1, -Math.PI / 4, Math.PI * 3 / 4)
                                    context.fill()
                                }
                            }
                        }
                        Rectangle {
                            readonly property bool stands: button.checked || button.visualFocus || button.hovered

                            anchors.fill: parent
                            radius: width / 2
                            color: "transparent"
                            border.width: button.checked || button.visualFocus ? 2 : 1
                            border.color: stands ? Kirigami.Theme.highlightColor
                                : Kirigami.ColorUtils.linearInterpolation(
                                    Kirigami.Theme.backgroundColor, Kirigami.Theme.textColor, 0.3)
                        }
                        Rectangle {
                            visible: button.checked
                            anchors.right: parent.right
                            anchors.bottom: parent.bottom
                            width: Kirigami.Units.iconSizes.small
                            height: width
                            radius: width / 2
                            color: Kirigami.Theme.highlightColor

                            Kirigami.Icon {
                                anchors.fill: parent
                                anchors.margins: 2
                                source: "checkmark"
                                isMask: true
                                color: Kirigami.Theme.highlightedTextColor
                            }
                        }
                    }
                }
            }
        }
    }
}
