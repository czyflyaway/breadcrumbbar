import QtQuick 2.12
import QtQuick.Controls 2.12
import QtQuick.Layouts 1.12

Item {
    id: root

    // Fixed sidebar width for a stable breadcrumb measurement.
    width: 220
    implicitWidth: 220

    Rectangle {
        anchors.fill: parent
        color: "#F3F3F3"
        border.color: "#E6E6E6"
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        Rectangle {
            Layout.fillWidth: true
            height: 40
            color: "#F7F7F7"
            border.color: "#E4E4E4"

            RowLayout {
                anchors.fill: parent
                anchors.margins: 8
                spacing: 8

                Text {
                    text: "\u672c\u5730"
                    font.pixelSize: 13
                    color: "#333"
                    Layout.fillWidth: true
                    verticalAlignment: Text.AlignVCenter
                }

                ToolButton {
                    id: expandBtn
                    text: navigator && navigator.placesExpanded ? "\u25BC" : "\u25B6"
                    onClicked: navigator.togglePlacesExpanded()
                }
            }
        }

        // Collapsible place list
        Rectangle {
            Layout.fillWidth: true
            color: "#F3F3F3"
            visible: navigator && navigator.placesExpanded
            clip: true
            Layout.fillHeight: true
            Layout.preferredHeight: visible ? Math.max(0, placesList.contentHeight) : 0

            ListView {
                id: placesList
                anchors.fill: parent
                clip: true
                model: navigator ? navigator.places : 0
                delegate: Item {
                    width: root.width
                    height: 36

                    Rectangle {
                        anchors.fill: parent
                        color: (navigator && navigator.activePlace === modelData) ? "#DDE6FF" : "transparent"
                    }

                    Row {
                        anchors.fill: parent
                        anchors.leftMargin: 12
                        spacing: 10
                        Text {
                            text: modelData
                            font.pixelSize: 13
                            color: "#333"
                            verticalAlignment: Text.AlignVCenter
                        }
                    }

                    MouseArea {
                        anchors.fill: parent
                        onClicked: navigator.openPlace(index)
                    }
                }
            }
        }
    }
}

