import QtQuick 2.15
import QtQuick.Controls 2.15

Rectangle {
    id: root
    width: 800
    height: 400
    color: "#1a1a2e"

    signal danmuSendRequested(string text)

    property int danmuCount: 0
    property int maxDanmuOnScreen: 10

    ListModel {
        id: danmuModel
    }

    function addDanmu(text) {
        var colors = ["#ff6b6b", "#4ecdc4", "#ffe66d", "#95e1d3", "#f38181", "#aa96da", "#fcbad3"]
        var color = colors[Math.floor(Math.random() * colors.length)]
        var fontSize = 14 + Math.floor(Math.random() * 8)
        var track = Math.floor(Math.random() * 5)
        var duration = 8000 + Math.random() * 4000

        danmuModel.append({
            text: text,
            color: color,
            fontSize: fontSize,
            track: track,
            duration: duration,
            id: danmuCount++
        })
    }

    function clearDanmu() {
        danmuModel.clear()
    }

    Repeater {
        model: danmuModel
        delegate: Item {
            id: danmuItem
            property real startX: root.width
            property real currentX: root.width
            property real targetY: model.track * 40 + 20

            Text {
                id: danmuText
                x: danmuItem.currentX
                text: model.text
                color: model.color
                font.pixelSize: model.fontSize
                anchors.top: danmuItem.top
                anchors.topMargin: targetY
            }

            Behavior on currentX {
                NumberAnimation {
                    duration: model.duration
                    easing.type: Easing.Linear
                }
            }

            Component.onCompleted: {
                currentX = root.width
                currentX = -danmuText.width - 20
            }

            onCurrentXChanged: {
                if (currentX < -danmuText.width - 20) {
                    danmuModel.remove(index)
                }
            }
        }
    }
}