#ifndef CPPAGENT_CONSTANTS_H
#define CPPAGENT_CONSTANTS_H

#include <QString>

namespace CppAgent {
namespace Constants {

// ── Application ────────────────────────────────────────────────
inline const QString APP_NAME        = "C++Agent";
inline const QString APP_VERSION     = "0.1.0";
inline const QString APP_ORG         = "CppAgentTeam";
inline const QString APP_DOMAIN      = "cppagent.local";

// ── File extensions ────────────────────────────────────────────
inline const QString WORKFLOW_EXT    = ".wag";  // workflow agent graph

// ── Message Bus topics ─────────────────────────────────────────
inline const QString TOPIC_AGENT_STATE   = "agent.state";
inline const QString TOPIC_AGENT_LOG     = "agent.log";
inline const QString TOPIC_NODE_STATE    = "node.state";
inline const QString TOPIC_TOOL_RESULT   = "tool.result";
inline const QString TOPIC_WORKFLOW_CTRL = "workflow.control";
inline const QString TOPIC_LLM_CHUNK     = "llm.chunk";

// ── Defaults ───────────────────────────────────────────────────
inline const int    DEFAULT_AGENT_TIMEOUT_SEC = 300;
inline const int    DEFAULT_TOOL_TIMEOUT_SEC  = 60;
inline const int    MAX_LOG_ENTRIES           = 10000;
inline const int    NODE_GRID_SIZE            = 20;
inline const qreal  NODE_WIDTH               = 180.0;
inline const qreal  NODE_PORT_SPACING         = 22.0;
inline const qreal  CONNECTION_BEZIER_OFFSET  = 80.0;

// ── LLM API ────────────────────────────────────────────────────
inline const QString DEFAULT_LLM_ENDPOINT = "https://api.anthropic.com/v1/messages";
inline const QString DEFAULT_LLM_MODEL    = "claude-sonnet-4-6";

} // namespace Constants
} // namespace CppAgent

#endif // CPPAGENT_CONSTANTS_H
