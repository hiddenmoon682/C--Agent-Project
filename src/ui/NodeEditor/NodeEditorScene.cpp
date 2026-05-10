#include "NodeEditorScene.h"
#include "NodeItem.h"
#include "PortItem.h"
#include "ConnectionItem.h"
#include "common/Utils.h"
#include <QGraphicsSceneMouseEvent>
#include <QKeyEvent>
#include <QApplication>
#include <QClipboard>

namespace CppAgent {

NodeEditorScene::NodeEditorScene(QObject* parent)
    : QGraphicsScene(parent)
{
    setSceneRect(-2000, -2000, 4000, 4000);
}

// ── Node management ───────────────────────────────────────────

NodeItem* NodeEditorScene::addNode(const QString& type, const QPointF& pos,
                                   const QString& label)
{
    NodeDescriptor desc;
    desc.id    = Utils::generateId("node");
    desc.type  = type;
    desc.label = label.isEmpty() ? type : label;
    desc.x     = pos.x();
    desc.y     = pos.y();

    auto* item = new NodeItem(desc);
    addItem(item);
    item->setPos(pos);

    // Create default ports based on type
    if (type == "llm") {
        auto* inPrompt  = new PortItem("prompt",  PortDirection::Input,  PortDataType::String, item);
        auto* inCtx     = new PortItem("context", PortDirection::Input,  PortDataType::Json,   item);
        auto* outResp   = new PortItem("response", PortDirection::Output, PortDataType::String, item);
        auto* outStream = new PortItem("stream",   PortDirection::Output, PortDataType::Stream, item);
        item->addPort(inPrompt);
        item->addPort(inCtx);
        item->addPort(outResp);
        item->addPort(outStream);
    } else if (type == "tool") {
        auto* inParams  = new PortItem("parameters", PortDirection::Input,  PortDataType::Json,   item);
        auto* outResult = new PortItem("result",     PortDirection::Output, PortDataType::Json,   item);
        auto* outStdout = new PortItem("stdout",     PortDirection::Output, PortDataType::String, item);
        item->addPort(inParams);
        item->addPort(outResult);
        item->addPort(outStdout);
    } else if (type == "condition") {
        auto* in  = new PortItem("input", PortDirection::Input,  PortDataType::Any, item);
        auto* outT = new PortItem("true",  PortDirection::Output, PortDataType::Any, item);
        auto* outF = new PortItem("false", PortDirection::Output, PortDataType::Any, item);
        item->addPort(in);
        item->addPort(outT);
        item->addPort(outF);
    } else if (type == "start") {
        auto* out = new PortItem("output", PortDirection::Output, PortDataType::Json, item);
        item->addPort(out);
    } else if (type == "end") {
        auto* in = new PortItem("input", PortDirection::Input, PortDataType::Any, item);
        item->addPort(in);
    }

    item->layoutPorts();
    emit nodeAdded(desc.id);
    emit sceneModified();

    return item;
}

void NodeEditorScene::removeNode(NodeItem* node)
{
    if (!node) return;

    // Remove all connections to/from this node
    for (auto* port : node->inputPorts()) {
        auto conns = port->connections();
        for (auto* conn : conns) {
            removeConnection(conn);
        }
    }
    for (auto* port : node->outputPorts()) {
        auto conns = port->connections();
        for (auto* conn : conns) {
            removeConnection(conn);
        }
    }

    emit nodeRemoved(node->nodeId());
    removeItem(node);
    delete node;
    emit sceneModified();
}

NodeItem* NodeEditorScene::findNode(const QString& nodeId) const
{
    for (auto* item : items()) {
        auto* node = dynamic_cast<NodeItem*>(item);
        if (node && node->nodeId() == nodeId) return node;
    }
    return nullptr;
}

QList<NodeItem*> NodeEditorScene::allNodes() const
{
    QList<NodeItem*> nodes;
    for (auto* item : items()) {
        auto* node = dynamic_cast<NodeItem*>(item);
        if (node) nodes.append(node);
    }
    return nodes;
}

// ── Connection management ─────────────────────────────────────

bool NodeEditorScene::canConnect(PortItem* source, PortItem* target) const
{
    if (!source || !target) return false;
    if (source == target) return false;
    if (source->parentNode() == target->parentNode()) return false;
    if (source->direction() == target->direction()) return false;

    // Output -> Input is the only valid direction
    PortItem* out = (source->direction() == PortDirection::Output) ? source : target;
    PortItem* in  = (source->direction() == PortDirection::Input)  ? source : target;

    // Type compatibility
    if (out->dataType() != in->dataType() &&
        out->dataType() != PortDataType::Any &&
        in->dataType()  != PortDataType::Any) {
        return false;
    }

    // No duplicate connections on the same input port
    for (auto* conn : in->connections()) {
        if (conn->targetPort() == in) return false;
    }

    return true;
}

ConnectionItem* NodeEditorScene::addConnection(PortItem* source, PortItem* target)
{
    if (source->direction() == PortDirection::Input) {
        std::swap(source, target);
    }

    if (!canConnect(source, target)) return nullptr;

    auto* conn = new ConnectionItem(source, target);
    addItem(conn);
    emit connectionAdded(conn->id());
    emit sceneModified();
    return conn;
}

void NodeEditorScene::removeConnection(ConnectionItem* conn)
{
    if (!conn) return;
    emit connectionRemoved(conn->id());
    removeItem(conn);
    delete conn;
    emit sceneModified();
}

QList<ConnectionItem*> NodeEditorScene::allConnections() const
{
    QList<ConnectionItem*> conns;
    for (auto* item : items()) {
        auto* conn = dynamic_cast<ConnectionItem*>(item);
        if (conn) conns.append(conn);
    }
    return conns;
}

// ── Serialization ─────────────────────────────────────────────

WorkflowDescriptor NodeEditorScene::toWorkflowDescriptor() const
{
    WorkflowDescriptor wf;
    wf.name = "Untitled";

    for (auto* node : allNodes()) {
        NodeDescriptor nd;
        nd.id    = node->nodeId();
        nd.type  = node->nodeType();
        nd.label = node->label();
        nd.x     = node->pos().x();
        nd.y     = node->pos().y();
        wf.nodes.append(nd);
    }

    for (auto* conn : allConnections()) {
        if (!conn->sourcePort() || !conn->targetPort()) continue;

        ConnectionDescriptor cd;
        cd.id              = conn->id();
        cd.sourceNodeId    = conn->sourcePort()->parentNode()->nodeId();
        cd.sourcePortName  = conn->sourcePort()->portName();
        cd.targetNodeId    = conn->targetPort()->parentNode()->nodeId();
        cd.targetPortName  = conn->targetPort()->portName();
        wf.connections.append(cd);
    }

    return wf;
}

void NodeEditorScene::fromWorkflowDescriptor(const WorkflowDescriptor& wf)
{
    clear();

    for (const auto& nd : wf.nodes) {
        addNode(nd.type, QPointF(nd.x, nd.y), nd.label);
    }

    for (const auto& cd : wf.connections) {
        auto* srcNode = findNode(cd.sourceNodeId);
        auto* dstNode = findNode(cd.targetNodeId);
        if (!srcNode || !dstNode) continue;

        auto* srcPort = srcNode->portByName(cd.sourcePortName);
        auto* dstPort = dstNode->portByName(cd.targetPortName);
        if (srcPort && dstPort) {
            addConnection(srcPort, dstPort);
        }
    }
}

// ── Clipboard ─────────────────────────────────────────────────

void NodeEditorScene::copySelected()
{
    WorkflowDescriptor wf;
    for (auto* item : selectedItems()) {
        auto* node = dynamic_cast<NodeItem*>(item);
        if (node) {
            NodeDescriptor nd;
            nd.id    = node->nodeId();
            nd.type  = node->nodeType();
            nd.label = node->label();
            nd.x     = node->pos().x();
            nd.y     = node->pos().y();
            wf.nodes.append(nd);
        }
    }
    if (!wf.nodes.isEmpty()) {
        QJsonDocument doc(wf.toJson());
        QApplication::clipboard()->setText(doc.toJson(QJsonDocument::Compact));
    }
}

void NodeEditorScene::cutSelected()
{
    copySelected();
    auto selected = selectedItems();
    for (auto* item : selected) {
        auto* node = dynamic_cast<NodeItem*>(item);
        if (node) removeNode(node);
    }
}

void NodeEditorScene::paste()
{
    QByteArray data = QApplication::clipboard()->text().toUtf8();
    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (doc.isObject()) {
        WorkflowDescriptor wf = WorkflowDescriptor::fromJson(doc.object());
        for (auto& nd : wf.nodes) {
            nd.id = Utils::generateId("node");
            nd.x += 30;
            nd.y += 30;
            addNode(nd.type, QPointF(nd.x, nd.y), nd.label);
        }
    }
}

// ── Mouse events ──────────────────────────────────────────────

void NodeEditorScene::mousePressEvent(QGraphicsSceneMouseEvent* event)
{
    if (event->button() == Qt::LeftButton) {
        QGraphicsItem* item = itemAt(event->scenePos(), {});
        auto* port = dynamic_cast<PortItem*>(item);

        if (port) {
            m_draggingPort = port;
            m_dragStartPos = event->scenePos();

            m_pendingConnection = new ConnectionItem(port, nullptr);
            addItem(m_pendingConnection);
            event->accept();
            return;
        }
    }
    QGraphicsScene::mousePressEvent(event);
}

void NodeEditorScene::mouseMoveEvent(QGraphicsSceneMouseEvent* event)
{
    if (m_pendingConnection) {
        m_pendingConnection->updatePath();
        event->accept();
        return;
    }
    QGraphicsScene::mouseMoveEvent(event);
}

void NodeEditorScene::mouseReleaseEvent(QGraphicsSceneMouseEvent* event)
{
    if (m_pendingConnection) {
        QGraphicsItem* targetItem = itemAt(event->scenePos(), {});
        PortItem* targetPort = dynamic_cast<PortItem*>(targetItem);

        if (targetPort && canConnect(m_draggingPort, targetPort)) {
            addConnection(m_draggingPort, targetPort);
        }

        removeItem(m_pendingConnection);
        delete m_pendingConnection;
        m_pendingConnection = nullptr;
        m_draggingPort = nullptr;
        event->accept();
        return;
    }
    QGraphicsScene::mouseReleaseEvent(event);
}

void NodeEditorScene::keyPressEvent(QKeyEvent* event)
{
    if (event->key() == Qt::Key_Delete || event->key() == Qt::Key_Backspace) {
        auto selected = selectedItems();
        for (auto* item : selected) {
            auto* node = dynamic_cast<NodeItem*>(item);
            if (node) {
                removeNode(node);
            } else {
                auto* conn = dynamic_cast<ConnectionItem*>(item);
                if (conn) removeConnection(conn);
            }
        }
        event->accept();
        return;
    }

    if (event->matches(QKeySequence::Copy)) {
        copySelected();
        event->accept();
        return;
    }

    if (event->matches(QKeySequence::Cut)) {
        cutSelected();
        event->accept();
        return;
    }

    if (event->matches(QKeySequence::Paste)) {
        paste();
        event->accept();
        return;
    }

    QGraphicsScene::keyPressEvent(event);
}

} // namespace CppAgent
