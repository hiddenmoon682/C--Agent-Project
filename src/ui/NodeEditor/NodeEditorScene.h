#ifndef CPPAGENT_NODEEDITORSCENE_H
#define CPPAGENT_NODEEDITORSCENE_H

#include <QGraphicsScene>
#include "common/Types.h"

namespace CppAgent {

class NodeItem;
class PortItem;
class ConnectionItem;

/// Manages the node graph: creation, deletion, connection, and serialization.
/// All editing operations go through UndoStack for undo/redo support.
class NodeEditorScene : public QGraphicsScene {
    Q_OBJECT
public:
    explicit NodeEditorScene(QObject* parent = nullptr);

    // ── Node management ───────────────────────────────────────
    NodeItem* addNode(const QString& type, const QPointF& pos,
                      const QString& label = {});
    void removeNode(NodeItem* node);
    NodeItem* findNode(const QString& nodeId) const;
    QList<NodeItem*> allNodes() const;

    // ── Connection management ─────────────────────────────────
    ConnectionItem* addConnection(PortItem* source, PortItem* target);
    void removeConnection(ConnectionItem* conn);
    QList<ConnectionItem*> allConnections() const;

    // ── Serialization ─────────────────────────────────────────
    WorkflowDescriptor toWorkflowDescriptor() const;
    void fromWorkflowDescriptor(const WorkflowDescriptor& wf);

    // ── Clipboard ─────────────────────────────────────────────
    void copySelected();
    void cutSelected();
    void paste();

signals:
    void nodeAdded(const QString& nodeId);
    void nodeRemoved(const QString& nodeId);
    void connectionAdded(const QString& connId);
    void connectionRemoved(const QString& connId);
    void sceneModified();

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent* event) override;
    void mouseMoveEvent(QGraphicsSceneMouseEvent* event) override;
    void mouseReleaseEvent(QGraphicsSceneMouseEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;

private:
    bool canConnect(PortItem* source, PortItem* target) const;

    // Temporary state during connection drag
    PortItem*       m_draggingPort = nullptr;
    ConnectionItem* m_pendingConnection = nullptr;
    QPointF         m_dragStartPos;
};

} // namespace CppAgent

#endif // CPPAGENT_NODEEDITORSCENE_H
