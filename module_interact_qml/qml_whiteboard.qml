import QtQuick 2.15
import QtQuick.Controls 2.15

Rectangle {
    id: root
    width: 800
    height: 600
    color: "#f5f5f5"

    signal danmuSendRequested(string text)
    signal whiteboardDataChanged(string data)

    enum ToolType {
        Pen,
        Rectangle,
        Text,
        PixelEraser,
        ObjectEraser
    }

    property int currentTool: root.ToolType.Pen
    property color penColor: "#000000"
    property int penWidth: 2

    Canvas {
        id: canvas
        anchors.fill: parent
        Component.onCompleted: requestPaint()

        function schedulePaint() {
            // 画笔模式始终直接重绘，橡皮擦模式且已有遮罩时才限频
            if (!(currentTool === root.ToolType.PixelEraser || currentTool === root.ToolType.ObjectEraser) || eraserMask.length === 0) {
                requestPaint()
            } else {
                paintCoalescer.restart()
            }
        }

        onPaint: {
            try {
                var ctx = getContext("2d")
                if (!ctx) {
                    console.log("Paint: ctx not ready, scheduling retry")
                    paintCoalescer.restart()
                    return
                }
                ctx.clearRect(0, 0, width, height)
                // 关键：每次 onPaint 都显式重置 composite 为 source-over
                ctx.globalCompositeOperation = "source-over"
                ctx.lineCap = "round"
                ctx.lineJoin = "round"

                // 1. 绘制所有已保存的笔迹
                for (var i = 0; i < paths.length; i++) {
                    var path = paths[i]
                    if (!path) continue
                    ctx.beginPath()
                    ctx.strokeStyle = path.strokeColor
                    ctx.lineWidth = path.strokeWidth

                    if (path.type === "rect") {
                        ctx.strokeRect(path.x, path.y, path.width, path.height)
                    } else if (path.type === "text") {
                        ctx.font = path.font
                        ctx.fillStyle = path.strokeColor
                        ctx.fillText(path.text, path.x, path.y)
                    } else {
                        if (!path.points || path.points.length < 1) continue
                        ctx.moveTo(path.points[0].x, path.points[0].y)
                        for (var j = 1; j < path.points.length; j++) {
                            ctx.lineTo(path.points[j].x, path.points[j].y)
                        }
                        ctx.stroke()
                    }
                }

                // 2. 应用已存储的橡皮擦遮罩
                if (eraserMask.length > 0) {
                    ctx.save()
                    ctx.globalCompositeOperation = "destination-out"
                    ctx.lineCap = "round"
                    ctx.lineJoin = "round"
                    for (var i = 0; i < eraserMask.length; i++) {
                        var ePath = eraserMask[i]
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
                if (lastErasePathId >= 0) {
                    for (var n = 0; n < paths.length; n++) {
                        var newPath = paths[n]
                        if (!newPath || !newPath.points || newPath.points.length < 1) continue
                        if (newPath.pathId !== undefined && newPath.pathId > lastErasePathId) {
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

                // 3. 绘制当前路径或橡皮擦实时预览
                if (currentPath.type === "eraser" && currentPath.points.length > 0) {
                    ctx.save()
                    ctx.globalCompositeOperation = "destination-out"
                    ctx.beginPath()
                    ctx.lineWidth = currentPath.strokeWidth
                    ctx.lineCap = "round"
                    ctx.lineJoin = "round"
                    ctx.moveTo(currentPath.points[0].x, currentPath.points[0].y)
                    for (var k = 1; k < currentPath.points.length; k++) {
                        ctx.lineTo(currentPath.points[k].x, currentPath.points[k].y)
                    }
                    ctx.stroke()
                    ctx.restore()
                } else if (currentPath.points.length > 0) {
                    ctx.beginPath()
                    ctx.strokeStyle = currentPath.strokeColor
                    ctx.lineWidth = currentPath.strokeWidth

                    if (currentPath.type === "rect") {
                        ctx.strokeRect(currentPath.x, currentPath.y, currentPath.width, currentPath.height)
                    } else if (currentPath.type === "text") {
                        ctx.font = currentPath.font
                        ctx.fillStyle = currentPath.strokeColor
                        ctx.fillText(currentPath.text, currentPath.x, currentPath.y)
                    } else {
                        ctx.moveTo(currentPath.points[0].x, currentPath.points[0].y)
                        for (var k = 1; k < currentPath.points.length; k++) {
                            ctx.lineTo(currentPath.points[k].x, currentPath.points[k].y)
                        }
                        ctx.stroke()
                    }
                }
            } catch (e) {
                console.log("Paint error: " + e)
            }
        }
    }

    // 绘画频率限制器：限制重绘频率不超过60fps，防止频繁鼠标移动导致卡顿
    Timer {
        id: paintCoalescer
        interval: 16
        repeat: false
        onTriggered: canvas.requestPaint()
    }

    ListModel {
        id: pathsModel
    }

    property var paths: []
    property var eraserMask: []
    // 用于区分旧路径和新路径，确保新路径不被已存在的 eraserMask 擦除
    property int pathIdCounter: 0
    property int lastErasePathId: -1
    property var currentPath: {
        type: "pen",
        strokeColor: String(penColor),
        strokeWidth: penWidth,
        points: [],
        x: 0,
        y: 0,
        text: "",
        font: "14px Arial"
    }

    property point startPoint: Qt.point(0, 0)

    // 对象橡皮擦碰撞检测：判断橡皮擦路径是否与某条笔迹相交
    function isPathHitByEraser(path, eraserPoints, threshold) {
        if (path.type === "text" || path.type === "rect") {
            for (var i = 0; i < eraserPoints.length; i++) {
                var ep = eraserPoints[i]
                if (path.type === "text") {
                    var textW = path.text.length * 8
                    var textH = 14
                    if (ep.x >= path.x && ep.x <= path.x + textW &&
                        ep.y >= path.y - textH && ep.y <= path.y) {
                        return true
                    }
                } else if (path.type === "rect") {
                    var rx = Math.min(path.x, path.x + path.width)
                    var ry = Math.min(path.y, path.y + path.height)
                    var rw = Math.abs(path.width)
                    var rh = Math.abs(path.height)
                    if (ep.x >= rx - threshold && ep.x <= rx + rw + threshold &&
                        ep.y >= ry - threshold && ep.y <= ry + rh + threshold) {
                        return true
                    }
                }
            }
            return false
        }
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

    TextInput {
        id: textInput
        visible: false
        anchors.left: parent.left
        anchors.top: parent.top
        width: 200
        height: 30
        font.pixelSize: 14
        color: penColor
        focus: true
        onAccepted: {
            if (text.length > 0) {
                var textPath = {
                    type: "text",
                    strokeColor: String(penColor),
                    strokeWidth: penWidth,
                    x: textInput.x,
                    y: textInput.y + textInput.height,
                    text: text,
                    font: textInput.font.family + " " + textInput.font.pixelSize + "px"
                }
                paths.push(textPath)
                canvas.requestPaint()
                textInput.visible = false
                textInput.text = ""
            }
        }
        onFocusChanged: {
            if (!focus && text.length === 0) {
                textInput.visible = false
            }
        }
    }

    Row {
        id: toolBar
        anchors.top: parent.top
        anchors.left: parent.left
        anchors.margins: 10
        spacing: 5

        ToolButton {
            text: "画笔"
            checked: currentTool === root.ToolType.Pen
            onClicked: currentTool = root.ToolType.Pen
        }

        ToolButton {
            text: "矩形"
            checked: currentTool === root.ToolType.Rectangle
            onClicked: currentTool = root.ToolType.Rectangle
        }

        ToolButton {
            text: "文字"
            checked: currentTool === root.ToolType.Text
            onClicked: currentTool = root.ToolType.Text
        }

        ToolButton {
            text: "像素橡皮"
            checked: currentTool === root.ToolType.PixelEraser
            onClicked: currentTool = root.ToolType.PixelEraser
        }

        ToolButton {
            text: "对象橡皮"
            checked: currentTool === root.ToolType.ObjectEraser
            onClicked: currentTool = root.ToolType.ObjectEraser
        }

        Button {
            text: "清空"
            onClicked: {
                paths = []
                eraserMask = []
                pathIdCounter = 0
                lastErasePathId = -1
                paintCoalescer.stop()
                canvas.requestPaint()
            }
        }

        Rectangle {
            width: 20
            height: 20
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

    MouseArea {
        anchors.fill: canvas
        onPressed: {
            startPoint = Qt.point(mouse.x, mouse.y)

            if (currentTool === root.ToolType.Text) {
                textInput.x = mouse.x
                textInput.y = mouse.y
                textInput.visible = true
                textInput.text = ""
                textInput.focus = true
            } else if (currentTool === root.ToolType.Rectangle) {
                currentPath = {
                    type: "rect",
                    strokeColor: String(penColor),
                    strokeWidth: penWidth,
                    x: mouse.x,
                    y: mouse.y,
                    width: 0,
                    height: 0
                }
            } else {
                var isEraser = (currentTool === root.ToolType.PixelEraser || currentTool === root.ToolType.ObjectEraser)
                currentPath = {
                    type: isEraser ? "eraser" : "pen",
                    strokeColor: isEraser ? "#f5f5f5" : String(penColor),
                    strokeWidth: isEraser ? 20 : penWidth,
                    points: [{x: mouse.x, y: mouse.y}]
                }
            }
        }

        onPositionChanged: {
            if (currentTool === root.ToolType.Rectangle) {
                currentPath.width = mouse.x - startPoint.x
                currentPath.height = mouse.y - startPoint.y
                canvas.schedulePaint()
            } else if (currentTool !== root.ToolType.Text) {
                currentPath.points.push({x: mouse.x, y: mouse.y})
                canvas.schedulePaint()
            }
        }

        onReleased: {
            if (currentTool === root.ToolType.PixelEraser && currentPath.points.length > 0) {
                // 像素橡皮擦：存储擦除路径到遮罩层，使用 destination-out 像素级擦除
                eraserMask.push({
                    strokeWidth: currentPath.strokeWidth,
                    points: currentPath.points.slice()
                })
                lastErasePathId = pathIdCounter - 1
            } else if (currentTool === root.ToolType.ObjectEraser && currentPath.points.length > 0) {
                // 对象橡皮擦：移除被擦除路径覆盖的整条笔迹
                var remaining = []
                var threshold = currentPath.strokeWidth / 2 + 2
                for (var i = 0; i < paths.length; i++) {
                    if (!isPathHitByEraser(paths[i], currentPath.points, threshold)) {
                        remaining.push(paths[i])
                    }
                }
                paths = remaining
            } else if (currentTool !== root.ToolType.Text && currentPath.points.length > 0) {
                currentPath.pathId = pathIdCounter++
                paths.push(currentPath)
            }
            paintCoalescer.stop()
            currentPath = {
                type: "pen",
                strokeColor: String(penColor),
                strokeWidth: penWidth,
                points: [],
                x: 0,
                y: 0,
                text: "",
                font: "14px Arial"
            }
            canvas.requestPaint()
        }
    }

    Component {
        id: toolButtonComponent
        ToolButton {
            checkable: true
        }
    }
}