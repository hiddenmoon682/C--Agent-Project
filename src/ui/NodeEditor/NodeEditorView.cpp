#include "NodeEditorView.h"
#include "NodeEditorScene.h"
#include <QWheelEvent>
#include <QMouseEvent>
#include <QMenu>
#include <QScrollBar>
#include <QPainter>

namespace CppAgent {

NodeEditorView::NodeEditorView(NodeEditorScene* scene, QWidget* parent)
    : QGraphicsView(scene, parent)
{
    setRenderHint(QPainter::Antialiasing, true);
    setRenderHint(QPainter::TextAntialiasing, true);
    setViewportUpdateMode(QGraphicsView::SmartViewportUpdate);
    setDragMode(QGraphicsView::RubberBandDrag);
    setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
    setResizeAnchor(QGraphicsView::AnchorUnderMouse);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOn);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOn);
    setBackgroundBrush(QColor(35, 35, 40));
}

void NodeEditorView::resetZoom()
{
    setZoomLevel(1.0);
}

void NodeEditorView::zoomIn()
{
    setZoomLevel(m_zoomLevel * ZOOM_STEP);
}

void NodeEditorView::zoomOut()
{
    setZoomLevel(m_zoomLevel / ZOOM_STEP);
}

void NodeEditorView::fitAll()
{
    if (auto* s = scene()) {
        fitInView(s->itemsBoundingRect().adjusted(-50, -50, 50, 50),
                  Qt::KeepAspectRatio);
        m_zoomLevel = transform().m11();
    }
}

void NodeEditorView::setZoomLevel(qreal level)
{
    level = qBound(ZOOM_MIN, level, ZOOM_MAX);
    qreal factor = level / m_zoomLevel;
    QGraphicsView::scale(factor, factor);
    m_zoomLevel = level;
}

// ── Mouse ─────────────────────────────────────────────────────

void NodeEditorView::wheelEvent(QWheelEvent* event)
{
    if (event->modifiers() & Qt::ControlModifier) {
        qreal factor = qPow(ZOOM_STEP, event->angleDelta().y() / 120.0);
        qreal newZoom = qBound(ZOOM_MIN, m_zoomLevel * factor, ZOOM_MAX);
        setZoomLevel(newZoom);
        event->accept();
    } else {
        QGraphicsView::wheelEvent(event);
    }
}

void NodeEditorView::mousePressEvent(QMouseEvent* event)
{
    if (event->button() == Qt::MiddleButton) {
        m_panning = true;
        m_panStart = event->pos();
        setCursor(Qt::ClosedHandCursor);
        event->accept();
        return;
    }
    QGraphicsView::mousePressEvent(event);
}

void NodeEditorView::mouseMoveEvent(QMouseEvent* event)
{
    if (m_panning) {
        QPoint delta = event->pos() - m_panStart;
        m_panStart = event->pos();
        horizontalScrollBar()->setValue(horizontalScrollBar()->value() - delta.x());
        verticalScrollBar()->setValue(verticalScrollBar()->value() - delta.y());
        event->accept();
        return;
    }
    QGraphicsView::mouseMoveEvent(event);
}

void NodeEditorView::mouseReleaseEvent(QMouseEvent* event)
{
    if (m_panning && event->button() == Qt::MiddleButton) {
        m_panning = false;
        setCursor(Qt::ArrowCursor);
        event->accept();
        return;
    }
    QGraphicsView::mouseReleaseEvent(event);
}

void NodeEditorView::contextMenuEvent(QContextMenuEvent* event)
{
    QMenu menu;

    QMenu* addMenu = menu.addMenu("Add Node");
    addMenu->addAction("Start",     [this, event]() { emit addNodeRequested("start",     mapToScene(event->pos())); });
    addMenu->addAction("End",       [this, event]() { emit addNodeRequested("end",       mapToScene(event->pos())); });
    addMenu->addSeparator();
    addMenu->addAction("LLM",       [this, event]() { emit addNodeRequested("llm",       mapToScene(event->pos())); });
    addMenu->addAction("Tool",      [this, event]() { emit addNodeRequested("tool",      mapToScene(event->pos())); });
    addMenu->addAction("Condition", [this, event]() { emit addNodeRequested("condition", mapToScene(event->pos())); });

    menu.addSeparator();
    menu.addAction("Reset Zoom", this, &NodeEditorView::resetZoom);
    menu.addAction("Fit All",    this, &NodeEditorView::fitAll);

    menu.exec(event->globalPos());
}

// ── Background grid ───────────────────────────────────────────

void NodeEditorView::drawBackground(QPainter* painter, const QRectF& rect)
{
    QGraphicsView::drawBackground(painter, rect);

    painter->setRenderHint(QPainter::Antialiasing, false);

    const int gridSize = 20;
    QColor gridColor(50, 50, 55);

    painter->setPen(QPen(gridColor, 0.5));

    qreal left = int(rect.left()) - (int(rect.left()) % gridSize);
    qreal top  = int(rect.top())  - (int(rect.top()) % gridSize);

    for (qreal x = left; x < rect.right(); x += gridSize) {
        painter->drawLine(QPointF(x, rect.top()), QPointF(x, rect.bottom()));
    }
    for (qreal y = top; y < rect.bottom(); y += gridSize) {
        painter->drawLine(QPointF(rect.left(), y), QPointF(rect.right(), y));
    }
}

} // namespace CppAgent
