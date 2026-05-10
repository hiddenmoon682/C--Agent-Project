#ifndef CPPAGENT_CONNECTIONITEM_H
#define CPPAGENT_CONNECTIONITEM_H

#include <QGraphicsPathItem>

namespace CppAgent {

class PortItem;

/// A bezier-curve connection between two PortItems.
/// Renders as a smooth curve with an arrowhead at the target end.
class ConnectionItem : public QGraphicsPathItem {
public:
    ConnectionItem(PortItem* source, PortItem* target,
                   QGraphicsItem* parent = nullptr);
    ~ConnectionItem() override;

    PortItem* sourcePort() const { return m_source; }
    PortItem* targetPort() const { return m_target; }
    QString   id() const         { return m_id; }

    void updatePath();

    // QGraphicsItem
    QRectF boundingRect() const override;
    QPainterPath shape() const override;
    void paint(QPainter* painter,
               const QStyleOptionGraphicsItem* option,
               QWidget* widget) override;

private:
    void drawArrowHead(QPainter* painter, QPointF tip, QPointF from) const;

    PortItem* m_source = nullptr;
    PortItem* m_target = nullptr;
    QString   m_id;
};

} // namespace CppAgent

#endif // CPPAGENT_CONNECTIONITEM_H
