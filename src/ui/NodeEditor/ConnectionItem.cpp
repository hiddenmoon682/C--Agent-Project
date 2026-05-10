#include "ConnectionItem.h"
#include "PortItem.h"
#include "NodeItem.h"
#include "common/Utils.h"
#include <QPainter>
#include <QtMath>

namespace CppAgent {

ConnectionItem::ConnectionItem(PortItem* source, PortItem* target,
                               QGraphicsItem* parent)
    : QGraphicsPathItem(parent)
    , m_source(source)
    , m_target(target)
    , m_id(Utils::generateId("conn"))
{
    setZValue(0);
    setFlag(QGraphicsItem::ItemIsSelectable, true);

    if (m_source) m_source->addConnection(this);
    if (m_target) m_target->addConnection(this);

    updatePath();
}

ConnectionItem::~ConnectionItem()
{
    if (m_source) m_source->removeConnection(this);
    if (m_target) m_target->removeConnection(this);
}

void ConnectionItem::updatePath()
{
    if (!m_source) return;

    QPointF start = m_source->centerInScene();
    QPointF end   = m_target ? m_target->centerInScene() : start;

    qreal dx = qAbs(end.x() - start.x());
    qreal offset = qMax(dx * 0.5, 80.0);

    QPainterPath p;
    p.moveTo(start);
    p.cubicTo(QPointF(start.x() + offset, start.y()),
              QPointF(end.x() - offset, end.y()),
              end);
    setPath(p);
}

QRectF ConnectionItem::boundingRect() const
{
    return path().boundingRect().adjusted(-8, -8, 8, 8);
}

QPainterPath ConnectionItem::shape() const
{
    QPainterPathStroker stroker;
    stroker.setWidth(12);
    return stroker.createStroke(path());
}

void ConnectionItem::paint(QPainter* painter,
                           const QStyleOptionGraphicsItem* option,
                           QWidget*)
{
    Q_UNUSED(option)
    painter->setRenderHint(QPainter::Antialiasing);

    QColor color = isSelected() ? QColor(255, 180, 50) : QColor(160, 160, 160);
    qreal width = isSelected() ? 2.5 : 1.8;

    painter->setPen(QPen(color, width, Qt::SolidLine, Qt::RoundCap));
    painter->drawPath(path());

    // Draw arrowhead at target end
    if (m_target) {
        QPointF end = m_target->centerInScene();
        // Find direction at end of bezier
        QPointF ctrl = QPointF(
            end.x() - qMax(qAbs(end.x() - m_source->centerInScene().x()) * 0.5, 80.0),
            end.y()
        );
        drawArrowHead(painter, end, ctrl);
    }
}

void ConnectionItem::drawArrowHead(QPainter* painter, QPointF tip, QPointF from) const
{
    QLineF line(tip, from);
    if (line.length() < 1) return;

    qreal arrowSize = 8.0;
    double angle = qAtan2(-line.dy(), -line.dx());

    QPointF p1 = tip + QPointF(qCos(angle + M_PI / 7) * arrowSize,
                                qSin(angle + M_PI / 7) * arrowSize);
    QPointF p2 = tip + QPointF(qCos(angle - M_PI / 7) * arrowSize,
                                qSin(angle - M_PI / 7) * arrowSize);

    painter->setBrush(painter->pen().color());
    painter->drawPolygon(QPolygonF({tip, p1, p2}));
}

} // namespace CppAgent
