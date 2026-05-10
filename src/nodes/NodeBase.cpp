#include "NodeBase.h"
#include "core/MessageBus.h"
#include "core/SharedContext.h"
#include "common/Constants.h"

namespace CppAgent {

NodeBase::NodeBase(const NodeDescriptor& descriptor,
                   SharedContext* context,
                   MessageBus* bus,
                   QObject* parent)
    : QObject(parent)
    , m_descriptor(descriptor)
    , m_sharedContext(context)
    , m_messageBus(bus)
{
}

void NodeBase::setState(NodeState s)
{
    if (m_state == s) return;
    m_state = s;
    emit stateChanged(m_descriptor.id, s);

    QJsonObject payload;
    payload["nodeId"] = m_descriptor.id;
    payload["nodeType"] = m_descriptor.type;
    payload["state"] = nodeStateToString(s);
    m_messageBus->publish(Constants::TOPIC_NODE_STATE, payload);
}

} // namespace CppAgent
