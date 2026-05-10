#include "AgentManager.h"
#include "Agent.h"
#include "SharedContext.h"
#include <QDebug>

namespace CppAgent {

AgentManager::AgentManager(QObject* parent)
    : QObject(parent)
    , m_sharedContext(new SharedContext(this))
{
}

AgentManager::~AgentManager()
{
    stopAll();
}

Agent* AgentManager::createAgent(const AgentConfig& config)
{
    if (m_agents.contains(config.id)) {
        qWarning() << "Agent with id" << config.id << "already exists";
        return nullptr;
    }

    auto* agent = new Agent(config, m_sharedContext, this);

    connect(agent, &Agent::stateChanged, this, &AgentManager::agentStateChanged);
    connect(agent, &Agent::logMessage, this, [this](const QString& id, LogLevel level, const QString& msg) {
        emit globalLog(id, level, msg);
    });
    connect(agent, &Agent::errorOccurred, this, [this](const QString& id, const QString& err) {
        emit globalLog(id, LogLevel::Error, err);
    });

    m_agents.insert(config.id, agent);
    emit agentAdded(config.id, config.name);

    return agent;
}

void AgentManager::removeAgent(const QString& agentId)
{
    auto* agent = m_agents.take(agentId);
    if (agent) {
        agent->stop();
        agent->deleteLater();
        emit agentRemoved(agentId);
    }
}

Agent* AgentManager::agent(const QString& agentId) const
{
    return m_agents.value(agentId, nullptr);
}

QList<Agent*> AgentManager::allAgents() const
{
    return m_agents.values();
}

AgentState AgentManager::agentState(const QString& agentId) const
{
    auto* a = agent(agentId);
    return a ? a->state() : AgentState::Idle;
}

void AgentManager::startAgent(const QString& agentId)
{
    if (auto* a = agent(agentId)) a->start();
}

void AgentManager::pauseAgent(const QString& agentId)
{
    if (auto* a = agent(agentId)) a->pause();
}

void AgentManager::resumeAgent(const QString& agentId)
{
    if (auto* a = agent(agentId)) a->resume();
}

void AgentManager::stopAgent(const QString& agentId)
{
    if (auto* a = agent(agentId)) a->stop();
}

void AgentManager::startAll()
{
    for (auto* a : m_agents) a->start();
}

void AgentManager::stopAll()
{
    for (auto* a : m_agents) a->stop();
}

} // namespace CppAgent
