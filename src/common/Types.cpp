#include "Types.h"
#include "Utils.h"

namespace CppAgent {

// ── AgentConfig ────────────────────────────────────────────────
QJsonObject AgentConfig::toJson() const
{
    QJsonObject obj;
    obj["id"]             = id;
    obj["name"]           = name;
    obj["model"]          = model;
    obj["systemPrompt"]   = systemPrompt;
    obj["toolNames"]      = QJsonArray::fromStringList(toolNames);
    obj["workflowFile"]   = workflowFile;
    obj["memoryConfig"]   = QJsonObject::fromVariantMap(memoryConfig);
    obj["maxIterations"]  = maxIterations;
    obj["timeoutSec"]     = timeoutSec;
    return obj;
}

AgentConfig AgentConfig::fromJson(const QJsonObject& obj)
{
    AgentConfig cfg;
    cfg.id             = obj["id"].toString(cfg.id);
    cfg.name           = obj["name"].toString(cfg.name);
    cfg.model          = obj["model"].toString(cfg.model);
    cfg.systemPrompt   = obj["systemPrompt"].toString();
    cfg.workflowFile   = obj["workflowFile"].toString();
    cfg.maxIterations  = obj["maxIterations"].toInt(25);
    cfg.timeoutSec     = obj["timeoutSec"].toInt(300);

    const QJsonArray tools = obj["toolNames"].toArray();
    for (const auto& t : tools) {
        cfg.toolNames.append(t.toString());
    }

    cfg.memoryConfig = obj["memoryConfig"].toObject().toVariantMap();
    return cfg;
}

// ── NodeDescriptor ─────────────────────────────────────────────
QJsonObject NodeDescriptor::toJson() const
{
    QJsonObject obj;
    obj["id"]         = id;
    obj["type"]       = type;
    obj["label"]      = label;
    obj["x"]          = x;
    obj["y"]          = y;
    obj["properties"] = properties;
    return obj;
}

NodeDescriptor NodeDescriptor::fromJson(const QJsonObject& obj)
{
    NodeDescriptor nd;
    nd.id         = obj["id"].toString();
    nd.type       = obj["type"].toString();
    nd.label      = obj["label"].toString();
    nd.x          = obj["x"].toDouble();
    nd.y          = obj["y"].toDouble();
    nd.properties = obj["properties"].toObject();
    return nd;
}

// ── ConnectionDescriptor ───────────────────────────────────────
QJsonObject ConnectionDescriptor::toJson() const
{
    QJsonObject obj;
    obj["id"]              = id;
    obj["sourceNodeId"]    = sourceNodeId;
    obj["sourcePortName"]  = sourcePortName;
    obj["targetNodeId"]    = targetNodeId;
    obj["targetPortName"]  = targetPortName;
    return obj;
}

ConnectionDescriptor ConnectionDescriptor::fromJson(const QJsonObject& obj)
{
    ConnectionDescriptor cd;
    cd.id             = obj["id"].toString();
    cd.sourceNodeId   = obj["sourceNodeId"].toString();
    cd.sourcePortName = obj["sourcePortName"].toString();
    cd.targetNodeId   = obj["targetNodeId"].toString();
    cd.targetPortName = obj["targetPortName"].toString();
    return cd;
}

// ── WorkflowDescriptor ─────────────────────────────────────────
QJsonObject WorkflowDescriptor::toJson() const
{
    QJsonObject obj;
    obj["name"]    = name;
    obj["version"] = version;

    QJsonArray nodeArr;
    for (const auto& n : nodes) {
        nodeArr.append(n.toJson());
    }
    obj["nodes"] = nodeArr;

    QJsonArray connArr;
    for (const auto& c : connections) {
        connArr.append(c.toJson());
    }
    obj["connections"] = connArr;

    return obj;
}

WorkflowDescriptor WorkflowDescriptor::fromJson(const QJsonObject& obj)
{
    WorkflowDescriptor wf;
    wf.name    = obj["name"].toString();
    wf.version = obj["version"].toString("1.0");

    for (const auto& n : obj["nodes"].toArray()) {
        wf.nodes.append(NodeDescriptor::fromJson(n.toObject()));
    }

    for (const auto& c : obj["connections"].toArray()) {
        wf.connections.append(ConnectionDescriptor::fromJson(c.toObject()));
    }

    return wf;
}

bool WorkflowDescriptor::saveToFile(const QString& path) const
{
    return Utils::writeJsonFile(path, toJson());
}

WorkflowDescriptor WorkflowDescriptor::loadFromFile(const QString& path)
{
    return WorkflowDescriptor::fromJson(Utils::readJsonFile(path));
}

} // namespace CppAgent
