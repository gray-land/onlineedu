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

        // 笔迹层：透明背景，绘制用户路径和橡皮擦遮罩（destination-out 仅擦除本层像素）
        Canvas {
            id: strokeCanvas
            anchors.fill: parent
            onPaint: {
                var ctx = getContext("2d")
                ctx.lineCap = "round"
                ctx.lineJoin = "round"

                // 1. 绘制所有已保存的笔迹
                for (var k = 0; k < whiteboardArea.paths.length; k++) {
                    var path = whiteboardArea.paths[k]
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
                ctx.globalCompositeOperation = "destination-out"
                for (var i = 0; i < whiteboardArea.eraserMask.length; i++) {
                    var ePath = whiteboardArea.eraserMask[i]
                    ctx.beginPath()
                    ctx.lineWidth = ePath.strokeWidth
                    ctx.lineCap = "round"
                    ctx.lineJoin = "round"
                    ctx.moveTo(ePath.points[0].x, ePath.points[0].y)
                    for (var j = 1; j < ePath.points.length; j++) {
                        ctx.lineTo(ePath.points[j].x, ePath.points[j].y)
                    }
                    ctx.stroke()
                }

                // 3. 实时绘制当前轨迹（笔迹正常绘制，橡皮擦实时预览）
                if (whiteboardArea.isEraser && whiteboardArea.currentPoints.length > 0) {
                    if (whiteboardArea.eraserType === "object") {
                        // 对象橡皮擦预览：半透明红色线标记将被移除的笔迹轨迹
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
                        // 像素橡皮擦预览：destination-out 展示实际擦除效果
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
                        ctx.globalCompositeOperation = "source-over"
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
            }
        }

        property var paths: []
        property var eraserMask: []
        property var currentPoints: []
        property color penColor: "#000000"
        property int penWidth: 3
        property bool isEraser: false
        property string eraserType: "pixel"  // "pixel" 像素橡皮擦, "object" 对象橡皮擦

        // 绘画频率限制器：限制重绘频率不超过60fps，防止频繁鼠标移动导致卡顿
        Timer {
            id: paintCoalescer
            interval: 16
            repeat: false
            onTriggered: strokeCanvas.requestPaint()
        }

        // 对象橡皮擦碰撞检测：判断橡皮擦路径是否与某条笔迹相交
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
                if (whiteboardArea.isEraser) {
                    whiteboardArea.currentPoints = [{x: mouse.x, y: mouse.y}]
                } else {
                    whiteboardArea.currentPoints = [{x: mouse.x, y: mouse.y}]
                }
            }
            onPositionChanged: {
                if (whiteboardArea.currentPoints.length > 0) {
                    whiteboardArea.currentPoints.push({x: mouse.x, y: mouse.y})
                    // eraserMask为空时直绘消除延迟，非空时用定时器防卡顿
                    if (whiteboardArea.eraserMask.length === 0) {
                        strokeCanvas.requestPaint()
                    } else {
                        paintCoalescer.restart()
                    }
                }
            }
            onReleased: {
                if (whiteboardArea.currentPoints.length > 1) {
                    if (whiteboardArea.isEraser && whiteboardArea.eraserType === "object") {
                        // 对象橡皮擦：移除被擦除路径覆盖的整条笔迹
                        var threshold = whiteboardArea.penWidth * 3 / 2 + 2
                        var remaining = []
                        for (var i = 0; i < whiteboardArea.paths.length; i++) {
                            if (!whiteboardArea.isPathHitByEraser(whiteboardArea.paths[i], whiteboardArea.currentPoints, threshold)) {
                                remaining.push(whiteboardArea.paths[i])
                            }
                        }
                        whiteboardArea.paths = remaining
                    } else if (whiteboardArea.isEraser) {
                        // 像素橡皮擦：存储擦除路径到遮罩层，使用 destination-out 像素级擦除
                        whiteboardArea.eraserMask = whiteboardArea.eraserMask.concat([{
                            strokeWidth: whiteboardArea.penWidth * 3,
                            points: whiteboardArea.currentPoints.slice()
                        }])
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
                    paintCoalescer.stop()
                    strokeCanvas.requestPaint()
                }
            }

            Button {
                text: !whiteboardArea.isEraser ? "画笔✓" : "画笔"
                onClicked: {
                    whiteboardArea.isEraser = false
                }
            }

            Button {
                text: whiteboardArea.isEraser && whiteboardArea.eraserType === "pixel" ? "像素✓" : "像素橡皮"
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
                text: whiteboardArea.isEraser && whiteboardArea.eraserType === "object" ? "对象✓" : "对象橡皮"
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