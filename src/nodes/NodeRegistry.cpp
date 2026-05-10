#include "NodeRegistry.h"
#include "NodeBase.h"
#include "LLMNode.h"
#include "ToolNode.h"
#include "ConditionNode.h"
#include "StartEndNode.h"

namespace CppAgent {

NodeRegistry* NodeRegistry::s_instance = nullptr;

NodeRegistry* NodeRegistry::instance()
{
    if (!s_instance) {
        s_instance = new NodeRegistry();
    }
    return s_instance;
}

NodeRegistry::NodeRegistry(QObject* parent)
    : QObject(parent)
{
    registerBuiltInTypes();
}

void NodeRegistry::registerType(const QString& typeName, NodeFactory factory)
{
    m_factories[typeName] = std::move(factory);
}

NodeBase* NodeRegistry::createNode(const QString& typeName,
                                   const NodeDescriptor& descriptor,
                                   SharedContext* context,
                                   MessageBus* bus,
                                   QObject* parent) const
{
    auto it = m_factories.find(typeName);
    if (it == m_factories.end()) return nullptr;
    return it.value()(descriptor, context, bus, parent);
}

QStringList NodeRegistry::registeredTypes() const
{
    return m_factories.keys();
}

bool NodeRegistry::isRegistered(const QString& typeName) const
{
    return m_factories.contains(typeName);
}

void NodeRegistry::registerBuiltInTypes()
{
    registerType("start", [](const NodeDescriptor& d, SharedContext* c, MessageBus* b, QObject* p) {
        return new StartNode(d, c, b, p);
    });
    registerType("end", [](const NodeDescriptor& d, SharedContext* c, MessageBus* b, QObject* p) {
        return new EndNode(d, c, b, p);
    });
    registerType("llm", [](const NodeDescriptor& d, SharedContext* c, MessageBus* b, QObject* p) {
        return new LLMNode(d, c, b, p);
    });
    registerType("tool", [](const NodeDescriptor& d, SharedContext* c, MessageBus* b, QObject* p) {
        return new ToolNode(d, c, b, p);
    });
    registerType("condition", [](const NodeDescriptor& d, SharedContext* c, MessageBus* b, QObject* p) {
        return new ConditionNode(d, c, b, p);
    });
}

} // namespace CppAgent
