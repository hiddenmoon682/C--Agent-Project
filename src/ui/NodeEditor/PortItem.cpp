#include "PortItem.h"
#include "NodeItem.h"
#include "ConnectionItem.h"
#include <QPainter>
#include <QGraphicsScene>
#include <QGraphicsSceneMouseEvent>
#include <QCursor>

namespace CppAgent {

PortItem::PortItem(const QString& name,
                   PortDirection direction,
                   PortDataType dataType,
                   NodeItem* parentNode)
    : QGraphicsEllipseItem(-RADIUS, -RADIUS, RADIUS * 2, RADIUS * 2, parentNode)
    , m_name(name)
    , m_direction(direction)
    , m_dataType(dataType)
    , m_parentNode(parentNode)
{
    setAcceptHoverEvents(true);
    setCursor(Qt::CrossCursor);
    setFlag(QGraphicsItem::ItemSendsScenePositionChanges, true);
    setZValue(1);
}

void PortItem::addConnection(ConnectionItem* conn)
{
    if (!m_connections.contains(conn)) {
        m_connections.append(conn);
    }
}

void PortItem::removeConnection(ConnectionItem* conn)
{
    m_connections.removeAll(conn);
}

QPointF PortItem::centerInScene() const
{
    return mapToScene(QPointF(0, 0));
}

QRectF PortItem::boundingRect() const
{
    return QRectF(-RADIUS - 1, -RADIUS - 1, (RADIUS + 1) * 2, (RADIUS + 1) * 2);
}

QPainterPath PortItem::shape() const
{
    QPainterPath path;
    path.addEllipse(boundingRect().adjusted(-2, -2, 2, 2));
    return path;
}

void PortItem::paint(QPainter* painter,
                     const QStyleOptionGraphicsItem*,
                     QWidget*)
{
    painter->setRenderHint(QPainter::Antialiasing);
    painter->setPen(QPen(colorForType().darker(120), 1.5));
    painter->setBrush(isUnderMouse() ? colorForType().lighter(130) : colorForType());
    painter->drawEllipse(QPointF(0, 0), RADIUS, RADIUS);
}

QColor PortItem::colorForType() const
{
    switch (m_dataType) {
        case PortDataType::String:  return QColor(100, 180, 100); // green
        case PortDataType::Number:  return QColor(100, 150, 220); // blue
        case PortDataType::Boolean: return QColor(220, 160, 80);  // orange
        case PortDataType::Json:    return QColor(180, 130, 220); // purple
        case PortDataType::Stream:  return QColor(80, 200, 200);  // cyan
        case PortDataType::Any:     return QColor(180, 180, 180); // gray
    }
    return Qt::gray;
}

void PortItem::mousePressEvent(QGraphicsSceneMouseEvent* event)
{
    // Delegate to scene — the NodeEditorScene handles connection creation.
    // PortItem itself only provides visual feedback.
    QGraphicsEllipseItem::mousePressEvent(event);
}

void PortItem::mouseMoveEvent(QGraphicsSceneMouseEvent* event)
{
    QGraphicsEllipseItem::mouseMoveEvent(event);
}

void PortItem::mouseReleaseEvent(QGraphicsSceneMouseEvent* event)
{
    QGraphicsEllipseItem::mouseReleaseEvent(event);
}

} // namespace CppAgent
