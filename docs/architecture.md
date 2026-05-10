# C++Agent 架构设计文档

## 1. 整体架构

```
┌─────────────────────────────────────────────────────────────┐
│                      UI Layer (Qt Widgets)                    │
│                                                               │
│  ┌──────────────┐  ┌──────────────────┐  ┌───────────────┐  │
│  │ NodeEditor   │  │ AgentPanel       │  │ LogPanel      │  │
│  │ (QGraphics   │  │ (QTreeWidget)    │  │ (QPlainText   │  │
│  │  View/Scene) │  │                  │  │  Edit)        │  │
│  └──────┬───────┘  └────────┬─────────┘  └───────┬───────┘  │
│         │                   │                    │           │
├─────────┼───────────────────┼────────────────────┼───────────┤
│         ▼                   ▼                    ▼           │
│  ┌──────────────────────────────────────────────────────┐   │
│  │               Core Engine Layer                        │   │
│  │                                                        │   │
│  │  ┌────────────┐  ┌──────────────┐  ┌──────────────┐  │   │
│  │  │WorkflowEngine│  │AgentManager │  │ MessageBus   │  │   │
│  │  │(DAG调度)    │  │(生命周期管理)│  │(发布/订阅)   │  │   │
│  │  └─────┬──────┘  └──────┬───────┘  └──────┬───────┘  │   │
│  │        │                │                 │           │   │
│  │        ▼                ▼                 ▼           │   │
│  │  ┌────────────┐  ┌──────────────┐  ┌──────────────┐  │   │
│  │  │NodeRegistry│  │SharedContext │  │  LLMClient   │  │   │
│  │  │(节点工厂)  │  │(线程安全KV)  │  │(HTTP+SSE)    │  │   │
│  │  └────────────┘  └──────────────┘  └──────────────┘  │   │
│  └──────────────────────────────────────────────────────┘   │
├─────────────────────────────────────────────────────────────┤
│                    Runtime Layer                             │
│  ┌──────────────┐  ┌──────────────┐  ┌──────────────────┐  │
│  │ QProcess     │  │ QThread x N  │  │ QtConcurrent     │  │
│  │ (工具隔离)   │  │ (Agent 线程) │  │ (节点并行)      │  │
│  └──────────────┘  └──────────────┘  └──────────────────┘  │
└─────────────────────────────────────────────────────────────┘
```

## 2. 核心子系统

### 2.1 Agent 线程模型

每个 Agent 实例拥有独立的 `QThread`，Agent 对象通过 `moveToThread()` 移入工作线程，主线程通过信号/槽以 `Qt::QueuedConnection` 方式跨线程通信。

```
  UI Thread              Worker Thread 1         Worker Thread 2
  ┌──────────┐          ┌──────────────┐        ┌──────────────┐
  │MainWindow│          │ Agent "Coder" │        │Agent "Review"│
  │          │─start()──▶│              │        │              │
  │          │          │ runLoop()    │        │ runLoop()    │
  │          │          │ WorkflowEng. │        │ WorkflowEng. │
  │          │◄─signal──│              │        │              │
  │          │          └──────────────┘        └──────────────┘
  │          │                  │                       │
  │          │            ┌─────┴───────────┐           │
  │          │            │  SharedContext   │───────────┘
  │          │            │  (QReadWriteLock)│
  │          │            └─────────────────┘
  └──────────┘
```

### 2.2 工作流引擎

`WorkflowEngine` 解析 `WorkflowDescriptor`（本质是一个 DAG），按拓扑顺序调度节点执行：

```
1. buildExecutionPlan()
   - 扫描所有节点，将入度为 0 的节点（无依赖）放入就绪队列

2. executeNextBatch()
   - 取出所有就绪节点，通过 QtConcurrent::run() 并行执行
   - 每个节点运行在工作线程池中

3. onNodeFinished()
   - 节点完成后更新状态
   - 检查其下游节点是否所有依赖都已满足
   - 如果满足，将下游节点加入就绪队列
   - 继续 executeNextBatch()

4. 终止条件：所有节点状态为 Success/Skipped/Failed
```

### 2.3 消息总线

`MessageBus` 采用单例模式，全局唯一。Agent、Node、UI 模块通过主题（topic）进行发布/订阅：

| 主题 | 发布者 | 订阅者 | 用途 |
|------|--------|--------|------|
| `agent.state` | Agent | AgentPanel, StatusBar | Agent 状态变更 |
| `agent.log` | Agent | LogPanel | 日志消息 |
| `node.state` | NodeBase | NodeEditorScene | 节点状态高亮 |
| `tool.result` | ToolExecutor | LogPanel, WorkflowEngine | 工具执行结果 |
| `workflow.control` | MainWindow | WorkflowEngine | 开始/暂停/停止 |
| `llm.chunk` | LLMClient | LogPanel, UI | 流式 token 输出 |

跨线程安全由 `QMutex` + `QMetaObject::invokeMethod(Qt::QueuedConnection)` 保证。

### 2.4 工具执行器

`ToolExecutor` 将外部工具封装为独立 `QProcess`：

- **隔离**：工具进程与 Agent 进程分离，崩溃/死循环不影响主程序
- **超时**：QTimer 监视执行时间，超时后发送 SIGTERM → 等待 3s → kill
- **I/O**：JSON 通过 stdin 传入参数，stdout/stderr 逐行读取并实时转发

### 2.5 LLM 客户端

`LLMClient` 封装 QNetworkAccessManager，支持：

- 标准请求/响应模式
- SSE（Server-Sent Events）流式解析
- `chunkReceived` 信号逐 token 发出，下游节点和 UI 可实时消费
- 请求超时自动 abort

## 3. 数据类型序列化

所有数据通过 `WorkflowDescriptor → JSON` 进行持久化：

```json
{
  "name": "code-review-workflow",
  "version": "1.0",
  "nodes": [
    {
      "id": "node_abc123",
      "type": "llm",
      "label": "Generate Code",
      "x": 100.0,
      "y": 200.0,
      "properties": {
        "model": "claude-sonnet-4-6",
        "temperature": 0.7,
        "maxTokens": 4096
      }
    }
  ],
  "connections": [
    {
      "id": "conn_def456",
      "sourceNodeId": "node_abc123",
      "sourcePortName": "response",
      "targetNodeId": "node_ghi789",
      "targetPortName": "prompt"
    }
  ]
}
```

## 4. 关键设计决策

| 决策 | 原因 |
|------|------|
| QGraphicsView 而非 QML | 节点编辑器需要精确的 Item 控制、自定义绘制、碰撞检测、大变焦范围 |
| Agent 独占线程 | 避免一个 Agent 的计算阻塞其他 Agent，且简化状态管理 |
| Qt::QueuedConnection 跨线程通信 | 线程安全且不阻塞发送方 |
| QProcess 工具隔离 | 工具不可信，进程隔离是最安全的沙箱 |
| JSON 工作流持久化 | 人类可读、易调试、兼容性好、可被外部工具生成 |
| 静态库模块化 (cppagent_*) | 编译速度、模块边界清晰、便于单元测试 |

## 5. 线程安全约定

- `SharedContext`: `QReadWriteLock` 保护，读多写少场景优化
- `MessageBus`: `QMutex` 保护订阅表，发布时复制订阅列表避免长时间持锁
- `Agent`: 状态变更只能在拥有线程内进行，外部通过信号/槽请求
- UI 组件 全部在主线程运行，不直接操作引擎内部状态
