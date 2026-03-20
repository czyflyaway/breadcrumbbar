import QtQuick 2.12
import QtQuick.Controls 2.12
import QtQuick.Layouts 1.12

Item {
    id: root
    // External actions (handled by Widget/C++).
    signal openRequested(string path, string name, string type)
    signal shareRequested(string path, string name, string type)

    // ---- Column layout (header and rows must match) ----
    property int leftRightMargin: 10
    property int nameIconWidth: 22
    property int rowHeight: 38

    // Flexible columns use RowLayout with fixed widths for time/size/button areas.
    property int timeColPreferredWidth: 170
    property int sizeColPreferredWidth: 140
    property int shareBtnPreferredWidth: 56
    property int menuBtnPreferredWidth: 44

    // ---- File type mapping (used for menu differences + signal payload) ----
    function fileTypeFromExtension(ext) {
        var e = (ext || "").toLowerCase()
        if (["png", "jpg", "jpeg", "gif", "bmp", "webp", "svg"].indexOf(e) >= 0)
            return "image"
        if (["mp4", "mkv", "avi", "mov", "wmv", "flv", "webm"].indexOf(e) >= 0)
            return "video"
        if (["mp3", "wav", "aac", "flac", "ogg", "m4a"].indexOf(e) >= 0)
            return "audio"
        if (["pdf", "txt", "md", "doc", "docx", "rtf", "xls", "xlsx", "ppt", "pptx", "csv"].indexOf(e) >= 0)
            return "document"
        if (["zip", "rar", "7z", "tar", "gz", "tgz", "bz2"].indexOf(e) >= 0)
            return "archive"
        if (["exe", "msi", "bat", "cmd", "com"].indexOf(e) >= 0)
            return "executable"
        return "other"
    }

    function openLabelFromType(type) {
        // Keep menu item content containing "打开" while still differentiating by file type.
        if (type === "folder") return "\u6253\u5f00"
        if (type === "image") return "\u6253\u5f00\u56fe\u7247"
        if (type === "video") return "\u6253\u5f00\u5e76\u64ad\u653e"
        if (type === "audio") return "\u6253\u5f00\u5e76\u64ad\u653e"
        if (type === "document") return "\u6253\u5f00\u6587\u6863"
        if (type === "archive") return "\u6253\u5f00\u538b\u7f29\u5305"
        if (type === "executable") return "\u6253\u5f00\u5e76\u8fd0\u884c"
        return "打开"
    }

    function formatBytes(bytes) {
        if (bytes === undefined || bytes === null) return ""
        var n = Number(bytes)
        if (!isFinite(n)) return ""
        if (n < 1024) return n + " B"
        var units = ["KB", "MB", "GB", "TB"]
        var u = -1
        while (n >= 1024 && u < units.length - 1) {
            n /= 1024
            u++
        }
        var digits = n < 10 ? 1 : 0
        return n.toFixed(digits) + " " + units[u]
    }

    // ---- Context menu state (single menu instance) ----
    property string ctxPath: ""
    property string ctxName: ""
    property string ctxType: ""

    function setContext(path, name, type) {
        ctxPath = path
        ctxName = name
        ctxType = type
    }

    Rectangle {
        anchors.fill: parent
        color: "white"
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        // ---- Table header ----
        Rectangle {
            Layout.fillWidth: true
            height: 34
            color: "#FFFFFF"
            border.color: "#EEEEEE"

            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: leftRightMargin
                anchors.rightMargin: leftRightMargin
                spacing: 10

                // "全部类型" (aligned with file name area; icon placeholder included)
                Row {
                    Layout.fillWidth: true
                    height: parent.height
                    spacing: 10
                    Item { width: nameIconWidth; height: 1 } // placeholder for icon column
                    Text {
                        text: "\u5168\u90e8\u7c7b\u578b"
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        font.pixelSize: 12
                        color: "#666"
                        elide: Text.ElideRight
                    }
                }

                Text {
                    text: "\u6700\u8fd1\u4fee\u6539"
                    Layout.preferredWidth: timeColPreferredWidth
                    verticalAlignment: Text.AlignVCenter
                    font.bold: true
                    font.pixelSize: 12
                    color: "#666"
                    horizontalAlignment: Text.AlignLeft
                    elide: Text.ElideRight
                }

                Text {
                    text: "\u6587\u4ef6\u5927\u5c0f"
                    Layout.preferredWidth: sizeColPreferredWidth
                    verticalAlignment: Text.AlignVCenter
                    font.bold: true
                    font.pixelSize: 12
                    color: "#666"
                    horizontalAlignment: Text.AlignLeft
                    elide: Text.ElideRight
                }

                // Share button column (empty header cell)
                Item { Layout.preferredWidth: shareBtnPreferredWidth; height: 1 }

                // Dropdown button column (empty header cell)
                Item { Layout.preferredWidth: menuBtnPreferredWidth; height: 1 }
            }
        }

        ListView {
            id: list
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true
            model: navigator ? navigator.dirModel : null
            spacing: 0

            delegate: Item {
                width: list.width
                height: rowHeight

                property string fileExt: {
                    var n = name || ""
                    var idx = n.lastIndexOf(".")
                    if (idx >= 0 && idx < n.length - 1)
                        return n.substring(idx + 1).toLowerCase()
                    return ""
                }
                property string fileType: isDir ? "folder" : fileTypeFromExtension(fileExt)

                // Fallback visuals only; later you can replace file icons.
                property string iconText: isDir ? "\uD83D\uDCC1" : "\uD83D\uDCC4"

                Timer {
                    id: singleClickTimer
                    interval: 220
                    repeat: false
                    onTriggered: {
                        if (isDir) {
                            navigator.openPath(path)
                        } else {
                            root.openRequested(path, name, fileType)
                        }
                    }
                }

                Rectangle {
                    anchors.fill: parent
                    color: mouse.containsMouse ? "#F5F7FF" : "transparent"
                }

                RowLayout {
                    anchors.fill: parent
                    anchors.leftMargin: leftRightMargin
                    anchors.rightMargin: leftRightMargin
                    spacing: 10

                    // Name column (icon + filename)
                    Item {
                        Layout.fillWidth: true
                        height: parent.height

                        RowLayout {
                            anchors.fill: parent
                            spacing: 10

                            Text {
                                Layout.preferredWidth: nameIconWidth
                                text: iconText
                                font.pixelSize: 12
                                horizontalAlignment: Text.AlignHCenter
                                verticalAlignment: Text.AlignVCenter
                                color: "#222"
                            }

                            Item {
                                Layout.fillWidth: true
                                height: parent.height

                                Text {
                                    id: nameText
                                    anchors.left: parent.left
                                    anchors.right: parent.right
                                    anchors.verticalCenter: parent.verticalCenter
                                    text: name
                                    font.pixelSize: 12
                                    verticalAlignment: Text.AlignVCenter
                                    elide: Text.ElideRight
                                    color: "#222"
                                }

                                MouseArea {
                                    anchors.fill: parent
                                    // Start a delayed single-click action; cancel it on double-click.
                                    onClicked: {
                                        singleClickTimer.stop()
                                        singleClickTimer.start()
                                    }
                                }
                            }
                        }
                    }

                    // Modified time column
                    Text {
                        Layout.preferredWidth: timeColPreferredWidth
                        text: lastModified ? Qt.formatDateTime(new Date(lastModified), "yyyy-MM-dd HH:mm") : ""
                        verticalAlignment: Text.AlignVCenter
                        font.pixelSize: 12
                        color: "#333"
                        horizontalAlignment: Text.AlignLeft
                        elide: Text.ElideRight
                    }

                    // Size column
                    Text {
                        Layout.preferredWidth: sizeColPreferredWidth
                        text: isDir ? "" : formatBytes(sizeBytes)
                        verticalAlignment: Text.AlignVCenter
                        font.pixelSize: 12
                        color: "#333"
                        horizontalAlignment: Text.AlignLeft
                        elide: Text.ElideRight
                    }

                    // Share button column
                    ToolButton {
                        Layout.preferredWidth: shareBtnPreferredWidth
                        height: parent.height
                        text: "\u5206\u4eab"
                        onClicked: {
                            root.shareRequested(path, name, fileType)
                        }
                    }

                    // Dropdown menu button column
                    ToolButton {
                        Layout.preferredWidth: menuBtnPreferredWidth
                        height: parent.height
                        text: "\u25BE"
                        onClicked: {
                            // Keep menu content consistent with right-click.
                            setContext(path, name, fileType)
                            // Use window/global coordinates so QQuickWidget popup works reliably.
                            var p = dropdownBtn.mapToItem(null, 0, dropdownBtn.height)
                            contextMenu.popup(p.x, p.y)
                        }

                        // id used for mapToItem above
                        id: dropdownBtn
                    }
                }

                // Right-click area: allow left-click to reach inner controls (share/dropdown/name).
                MouseArea {
                    id: rightMouse
                    anchors.fill: parent
                    hoverEnabled: true
                    acceptedButtons: Qt.RightButton

                    onPressed: {
                        setContext(path, name, fileType)
                        // Use window/global coordinates so QQuickWidget popup works reliably.
                        var p = rightMouse.mapToItem(null, rightMouse.x, rightMouse.y)
                        contextMenu.popup(p.x, p.y)
                    }
                }

                // Double-click area (left button): open/enter.
                // Keep event propagation so it doesn't steal clicks from ToolButton/name MouseArea.
                MouseArea {
                    id: dblMouse
                    anchors.fill: parent
                    acceptedButtons: Qt.LeftButton
                    hoverEnabled: false
                    enabled: false
                    // Ensure double-click works without stealing single-clicks from children.
                    propagateComposedEvents: true
                    onPressed: {
                        // Do not accept the press, so inner controls (share/dropdown/name) can receive click.
                        mouse.accepted = false
                    }

                    onDoubleClicked: {
                        // Cancel pending single-click and perform open action.
                        singleClickTimer.stop()
                        if (isDir) {
                            navigator.openPath(path)
                        } else {
                            root.openRequested(path, name, fileType)
                        }
                    }
                }

                // Use TapHandler for double-tap so it doesn't interfere with single-click MouseAreas.
                TapHandler {
                    acceptedButtons: Qt.LeftButton
                    onDoubleTapped: {
                        singleClickTimer.stop()
                        if (isDir) {
                            navigator.openPath(path)
                        } else {
                            root.openRequested(path, name, fileType)
                        }
                    }
                }
            }
        }
    }

    // ---- Context menu ----
    Menu {
        id: contextMenu

        MenuItem {
            text: "\u5206\u4eab"
            onTriggered: root.shareRequested(ctxPath, ctxName, ctxType)
        }

        MenuItem {
            id: openMenuItem
            text: openLabelFromType(ctxType)
            onTriggered: {
                if (ctxType === "folder") {
                    navigator.openPath(ctxPath)
                } else {
                    root.openRequested(ctxPath, ctxName, ctxType)
                }
            }
        }
    }
}

