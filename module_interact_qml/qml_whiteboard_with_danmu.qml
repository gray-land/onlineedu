import QtQuick 2.15
import QtQuick.Controls 2.15

Rectangle {
    id: root
    width: 800
    height: 600
    color: "#f5f5f5"

    signal danmuSendRequested(string text)
    signal whiteboardDataChanged(string data)

    function addDanmu(text) {
        danmuArea.addDanmu(text)
    }

    Rectangle {
        id: danmuArea
        anchors.top: parent.top
        anchors.left: parent.left
        anchors.right: parent.right
        height: 150
        color: "#ffffff"

        Text {
            text: "弹幕区域 (点击发送按钮测试)"
            color: "#00ff00"
            font.pixelSize: 18
            anchors.top: parent.top
            anchors.left: parent.left
            anchors.margins: 10
        }

        ListModel {
            id: danmuModel
        }

        function addDanmu(text) {
            var colors = ["#ff6b6b", "#4ecdc4", "#ffe66d", "#95e1d3"]
            var color = colors[danmuModel.count % colors.length]
            var track = danmuModel.count % 3

            danmuModel.append({
                text: text,
                color: color,
                track: track,
                id: Date.now()
            })
        }

        Item {
            anchors.fill: parent

            Repeater {
                model: danmuModel
                delegate: Text {
                    text: model.text
                    color: model.color
                    font.pixelSize: 24
                    font.bold: true
                    x: currentX
                    y: model.track * 50 + 20

                    property real currentX: danmuArea.width

                    Behavior on currentX {
                        NumberAnimation {
                            duration: 8000
                            easing.type: Easing.Linear
                        }
                    }

                    Component.onCompleted: {
                        currentX = danmuArea.width
                        currentX = -width - 50
                    }
                }
            }
        }
    }

    Canvas {
        id: canvas
        anchors.top: danmuArea.bottom
        anchors.bottom: parent.bottom
        anchors.left: parent.left
        anchors.right: parent.right
        onPaint: {
            var ctx = getContext("2d")
            ctx.fillStyle = "#ffffff"
            ctx.fillRect(0, 0, width, height)
        }
    }
}