#ifndef CPPAGENT_AGENTMANAGER_H
#define CPPAGENT_AGENTMANAGER_H

#include <QObject>
#include <QHash>
#include "common/Types.h"

namespace CppAgent {

class Agent;
class SharedContext;

/// Manages the lifecycle of all agents in the system.
/// Owns the SharedContext that agents use for collaboration.
class AgentManager : public QObject {
    Q_OBJECT
public:
    explicit AgentManager(QObject* parent = nullptr);
    ~AgentManager() override;

    SharedContext* sharedContext() const { return m_sharedContext; }

    /// Create and register a new agent. Returns the agent, nullptr on duplicate ID.
    Agent* createAgent(const AgentConfig& config);

    void removeAgent(const QString& agentId);
    Agent* agent(const QString& agentId) const;
    QList<Agent*> allAgents() const;

    AgentState agentState(const QString& agentId) const;

public slots:
    void startAgent(const QString& agentId);
    void pauseAgent(const QString& agentId);
    void resumeAgent(const QString& agentId);
    void stopAgent(const QString& agentId);
    void startAll();
    void stopAll();

signals:
    void agentAdded(const QString& agentId, const QString& name);
    void agentRemoved(const QString& agentId);
    void agentStateChanged(const QString& agentId, AgentState state);
    void globalLog(const QString& agentId, LogLevel level, const QString& message);

private:
    SharedContext*       m_sharedContext = nullptr;
    QHash<QString, Agent*> m_agents;
};

} // namespace CppAgent

#endif // CPPAGENT_AGENTMANAGER_H
