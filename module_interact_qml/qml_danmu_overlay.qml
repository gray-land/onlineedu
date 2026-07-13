import QtQuick 2.15
import QtQuick.Controls 2.15

Rectangle {
    id: root
    color: "transparent"

    property bool danmuVisible: true
    property int danmuCount: 0
    property int maxTracks: 4

    signal danmuSendRequested(string text)

    ListModel {
        id: danmuModel
    }

    function addDanmu(text, nickname) {
        if (!root.danmuVisible) return

        var displayText = nickname ? (nickname + ": " + text) : text
        var colors = ["#ffffff", "#ff6b6b", "#4ecdc4", "#ffe66d", "#95e1d3", "#f38181", "#aa96da", "#fcbad3"]
        var color = colors[danmuCount % colors.length]
        var fontSize = 18
        var track = danmuCount % maxTracks
        var trackHeight = root.height / maxTracks
        var yPos = track * trackHeight + trackHeight / 3

        danmuModel.append({
            text: displayText,
            color: color,
            fontSize: fontSize,
            yPos: yPos,
            id: danmuCount++
        })
    }

    function toggleDanmu() {
        root.danmuVisible = !root.danmuVisible
        if (!root.danmuVisible) {
            danmuModel.clear()
        }
    }

    function clearDanmu() {
        danmuModel.clear()
    }

    // 弹幕只在顶端10%区域显示
    Rectangle {
        id: danmuClipArea
        anchors.top: parent.top
        anchors.left: parent.left
        anchors.right: parent.right
        height: parent.height * 0.10
        color: "transparent"
        clip: true
        visible: root.danmuVisible

        Item {
            anchors.fill: parent

            Repeater {
                model: danmuModel
                delegate: Text {
                    text: model.text
                    color: model.color
                    font.pixelSize: model.fontSize
                    font.bold: true
                    y: Math.min(model.yPos, danmuClipArea.height - font.pixelSize - 2)
                    x: currentX

                    property real currentX: danmuClipArea.width
                    property real targetX: -width - 20

                    Behavior on currentX {
                        NumberAnimation {
                            duration: 10000
                            easing.type: Easing.Linear
                        }
                    }

                    Component.onCompleted: {
                        currentX = danmuClipArea.width
                        currentX = targetX
                    }

                    onCurrentXChanged: {
                        if (currentX < targetX + 10) {
                            var idx = danmuModel.count - 1
                            // Remove completed danmu
                            for (var i = 0; i < danmuModel.count; i++) {
                                if (danmuModel.get(i).id === model.id) {
                                    danmuModel.remove(i)
                                    break
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
