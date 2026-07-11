import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Dialogs 1.3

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
        color: "#000000"

        Text {
            text: "弹幕区域"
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
            var colors = ["#ffffff", "#ff6b6b", "#4ecdc4", "#ffe66d", "#95e1d3"]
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

    Rectangle {
        id: whiteboardArea
        anchors.top: danmuArea.bottom
        anchors.bottom: parent.bottom
        anchors.left: parent.left
        anchors.right: parent.right
        color: "#ffffff"

        Canvas {
            id: canvas
            anchors.fill: parent
            onPaint: {
                var ctx = getContext("2d")
                ctx.fillStyle = "#ffffff"
                ctx.fillRect(0, 0, width, height)
                ctx.strokeStyle = "#e0e0e0"
                ctx.lineWidth = 1
                for (var i = 0; i < width; i += 50) {
                    ctx.beginPath()
                    ctx.moveTo(i, 0)
                    ctx.lineTo(i, height)
                    ctx.stroke()
                }
                for (var j = 0; j < height; j += 50) {
                    ctx.beginPath()
                    ctx.moveTo(0, j)
                    ctx.lineTo(width, j)
                    ctx.stroke()
                }

                for (var k = 0; k < paths.length; k++) {
                    var path = paths[k]
                    ctx.beginPath()
                    ctx.strokeStyle = path.color
                    ctx.lineWidth = path.width
                    ctx.lineCap = "round"
                    ctx.lineJoin = "round"
                    ctx.moveTo(path.points[0].x, path.points[0].y)
                    for (var l = 1; l < path.points.length; l++) {
                        ctx.lineTo(path.points[l].x, path.points[l].y)
                    }
                    ctx.stroke()
                }

                if (currentPath.points.length > 0) {
                    ctx.beginPath()
                    ctx.strokeStyle = currentPath.color
                    ctx.lineWidth = currentPath.width
                    ctx.lineCap = "round"
                    ctx.lineJoin = "round"
                    ctx.moveTo(currentPath.points[0].x, currentPath.points[0].y)
                    for (var m = 1; m < currentPath.points.length; m++) {
                        ctx.lineTo(currentPath.points[m].x, currentPath.points[m].y)
                    }
                    ctx.stroke()
                }
            }
        }

        property var paths: []
        property var currentPath: {
            color: "#000000"
            width: 3
            points: []
        }

        property color penColor: "#000000"
        property int penWidth: 3

        MouseArea {
            anchors.fill: canvas
            onPressed: {
                currentPath = {
                    color: penColor,
                    width: penWidth,
                    points: [{x: mouse.x, y: mouse.y}]
                }
            }
            onPositionChanged: {
                if (currentPath.points.length > 0) {
                    currentPath.points.push({x: mouse.x, y: mouse.y})
                    canvas.requestPaint()
                }
            }
            onReleased: {
                if (currentPath.points.length > 1) {
                    paths.push(currentPath)
                }
                currentPath = {
                    color: penColor,
                    width: penWidth,
                    points: []
                }
                canvas.requestPaint()
            }
        }

        Row {
            anchors.bottom: parent.bottom
            anchors.left: parent.left
            anchors.margins: 10
            spacing: 10

            Button {
                text: "清空"
                onClicked: {
                    paths = []
                    canvas.requestPaint()
                }
            }

            Rectangle {
                width: 24
                height: 24
                color: penColor
                border.color: "#888"
                border.width: 1
                MouseArea {
                    anchors.fill: parent
                    onClicked: colorDialog.open()
                }
            }

            SpinBox {
                value: penWidth
                from: 1
                to: 20
                onValueChanged: penWidth = value
            }
        }

        ColorDialog {
            id: colorDialog
            onAccepted: penColor = colorDialog.color
        }
    }
}