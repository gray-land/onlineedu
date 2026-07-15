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

    function addPath(pathJson) {
        var path = JSON.parse(pathJson)
        whiteboardArea.paths = whiteboardArea.paths.concat([path])
        canvas.requestPaint()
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
        color: "#ffffffff"

        /*
        Text {
            text: "弹幕区域"
            color: "#00ff00"
            font.pixelSize: 18
            anchors.top: parent.top
            anchors.left: parent.left
            anchors.margins: 10
        }
        */

        ListModel {
            id: danmuModel
        }

        function addDanmu(text) {
            var colors = ["#ffffff", "#ff6b6b", "#4ecdc4", "#ffe66d", "#95e1d3"]
            var color = colors[danmuModel.count % colors.length]
            var track = danmuModel.count % 3

            var displayText = text
            var bracketIndex = text.indexOf("]")
            if (bracketIndex > 0) {
                displayText = text.substring(bracketIndex + 2)
            }

            danmuModel.append({
                text: displayText,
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

        // 背景层：白底+网格（不受橡皮擦影响）
        Canvas {
            id: gridCanvas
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
            }
        }

        // 笔迹层：透明背景，绘制用户路径和橡皮擦遮罩
        Canvas {
            id: strokeCanvas
            anchors.fill: parent
            Component.onCompleted: requestPaint()

            function schedulePaint() {
                // 画笔模式始终直接重绘，橡皮擦模式且已有遮罩时才限频
                if (!whiteboardArea.isEraser || whiteboardArea.eraserMask.length === 0) {
                    requestPaint()
                } else {
                    paintCoalescer.restart()
                }
            }

            onPaint: {
                try {
                    var ctx = getContext("2d")
                    if (!ctx) {
                        // 画布未就绪，稍后重试
                        console.log("Paint: ctx not ready, scheduling retry")
                        paintCoalescer.restart()
                        return
                    }
                    ctx.clearRect(0, 0, width, height)
                    // 关键：每次 onPaint 都显式重置 composite 为 source-over
                    // 防止之前调用的 destination-out 状态渗透到当前绘制
                    ctx.globalCompositeOperation = "source-over"
                    ctx.lineCap = "round"
                    ctx.lineJoin = "round"

                    // 1. 绘制所有已保存的笔迹
                    for (var k = 0; k < whiteboardArea.paths.length; k++) {
                        var path = whiteboardArea.paths[k]
                        if (!path || !path.points || path.points.length < 1) continue
                        ctx.beginPath()
                        ctx.strokeStyle = path.strokeColor
                        ctx.lineWidth = path.strokeWidth
                        ctx.moveTo(path.points[0].x, path.points[0].y)
                        for (var l = 1; l < path.points.length; l++) {
                            ctx.lineTo(path.points[l].x, path.points[l].y)
                        }
                        ctx.stroke()
                    }

                    // 2. 应用已存储的橡皮擦遮罩
                    if (whiteboardArea.eraserMask.length > 0) {
                        ctx.save()
                        ctx.globalCompositeOperation = "destination-out"
                        ctx.lineCap = "round"
                        ctx.lineJoin = "round"
                        for (var i = 0; i < whiteboardArea.eraserMask.length; i++) {
                            var ePath = whiteboardArea.eraserMask[i]
                            if (!ePath || !ePath.points || ePath.points.length < 1) continue
                            ctx.beginPath()
                            ctx.lineWidth = ePath.strokeWidth
                            ctx.moveTo(ePath.points[0].x, ePath.points[0].y)
                            for (var j = 1; j < ePath.points.length; j++) {
                                ctx.lineTo(ePath.points[j].x, ePath.points[j].y)
                            }
                            ctx.stroke()
                        }
                        ctx.restore()
                    }

                    // 2.5 重绘最后擦除后添加的新路径，使其不受 eraserMask 的 destination-out 影响
                    if (whiteboardArea.lastErasePathId >= 0) {
                        for (var n = 0; n < whiteboardArea.paths.length; n++) {
                            var newPath = whiteboardArea.paths[n]
                            if (!newPath || !newPath.points || newPath.points.length < 1) continue
                            if (newPath.pathId !== undefined && newPath.pathId > whiteboardArea.lastErasePathId) {
                                ctx.beginPath()
                                ctx.strokeStyle = newPath.strokeColor
                                ctx.lineWidth = newPath.strokeWidth
                                ctx.lineCap = "round"
                                ctx.lineJoin = "round"
                                ctx.moveTo(newPath.points[0].x, newPath.points[0].y)
                                for (var o = 1; o < newPath.points.length; o++) {
                                    ctx.lineTo(newPath.points[o].x, newPath.points[o].y)
                                }
                                ctx.stroke()
                            }
                        }
                    }

                    // 3. 实时绘制当前轨迹
                    if (whiteboardArea.isEraser && whiteboardArea.currentPoints.length > 0) {
                        if (whiteboardArea.eraserType === "object") {
                            ctx.beginPath()
                            ctx.strokeStyle = "rgba(255, 0, 0, 0.35)"
                            ctx.lineWidth = whiteboardArea.penWidth * 3
                            ctx.lineCap = "round"
                            ctx.lineJoin = "round"
                            ctx.moveTo(whiteboardArea.currentPoints[0].x, whiteboardArea.currentPoints[0].y)
                            for (var m = 1; m < whiteboardArea.currentPoints.length; m++) {
                                ctx.lineTo(whiteboardArea.currentPoints[m].x, whiteboardArea.currentPoints[m].y)
                            }
                            ctx.stroke()
                        } else {
                            ctx.save()
                            ctx.globalCompositeOperation = "destination-out"
                            ctx.beginPath()
                            ctx.lineWidth = whiteboardArea.penWidth * 3
                            ctx.lineCap = "round"
                            ctx.lineJoin = "round"
                            ctx.moveTo(whiteboardArea.currentPoints[0].x, whiteboardArea.currentPoints[0].y)
                            for (var m = 1; m < whiteboardArea.currentPoints.length; m++) {
                                ctx.lineTo(whiteboardArea.currentPoints[m].x, whiteboardArea.currentPoints[m].y)
                            }
                            ctx.stroke()
                            ctx.restore()
                        }
                    } else if (whiteboardArea.currentPoints.length > 0) {
                        ctx.beginPath()
                        ctx.strokeStyle = String(whiteboardArea.penColor)
                        ctx.lineWidth = whiteboardArea.penWidth
                        ctx.lineCap = "round"
                        ctx.lineJoin = "round"
                        ctx.moveTo(whiteboardArea.currentPoints[0].x, whiteboardArea.currentPoints[0].y)
                        for (var m = 1; m < whiteboardArea.currentPoints.length; m++) {
                            ctx.lineTo(whiteboardArea.currentPoints[m].x, whiteboardArea.currentPoints[m].y)
                        }
                        ctx.stroke()
                    }
                } catch (e) {
                    console.log("Paint error: " + e)
                }
            }
        }

        property var paths: []
        property var eraserMask: []
        property var currentPoints: []
        property color penColor: "#000000"
        property int penWidth: 3
        property bool isEraser: false
        property string eraserType: "pixel"
        // 用于区分	旧路径"和	新路径"，确保新路径不被已存在的 eraserMask 擦除
        property int pathIdCounter: 0          // 路径ID计数器，每条路径创建时分配唯一ID
        property int lastErasePathId: -1       // 最后一次像素擦除时的最大路径ID

        // 绘画频率限制器：eraserMask 非空时限频
        Timer {
            id: paintCoalescer
            interval: 16
            repeat: false
            onTriggered: strokeCanvas.requestPaint()
        }

        // 对象橡皮擦碰撞检测
        function isPathHitByEraser(path, eraserPoints, threshold) {
            for (var i = 0; i < eraserPoints.length; i++) {
                var ep = eraserPoints[i]
                for (var j = 0; j < path.points.length; j++) {
                    var pp = path.points[j]
                    var dx = ep.x - pp.x
                    var dy = ep.y - pp.y
                    if (dx * dx + dy * dy < threshold * threshold) {
                        return true
                    }
                }
            }
            return false
        }

        MouseArea {
            anchors.fill: parent
            onPressed: {
                whiteboardArea.currentPoints = [{x: mouse.x, y: mouse.y}]
                strokeCanvas.schedulePaint()
            }
            onPositionChanged: {
                if (whiteboardArea.currentPoints.length > 0) {
                    whiteboardArea.currentPoints.push({x: mouse.x, y: mouse.y})
                    strokeCanvas.schedulePaint()
                }
            }
            onReleased: {
                if (whiteboardArea.currentPoints.length > 1) {
                    if (whiteboardArea.isEraser && whiteboardArea.eraserType === "object") {
                        var threshold = whiteboardArea.penWidth * 3 / 2 + 2
                        var remaining = []
                        for (var i = 0; i < whiteboardArea.paths.length; i++) {
                            if (!whiteboardArea.isPathHitByEraser(whiteboardArea.paths[i], whiteboardArea.currentPoints, threshold)) {
                                remaining.push(whiteboardArea.paths[i])
                            }
                        }
                        whiteboardArea.paths = remaining
                    } else if (whiteboardArea.isEraser) {
                        whiteboardArea.eraserMask.push({
                            strokeWidth: whiteboardArea.penWidth * 3,
                            points: whiteboardArea.currentPoints.slice()
                        })
                        whiteboardArea.lastErasePathId = whiteboardArea.pathIdCounter - 1
                    } else {
                        var drawColor = String(whiteboardArea.penColor)
                        var drawWidth = whiteboardArea.penWidth
                        var newPath = {
                            strokeColor: drawColor,
                            strokeWidth: drawWidth,
                            points: whiteboardArea.currentPoints.slice(),
                            pathId: whiteboardArea.pathIdCounter++
                        }
                        whiteboardArea.paths.push(newPath)

                        var pathJson = JSON.stringify(newPath)
                        root.whiteboardDataChanged(pathJson)
                    }
                }
                whiteboardArea.currentPoints = []
                paintCoalescer.stop()
                strokeCanvas.requestPaint()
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
                    whiteboardArea.eraserMask = []
                    whiteboardArea.currentPoints = []
                    whiteboardArea.pathIdCounter = 0
                    whiteboardArea.lastErasePathId = -1
                    paintCoalescer.stop()
                    strokeCanvas.requestPaint()
                }
            }

            Button {
                text: !whiteboardArea.isEraser ? "画笔  " : "画笔"
                onClicked: {
                    whiteboardArea.isEraser = false
                }
            }

            Button {
                text: whiteboardArea.isEraser && whiteboardArea.eraserType === "pixel" ? "像素  " : "像素橡皮"
                onClicked: {
                    if (whiteboardArea.isEraser && whiteboardArea.eraserType === "pixel") {
                        whiteboardArea.isEraser = false
                    } else {
                        whiteboardArea.isEraser = true
                        whiteboardArea.eraserType = "pixel"
                    }
                }
            }

            Button {
                text: whiteboardArea.isEraser && whiteboardArea.eraserType === "object" ? "对象  " : "对象橡皮"
                onClicked: {
                    if (whiteboardArea.isEraser && whiteboardArea.eraserType === "object") {
                        whiteboardArea.isEraser = false
                    } else {
                        whiteboardArea.isEraser = true
                        whiteboardArea.eraserType = "object"
                    }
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
