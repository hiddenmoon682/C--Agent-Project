#include "NodeItem.h"
#include "PortItem.h"
#include "ConnectionItem.h"
#include <QPainter>
#include <QFont>
#include <QGraphicsScene>

namespace CppAgent {

NodeItem::NodeItem(const NodeDescriptor& descriptor, QGraphicsItem* parent)
    : QGraphicsRectItem(parent)
    , m_descriptor(descriptor)
{
    setFlag(QGraphicsItem::ItemIsMovable, true);
    setFlag(QGraphicsItem::ItemIsSelectable, true);
    setFlag(QGraphicsItem::ItemSendsGeometryChanges, true);
    setZValue(2);

    setPos(m_descriptor.x, m_descriptor.y);
}

void NodeItem::addPort(PortItem* port)
{
    if (port->direction() == PortDirection::Input) {
        m_inputPorts.append(port);
    } else {
        m_outputPorts.append(port);
    }
}

PortItem* NodeItem::portByName(const QString& name) const
{
    for (auto* p : m_inputPorts) {
        if (p->portName() == name) return p;
    }
    for (auto* p : m_outputPorts) {
        if (p->portName() == name) return p;
    }
    return nullptr;
}

void NodeItem::layoutPorts()
{
    qreal height = HEADER_H + PORT_AREA_PAD;
    qreal maxPorts = qMax(m_inputPorts.size(), m_outputPorts.size());
    height += maxPorts * 22.0 + PORT_AREA_PAD;

    setRect(0, 0, MIN_WIDTH, height);

    // Position input ports on the left
    qreal y = HEADER_H + PORT_AREA_PAD + 11;
    for (auto* port : m_inputPorts) {
        port->setPos(0, y - rect().top());
        y += 22.0;
    }

    // Position output ports on the right
    y = HEADER_H + PORT_AREA_PAD + 11;
    for (auto* port : m_outputPorts) {
        port->setPos(MIN_WIDTH, y - rect().top());
        y += 22.0;
    }
}

void NodeItem::setNodeState(NodeState state)
{
    m_nodeState = state;
    update();
}

QRectF NodeItem::boundingRect() const
{
    return rect().adjusted(-4, -4, 4, 4);
}

void NodeItem::paint(QPainter* painter,
                     const QStyleOptionGraphicsItem* /*option*/,
                     QWidget*)
{
    painter->setRenderHint(QPainter::Antialiasing);

    QRectF r = rect();
    QColor bgColor = QColor(50, 50, 55);
    QColor headerColor = colorForType();

    if (isSelected()) {
        headerColor = headerColor.lighter(130);
    }

    // State overlay
    if (m_nodeState == NodeState::Running) {
        headerColor = QColor(60, 180, 220); // cyan pulse
    } else if (m_nodeState == NodeState::Success) {
        headerColor = QColor(80, 200, 80);  // green
    } else if (m_nodeState == NodeState::Failed) {
        headerColor = QColor(220, 60, 60);  // red
    }

    // Body
    painter->setPen(Qt::NoPen);
    painter->setBrush(bgColor);
    painter->drawRoundedRect(r, 6, 6);

    // Header
    QRectF headerRect(r.x(), r.y(), r.width(), HEADER_H);
    painter->setBrush(headerColor);
    QPainterPath headerPath;
    headerPath.addRoundedRect(headerRect, 6, 6);
    headerPath.addRect(r.x(), r.y() + HEADER_H - 6, r.width(), 6); // square bottom
    painter->drawPath(headerPath.simplified());

    // Title text
    painter->setPen(Qt::white);
    painter->setFont(QFont("Segoe UI", 10, QFont::Bold));
    painter->drawText(headerRect.adjusted(8, 0, -8, 0),
                      Qt::AlignVCenter | Qt::AlignLeft,
                      m_descriptor.label);

    // Port labels
    painter->setFont(QFont("Segoe UI", 8));
    painter->setPen(QColor(180, 180, 180));

    qreal y = HEADER_H + PORT_AREA_PAD + 14;
    for (auto* port : m_inputPorts) {
        painter->drawText(QRectF(10, y - 7, MIN_WIDTH / 2 - 14, 14),
                          Qt::AlignVCenter | Qt::AlignLeft,
                          port->portName());
        y += 22.0;
    }

    y = HEADER_H + PORT_AREA_PAD + 14;
    for (auto* port : m_outputPorts) {
        painter->drawText(QRectF(MIN_WIDTH / 2 + 4, y - 7, MIN_WIDTH / 2 - 14, 14),
                          Qt::AlignVCenter | Qt::AlignRight,
                          port->portName());
        y += 22.0;
    }

    // Selection border
    if (isSelected()) {
        painter->setPen(QPen(QColor(255, 180, 50), 2));
        painter->setBrush(Qt::NoBrush);
        painter->drawRoundedRect(r.adjusted(0.5, 0.5, -0.5, -0.5), 6, 6);
    }
}

QColor NodeItem::colorForState() const
{
    switch (m_nodeState) {
        case NodeState::Idle:    return QColor(100, 100, 110);
        case NodeState::Running: return QColor(60, 180, 220);
        case NodeState::Success: return QColor(80, 200, 80);
        case NodeState::Failed:  return QColor(220, 60, 60);
        case NodeState::Skipped: return QColor(160, 160, 80);
        default:                 return QColor(100, 100, 110);
    }
}

QColor NodeItem::colorForType() const
{
    if (m_descriptor.type == "start")     return QColor(80, 180, 80);
    if (m_descriptor.type == "end")       return QColor(200, 100, 100);
    if (m_descriptor.type == "llm")       return QColor(140, 100, 220);
    if (m_descriptor.type == "tool")      return QColor(60, 140, 200);
    if (m_descriptor.type == "condition") return QColor(220, 160, 50);
    return QColor(100, 100, 110);
}

QVariant NodeItem::itemChange(GraphicsItemChange change, const QVariant& value)
{
    if (change == ItemPositionHasChanged && scene()) {
        // Update all connections when node moves
        for (auto* port : m_inputPorts) {
            for (auto* conn : port->connections()) {
                conn->updatePath();
            }
        }
        for (auto* port : m_outputPorts) {
            for (auto* conn : port->connections()) {
                conn->updatePath();
            }
        }
    }
    return QGraphicsRectItem::itemChange(change, value);
}

} // namespace CppAgent
