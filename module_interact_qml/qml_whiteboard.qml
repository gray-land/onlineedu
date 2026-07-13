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
        Eraser
    }

    property int currentTool: root.ToolType.Pen
    property color penColor: "#000000"
    property int penWidth: 2

    Canvas {
        id: canvas
        anchors.fill: parent
        onPaint: {
            var ctx = getContext("2d")
            ctx.lineCap = "round"
            ctx.lineJoin = "round"

            for (var i = 0; i < paths.length; i++) {
                var path = paths[i]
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
                    ctx.moveTo(path.points[0].x, path.points[0].y)
                    for (var j = 1; j < path.points.length; j++) {
                        ctx.lineTo(path.points[j].x, path.points[j].y)
                    }
                    ctx.stroke()
                }
            }

            if (currentPath.type !== "eraser" && currentPath.points.length > 0) {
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

            // 橡皮擦实时预览（半透明红色显示擦除区域）
            if (currentPath.type === "eraser" && currentPath.points.length > 0) {
                ctx.beginPath()
                ctx.strokeStyle = "rgba(255, 0, 0, 0.35)"
                ctx.lineWidth = currentPath.strokeWidth
                ctx.lineCap = "round"
                ctx.lineJoin = "round"
                ctx.moveTo(currentPath.points[0].x, currentPath.points[0].y)
                for (var k = 1; k < currentPath.points.length; k++) {
                    ctx.lineTo(currentPath.points[k].x, currentPath.points[k].y)
                }
                ctx.stroke()
            }
        }
    }

    ListModel {
        id: pathsModel
    }

    property var paths: []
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
                // 文本近似碰撞区域（宽200高30）
                if (ex >= path.x - threshold && ex <= path.x + 200 + threshold &&
                    ey >= path.y - 30 - threshold && ey <= path.y + threshold)
                    return true
            } else {
                // 笔迹碰撞检测：橡皮擦路径上的任意点与笔迹路径上的任意点距离小于阈值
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
            text: "橡皮"
            checked: currentTool === root.ToolType.Eraser
            onClicked: currentTool = root.ToolType.Eraser
        }

        Button {
            text: "清空"
            onClicked: {
                paths = []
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
                currentPath = {
                    type: currentTool === root.ToolType.Eraser ? "eraser" : "pen",
                    strokeColor: currentTool === root.ToolType.Eraser ? "#f5f5f5" : String(penColor),
                    strokeWidth: currentTool === root.ToolType.Eraser ? 20 : penWidth,
                    points: [{x: mouse.x, y: mouse.y}]
                }
            }
        }

        onPositionChanged: {
            if (currentTool === root.ToolType.Rectangle) {
                currentPath.width = mouse.x - startPoint.x
                currentPath.height = mouse.y - startPoint.y
                canvas.requestPaint()
            } else if (currentTool !== root.ToolType.Text) {
                currentPath.points.push({x: mouse.x, y: mouse.y})
                canvas.requestPaint()
            }
        }

        onReleased: {
            if (currentTool === root.ToolType.Eraser && currentPath.points.length > 0) {
                // 橡皮擦：移除被擦除路径覆盖的笔迹，不添加白色路径
                var remaining = []
                var threshold = currentPath.strokeWidth / 2 + 2
                for (var i = 0; i < paths.length; i++) {
                    if (!isPathHitByEraser(paths[i], currentPath.points, threshold)) {
                        remaining.push(paths[i])
                    }
                }
                paths = remaining
            } else if (currentTool !== root.ToolType.Text && currentPath.points.length > 0) {
                paths.push(currentPath)
            }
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