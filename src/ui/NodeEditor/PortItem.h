#ifndef CPPAGENT_PORTITEM_H
#define CPPAGENT_PORTITEM_H

#include <QGraphicsEllipseItem>
#include "common/Types.h"

namespace CppAgent {

class NodeItem;
class ConnectionItem;

/// Visual representation of a node port (input or output pin).
/// Ports can be dragged to create ConnectionItems between nodes.
class PortItem : public QGraphicsEllipseItem {
public:
    PortItem(const QString& name,
             PortDirection direction,
             PortDataType dataType,
             NodeItem* parentNode);

    QString      portName() const    { return m_name; }
    PortDirection direction() const  { return m_direction; }
    PortDataType dataType() const    { return m_dataType; }
    NodeItem*    parentNode() const  { return m_parentNode; }

    QList<ConnectionItem*> connections() const { return m_connections; }
    void addConnection(ConnectionItem* conn);
    void removeConnection(ConnectionItem* conn);

    QPointF centerInScene() const;

    // QGraphicsItem
    QRectF boundingRect() const override;
    QPainterPath shape() const override;
    void paint(QPainter* painter,
               const QStyleOptionGraphicsItem* option,
               QWidget* widget) override;

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent* event) override;
    void mouseMoveEvent(QGraphicsSceneMouseEvent* event) override;
    void mouseReleaseEvent(QGraphicsSceneMouseEvent* event) override;

private:
    QColor colorForType() const;

    QString        m_name;
    PortDirection  m_direction;
    PortDataType   m_dataType;
    NodeItem*      m_parentNode = nullptr;
    QList<ConnectionItem*> m_connections;

    static constexpr qreal RADIUS = 6.0;
};

} // namespace CppAgent

#endif // CPPAGENT_PORTITEM_H
