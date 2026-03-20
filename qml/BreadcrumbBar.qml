import QtQuick 2.12
import QtQuick.Controls 2.12
import QtQuick.Layouts 1.12

Item {
    id: root
    height: 40

    property var crumbs: (navigator && navigator.crumbs) ? navigator.crumbs : []
    property int visibleStart: 0

    readonly property int hPad: 10
    readonly property int gap: 6

    Rectangle {
        anchors.fill: parent
        color: "#F7F7F7"
        border.color: "#E4E4E4"
    }

    FontMetrics { id: fm; font: crumbFont }
    readonly property font crumbFont: Qt.font({ family: "Segoe UI", pixelSize: 13 })

    function crumbText(i) {
        if (i < 0 || i >= crumbs.length) return ""
        return crumbs[i]
    }

    function measureCrumb(i) {
        // text width + paddings for "button-like" area
        return fm.boundingRect(crumbText(i)).width + 14
    }

    function measureSep() {
        return fm.boundingRect("/").width + 8
    }

    function measureEllipsis() {
        return fm.boundingRect("...").width + 18 + measureSep()
    }

    function recomputeVisibleStart() {
        var avail = root.width - backButton.implicitWidth - (hPad * 2) - gap
        if (avail <= 0 || crumbs.length === 0) {
            visibleStart = 0
            return
        }

        var sepW = measureSep()
        var start = crumbs.length - 1
        var used = measureCrumb(crumbs.length - 1)

        while (start > 0) {
            var nextUsed = used + sepW + measureCrumb(start - 1)
            if (nextUsed > avail) break
            used = nextUsed
            start -= 1
        }

        if (start > 0) {
            // Need room for ellipsis + separator.
            var withEllipsis = used + measureEllipsis()
            while (start < crumbs.length - 1 && withEllipsis > avail) {
                // drop one more from the front
                start += 1
                used = used - (sepW + measureCrumb(start - 1))
                withEllipsis = used + measureEllipsis()
            }
        }

        visibleStart = start
    }

    onWidthChanged: recomputeVisibleStart()
    onCrumbsChanged: recomputeVisibleStart()

    RowLayout {
        anchors.fill: parent
        anchors.margins: hPad
        spacing: gap

        ToolButton {
            id: backButton
            text: "\u2190"
            font.pixelSize: 16
            onClicked: navigator.goUp()
        }

        Item { Layout.fillWidth: true; Layout.fillHeight: true
            Row {
                id: crumbRow
                anchors.verticalCenter: parent.verticalCenter
                spacing: 0

                // Ellipsis when truncated.
                Row {
                    visible: visibleStart > 0
                    spacing: 0
                    ToolButton {
                        text: "..."
                        font: crumbFont
                        padding: 4
                        onClicked: {} // display-only per requirement
                    }
                    Text {
                        text: "/"
                        font: crumbFont
                        color: "#888"
                        verticalAlignment: Text.AlignVCenter
                        padding: 4
                    }
                }

                Repeater {
                    model: crumbs.length
                    delegate: Row {
                        visible: index >= visibleStart
                        spacing: 0
                        ToolButton {
                            text: crumbs[index]
                            font: crumbFont
                            padding: 4
                            onClicked: navigator.activateCrumb(index)
                        }
                        Text {
                            visible: index < crumbs.length - 1
                            text: "/"
                            font: crumbFont
                            color: "#888"
                            verticalAlignment: Text.AlignVCenter
                            padding: 4
                        }
                    }
                }
            }
        }
    }
}

