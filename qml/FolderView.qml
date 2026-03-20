import QtQuick 2.12
import QtQuick.Controls 2.12
import QtQuick.Layouts 1.12

Item {
    id: root

    Rectangle {
        anchors.fill: parent
        color: "white"
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        // Optional: show current path
        Rectangle {
            Layout.fillWidth: true
            height: 30
            color: "#FFFFFF"
            border.color: "#EEEEEE"
            Text {
                anchors.verticalCenter: parent.verticalCenter
                anchors.left: parent.left
                anchors.leftMargin: 10
                text: navigator ? navigator.currentPath : ""
                elide: Text.ElideRight
                width: parent.width - 20
                font.pixelSize: 12
                color: "#666"
            }
        }

        ListView {
            id: list
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true
            model: navigator ? navigator.dirModel : null

            delegate: Item {
                width: list.width
                height: 38

                Rectangle {
                    anchors.fill: parent
                    color: mouse.containsMouse ? "#F5F7FF" : "transparent"
                }

                Row {
                    anchors.fill: parent
                    anchors.leftMargin: 10
                    anchors.rightMargin: 10
                    spacing: 10
                    Text {
                        width: 18
                        text: isDir ? "\uD83D\uDCC1" : "\uD83D\uDCC4"
                        verticalAlignment: Text.AlignVCenter
                    }
                    Text {
                        text: name
                        verticalAlignment: Text.AlignVCenter
                        elide: Text.ElideRight
                        width: parent.width - 60
                    }
                }

                MouseArea {
                    id: mouse
                    anchors.fill: parent
                    hoverEnabled: true
                    onClicked: {
                        if (isDir) {
                            navigator.openPath(path)
                        }
                    }
                }
            }
        }
    }
}

