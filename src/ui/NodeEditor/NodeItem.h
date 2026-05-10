#ifndef CPPAGENT_NODEITEM_H
#define CPPAGENT_NODEITEM_H

#include <QGraphicsRectItem>
#include <QList>
#include "common/Types.h"

namespace CppAgent {

class PortItem;

/// Visual representation of a workflow node in the editor.
/// Displays node title, type icon, and input/output ports.
/// Supports drag-to-move and selection.
class NodeItem : public QGraphicsRectItem {
public:
    enum { Type = QGraphicsItem::UserType + 1 };

    NodeItem(const NodeDescriptor& descriptor, QGraphicsItem* parent = nullptr);

    int type() const override { return Type; }

    QString nodeId()  const { return m_descriptor.id; }
    QString nodeType() const { return m_descriptor.type; }
    QString label()   const { return m_descriptor.label; }
    NodeDescriptor descriptor() const { return m_descriptor; }

    void addPort(PortItem* port);
    QList<PortItem*> inputPorts() const  { return m_inputPorts; }
    QList<PortItem*> outputPorts() const { return m_outputPorts; }
    PortItem* portByName(const QString& name) const;

    /// Recalculates the node's geometry based on port counts.
    void layoutPorts();

    void setNodeState(NodeState state);
    NodeState nodeState() const { return m_nodeState; }

    // QGraphicsItem
    QRectF boundingRect() const override;
    void paint(QPainter* painter,
               const QStyleOptionGraphicsItem* option,
               QWidget* widget) override;

protected:
    QVariant itemChange(GraphicsItemChange change, const QVariant& value) override;

private:
    QColor colorForState() const;
    QColor colorForType() const;

    NodeDescriptor  m_descriptor;
    QList<PortItem*> m_inputPorts;
    QList<PortItem*> m_outputPorts;
    NodeState       m_nodeState = NodeState::Idle;

    static constexpr qreal MIN_WIDTH  = 160.0;
    static constexpr qreal HEADER_H   = 28.0;
    static constexpr qreal PORT_AREA_PAD = 8.0;
};

} // namespace CppAgent

#endif // CPPAGENT_NODEITEM_H
