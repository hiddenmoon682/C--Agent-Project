#ifndef CPPAGENT_NODEEDITORVIEW_H
#define CPPAGENT_NODEEDITORVIEW_H

#include <QGraphicsView>

namespace CppAgent {

class NodeEditorScene;

/// QGraphicsView wrapper for the node editor.
/// Provides pan (middle-mouse drag), zoom (scroll wheel), and
/// a context menu for adding nodes.
class NodeEditorView : public QGraphicsView {
    Q_OBJECT
public:
    explicit NodeEditorView(NodeEditorScene* scene, QWidget* parent = nullptr);

    void resetZoom();
    void zoomIn();
    void zoomOut();
    void fitAll();

signals:
    void addNodeRequested(const QString& nodeType, const QPointF& scenePos);

protected:
    void wheelEvent(QWheelEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void contextMenuEvent(QContextMenuEvent* event) override;
    void drawBackground(QPainter* painter, const QRectF& rect) override;

private:
    void setZoomLevel(qreal scale);

    bool    m_panning = false;
    QPoint  m_panStart;
    qreal   m_zoomLevel = 1.0;
    static constexpr qreal ZOOM_MIN = 0.1;
    static constexpr qreal ZOOM_MAX = 5.0;
    static constexpr qreal ZOOM_STEP = 1.15;
};

} // namespace CppAgent

#endif // CPPAGENT_NODEEDITORVIEW_H
