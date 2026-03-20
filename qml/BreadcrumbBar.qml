import QtQuick 2.12
import QtQuick.Controls 2.12
import QtQuick.Layouts 1.12

Item {
    id: root
    implicitHeight: 40
    implicitWidth: 300
    property var crumbs: (navigator && navigator.crumbs) ? navigator.crumbs : []
    // Ensure CJK glyphs render consistently across systems.
    property string cjkFontFamily: "Microsoft YaHei"

    Rectangle {
        anchors.fill: parent
        color: "#F7F7F7"
        border.color: "#E4E4E4"
    }

    RowLayout {
        anchors.fill: parent
        anchors.margins: 8
        spacing: 6

        ToolButton {
            id: backButton
            visible: navigator && navigator.canGoBack
            text: "\u2190"
            font.pixelSize: 16
            font.family: root.cjkFontFamily
            onClicked: navigator.goUp()
        }

        Text {
            id: pipeText
            visible: backButton.visible
            text: "|"
            font.pixelSize: 13
            font.family: root.cjkFontFamily
            color: "#888"
            verticalAlignment: Text.AlignVCenter
            padding: 4
        }

        Flickable {
            Layout.fillWidth: true
            Layout.preferredHeight: 28
            contentWidth: crumbRow.width
            contentHeight: crumbRow.height
            clip: true
            interactive: false

            Row {
                id: crumbRow
                anchors.verticalCenter: parent.verticalCenter
                spacing: 0

                Repeater {
                    model: crumbs.length
                    delegate: Row {
                        spacing: 0

                        ToolButton {
                            text: crumbs[index]
                            font.pixelSize: 13
                            font.bold: index === crumbs.length - 1
                            padding: 4
                            font.family: root.cjkFontFamily
                            onClicked: navigator.activateCrumb(index)
                        }

                        Text {
                            visible: index < crumbs.length - 1
                            text: ">"
                            font.pixelSize: 13
                            font.family: root.cjkFontFamily
                            color: "#888"
                            verticalAlignment: Text.AlignVCenter
                            padding: 4
                        }
                    }
                }
            }
        }

        ToolButton {
            id: refreshButton
            text: "\u5237\u65b0"
            font.family: root.cjkFontFamily
            onClicked: navigator && navigator.refresh()
        }
    }
}

