#ifndef CPPAGENT_NODEREGISTRY_H
#define CPPAGENT_NODEREGISTRY_H

#include <QObject>
#include <QHash>
#include <functional>

namespace CppAgent {

class NodeBase;
class SharedContext;
class MessageBus;
struct NodeDescriptor;

using NodeFactory = std::function<NodeBase*(const NodeDescriptor&,
                                            SharedContext*,
                                            MessageBus*,
                                            QObject*)>;

/// Registry of node types. Register your custom node types here so
/// WorkflowEngine can instantiate them by name at runtime.
class NodeRegistry : public QObject {
    Q_OBJECT
public:
    static NodeRegistry* instance();

    void registerType(const QString& typeName, NodeFactory factory);
    NodeBase* createNode(const QString& typeName,
                         const NodeDescriptor& descriptor,
                         SharedContext* context,
                         MessageBus* bus,
                         QObject* parent = nullptr) const;

    QStringList registeredTypes() const;
    bool isRegistered(const QString& typeName) const;

    /// Register all built-in node types.
    void registerBuiltInTypes();

private:
    explicit NodeRegistry(QObject* parent = nullptr);
    static NodeRegistry* s_instance;

    QHash<QString, NodeFactory> m_factories;
};

} // namespace CppAgent

#endif // CPPAGENT_NODEREGISTRY_H
