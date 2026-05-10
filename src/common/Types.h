#ifndef CPPAGENT_TYPES_H
#define CPPAGENT_TYPES_H

#include <QString>
#include <QJsonObject>
#include <QJsonArray>
#include <QUuid>
#include <QDateTime>
#include <QVariantMap>

namespace CppAgent {

// ── Agent States ───────────────────────────────────────────────
enum class AgentState {
    Idle,
    Running,
    Paused,
    WaitingForInput,
    Error,
    Completed
};

inline QString agentStateToString(AgentState s) {
    switch (s) {
        case AgentState::Idle:            return "Idle";
        case AgentState::Running:         return "Running";
        case AgentState::Paused:          return "Paused";
        case AgentState::WaitingForInput: return "WaitingForInput";
        case AgentState::Error:           return "Error";
        case AgentState::Completed:       return "Completed";
    }
    return "Unknown";
}

// ── Node States ────────────────────────────────────────────────
enum class NodeState {
    Idle,
    Queued,
    Running,
    Success,
    Failed,
    Skipped
};

inline QString nodeStateToString(NodeState s) {
    switch (s) {
        case NodeState::Idle:    return "Idle";
        case NodeState::Queued:  return "Queued";
        case NodeState::Running: return "Running";
        case NodeState::Success: return "Success";
        case NodeState::Failed:  return "Failed";
        case NodeState::Skipped: return "Skipped";
    }
    return "Unknown";
}

// ── Port Types ─────────────────────────────────────────────────
enum class PortDirection { Input, Output };

enum class PortDataType {
    String,
    Number,
    Boolean,
    Json,
    Stream,
    Any
};

inline QString portDataTypeToString(PortDataType t) {
    switch (t) {
        case PortDataType::String:  return "String";
        case PortDataType::Number:  return "Number";
        case PortDataType::Boolean: return "Boolean";
        case PortDataType::Json:    return "Json";
        case PortDataType::Stream:  return "Stream";
        case PortDataType::Any:     return "Any";
    }
    return "Unknown";
}

// ── Data Packet ────────────────────────────────────────────────
struct DataPacket {
    QString     sourceNodeId;
    QString     sourcePortName;
    QVariant    value;
    QDateTime   timestamp = QDateTime::currentDateTime();

    QJsonObject toJson() const {
        QJsonObject obj;
        obj["sourceNodeId"]   = sourceNodeId;
        obj["sourcePortName"] = sourcePortName;
        obj["value"]          = QJsonValue::fromVariant(value);
        obj["timestamp"]      = timestamp.toString(Qt::ISODate);
        return obj;
    }

    static DataPacket fromJson(const QJsonObject& obj) {
        DataPacket p;
        p.sourceNodeId   = obj["sourceNodeId"].toString();
        p.sourcePortName = obj["sourcePortName"].toString();
        p.value          = obj["value"].toVariant();
        p.timestamp      = QDateTime::fromString(obj["timestamp"].toString(), Qt::ISODate);
        return p;
    }
};

// ── Log Level ──────────────────────────────────────────────────
enum class LogLevel {
    Debug,
    Info,
    Warning,
    Error,
    Fatal
};

inline QString logLevelToString(LogLevel l) {
    switch (l) {
        case LogLevel::Debug:   return "DEBUG";
        case LogLevel::Info:    return "INFO";
        case LogLevel::Warning: return "WARN";
        case LogLevel::Error:   return "ERROR";
        case LogLevel::Fatal:   return "FATAL";
    }
    return "UNKNOWN";
}

// ── Tool Result ────────────────────────────────────────────────
struct ToolResult {
    bool        success = false;
    QString     toolName;
    QVariantMap parameters;
    QVariant    output;
    QString     errorMessage;
    int         exitCode = -1;
    qint64      durationMs = 0;
};

// ── Agent Configuration ────────────────────────────────────────
struct AgentConfig {
    QString     id   = QUuid::createUuid().toString(QUuid::WithoutBraces);
    QString     name = "Untitled Agent";
    QString     model = "claude-sonnet-4-6";
    QString     systemPrompt;
    QStringList toolNames;
    QString     workflowFile;
    QVariantMap memoryConfig;
    int         maxIterations = 25;
    int         timeoutSec    = 300;

    QJsonObject toJson() const;
    static AgentConfig fromJson(const QJsonObject& obj);
};

// ── Node Descriptor (for serialization) ────────────────────────
struct NodeDescriptor {
    QString     id;
    QString     type;       // "llm", "tool", "condition", "start", "end"
    QString     label;
    qreal       x = 0.0;
    qreal       y = 0.0;
    QJsonObject properties; // type-specific properties

    QJsonObject toJson() const;
    static NodeDescriptor fromJson(const QJsonObject& obj);
};

// ── Connection Descriptor ──────────────────────────────────────
struct ConnectionDescriptor {
    QString id;
    QString sourceNodeId;
    QString sourcePortName;
    QString targetNodeId;
    QString targetPortName;

    QJsonObject toJson() const;
    static ConnectionDescriptor fromJson(const QJsonObject& obj);
};

// ── Workflow Descriptor ────────────────────────────────────────
struct WorkflowDescriptor {
    QString name;
    QString version = "1.0";
    QList<NodeDescriptor>       nodes;
    QList<ConnectionDescriptor> connections;

    QJsonObject toJson() const;
    static WorkflowDescriptor fromJson(const QJsonObject& obj);
    bool saveToFile(const QString& path) const;
    static WorkflowDescriptor loadFromFile(const QString& path);
};

} // namespace CppAgent

Q_DECLARE_METATYPE(CppAgent::AgentState)
Q_DECLARE_METATYPE(CppAgent::NodeState)
Q_DECLARE_METATYPE(CppAgent::DataPacket)
Q_DECLARE_METATYPE(CppAgent::ToolResult)

#endif // CPPAGENT_TYPES_H
