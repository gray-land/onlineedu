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

    Component.onCompleted: {
        console.log("QML loaded successfully")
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

                for (var k = 0; k < whiteboardArea.paths.length; k++) {
                    var path = whiteboardArea.paths[k]
                    ctx.beginPath()
                    ctx.strokeStyle = path.strokeColor
                    ctx.lineWidth = path.strokeWidth
                    ctx.lineCap = "round"
                    ctx.lineJoin = "round"
                    ctx.moveTo(path.points[0].x, path.points[0].y)
                    for (var l = 1; l < path.points.length; l++) {
                        ctx.lineTo(path.points[l].x, path.points[l].y)
                    }
                    ctx.stroke()
                }

                if (whiteboardArea.currentPoints.length > 0) {
                    ctx.beginPath()
                    var drawColor = whiteboardArea.isEraser ? "rgba(255, 0, 0, 0.35)" : String(whiteboardArea.penColor)
                    var drawWidth = whiteboardArea.isEraser ? whiteboardArea.penWidth * 3 : whiteboardArea.penWidth
                    ctx.strokeStyle = drawColor
                    ctx.lineWidth = drawWidth
                    ctx.lineCap = "round"
                    ctx.lineJoin = "round"
                    ctx.moveTo(whiteboardArea.currentPoints[0].x, whiteboardArea.currentPoints[0].y)
                    for (var m = 1; m < whiteboardArea.currentPoints.length; m++) {
                        ctx.lineTo(whiteboardArea.currentPoints[m].x, whiteboardArea.currentPoints[m].y)
                    }
                    ctx.stroke()
                }
            }
        }

        property var paths: []
        property var currentPoints: []
        property color penColor: "#000000"
        property int penWidth: 3
        property bool isEraser: false

        // 判断笔迹是否被橡皮擦覆盖（碰撞检测）
        function isPathHitByEraser(path, eraserPoints, threshold) {
            for (var i = 0; i < eraserPoints.length; i++) {
                var ex = eraserPoints[i].x
                var ey = eraserPoints[i].y
                if (path.type === "rect") {
                    if (ex >= path.x - threshold && ex <= path.x + path.width + threshold &&
                        ey >= path.y - threshold && ey <= path.y + path.height + threshold)
                        return true
                } else if (path.type === "text") {
                    if (ex >= path.x - threshold && ex <= path.x + 200 + threshold &&
                        ey >= path.y - 30 - threshold && ey <= path.y + threshold)
                        return true
                } else {
                    for (var j = 0; j < path.points.length; j++) {
                        var dx = path.points[j].x - ex
                        var dy = path.points[j].y - ey
                        if (dx * dx + dy * dy < threshold * threshold)
                            return true
                    }
                }
            }
            return false
        }

        MouseArea {
            anchors.fill: canvas
            onPressed: {
                if (whiteboardArea.isEraser) {
                    whiteboardArea.currentPoints = [{x: mouse.x, y: mouse.y}]
                } else {
                    whiteboardArea.currentPoints = [{x: mouse.x, y: mouse.y}]
                }
            }
            onPositionChanged: {
                if (whiteboardArea.currentPoints.length > 0) {
                    whiteboardArea.currentPoints = whiteboardArea.currentPoints.concat([{x: mouse.x, y: mouse.y}])
                    canvas.requestPaint()
                }
            }
            onReleased: {
                if (whiteboardArea.currentPoints.length > 1) {
                    if (whiteboardArea.isEraser) {
                        // 橡皮擦：移除被擦除路径覆盖的笔迹，不添加白色路径
                        var remaining = []
                        var threshold = whiteboardArea.penWidth * 3 / 2 + 2
                        for (var i = 0; i < whiteboardArea.paths.length; i++) {
                            if (!whiteboardArea.isPathHitByEraser(whiteboardArea.paths[i], whiteboardArea.currentPoints, threshold)) {
                                remaining.push(whiteboardArea.paths[i])
                            }
                        }
                        whiteboardArea.paths = remaining
                    } else {
                        // String() 强制转为纯字符串，切断 color 类型对源属性的隐式绑定
                        var drawColor = String(whiteboardArea.penColor)
                        var drawWidth = whiteboardArea.penWidth
                        // 使用 strokeColor/strokeWidth 避免与 QML color 类型属性名冲突
                        // 使用 slice() 深拷贝当前点阵，防止后续 currentPoints 重置影响已保存的路径数据
                        whiteboardArea.paths = whiteboardArea.paths.concat([{
                            strokeColor: drawColor,
                            strokeWidth: drawWidth,
                            points: whiteboardArea.currentPoints.slice()
                        }])
                    }
                }
                whiteboardArea.currentPoints = []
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
                    whiteboardArea.paths = []
                    whiteboardArea.currentPoints = []
                    canvas.requestPaint()
                }
            }

            Button {
                text: whiteboardArea.isEraser ? "擦除中" : "橡皮擦"
                onClicked: {
                    whiteboardArea.isEraser = !whiteboardArea.isEraser
                }
            }

            Text {
                text: "颜色:"
                font.pixelSize: 14
                anchors.verticalCenter: parent.verticalCenter
            }

            Rectangle {
                width: 24
                height: 24
                color: "#000000"
                border.color: whiteboardArea.penColor === "#000000" ? "#ff0000" : "#888"
                border.width: 2
                MouseArea {
                    anchors.fill: parent
                    onClicked: whiteboardArea.penColor = "#000000"
                }
            }

            Rectangle {
                width: 24
                height: 24
                color: "#ff0000"
                border.color: whiteboardArea.penColor === "#ff0000" ? "#ff0000" : "#888"
                border.width: 2
                MouseArea {
                    anchors.fill: parent
                    onClicked: whiteboardArea.penColor = "#ff0000"
                }
            }

            Rectangle {
                width: 24
                height: 24
                color: "#00ff00"
                border.color: whiteboardArea.penColor === "#00ff00" ? "#ff0000" : "#888"
                border.width: 2
                MouseArea {
                    anchors.fill: parent
                    onClicked: whiteboardArea.penColor = "#00ff00"
                }
            }

            Rectangle {
                width: 24
                height: 24
                color: "#0000ff"
                border.color: whiteboardArea.penColor === "#0000ff" ? "#ff0000" : "#888"
                border.width: 2
                MouseArea {
                    anchors.fill: parent
                    onClicked: whiteboardArea.penColor = "#0000ff"
                }
            }

            Rectangle {
                width: 24
                height: 24
                color: "#ffff00"
                border.color: whiteboardArea.penColor === "#ffff00" ? "#ff0000" : "#888"
                border.width: 2
                MouseArea {
                    anchors.fill: parent
                    onClicked: whiteboardArea.penColor = "#ffff00"
                }
            }

            Text {
                text: "粗细:"
                font.pixelSize: 14
                anchors.verticalCenter: parent.verticalCenter
            }

            Slider {
                width: 100
                from: 1
                to: 20
                value: whiteboardArea.penWidth
                onValueChanged: whiteboardArea.penWidth = value
            }

            Text {
                text: whiteboardArea.penWidth
                font.pixelSize: 14
                anchors.verticalCenter: parent.verticalCenter
            }
        }
    }
}