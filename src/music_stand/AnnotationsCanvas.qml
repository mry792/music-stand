import QtQuick

Canvas {
    id: root

    property color activeColor
    property var pendingPaths: []
    property var curPath: null

    function startStroke(targetColor: color) {
        if (curPath !== null) {
            console.error("startStroke called while a stroke is active")
            return
        }

        activeColor = targetColor
        curPath = []
    }

    function finishStroke() {
        if (curPath === null) {
            console.error("finishStroke called with no active stroke")
            return
        }

        if (curPath.length > 1) {
            pendingPaths.push(curPath)
        }

        curPath = null
    }

    function addVertex(vertex: point) {
        if (curPath === null) {
            console.error("addVertex called with no active path")
            return
        }

        curPath.push(vertex)
        requestPaint()
    }

    function _drawPath(ctx, path) {
        ctx.moveTo(path[0].x, path[0].y)
        for (let i = 0; i < path.length; ++i) {
            ctx.lineTo(path[i].x, path[i].y)
        }
    }

    onPaint: {
        if (pendingPaths.length == 0) {
            if (curPath === null) {
                console.error("paint requested with nothing to paint")
                return
            } else if (curPath.length < 2) {
                return
            }
        }

        let ctx = getContext("2d")
        ctx.lineWidth = 1.5
        ctx.strokeStyle = activeColor
        ctx.beginPath()

        for (let i = 0; i < pendingPaths.length; ++i) {
            _drawPath(ctx, pendingPaths[i])
        }
        pendingPaths = []

        if (curPath !== null) {
            _drawPath(ctx, curPath)
            curPath = [curPath[curPath.length - 1]]
        }

        ctx.stroke()
    }
}
