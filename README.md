# C++Agent — 可视化多 Agent 编排平台

基于 C++ 和 Qt6 构建的可视化多智能体协作平台。用图形化节点编辑器设计 Agent 工作流，运行时多个 Agent 在独立线程中并行协作执行任务。

## 核心特性（计划实现）

- **节点化工作流编辑器** — 拖拽节点、连线、配置参数，像蓝图一样编排 Agent 行为
- **多 Agent 并行协作** — 多个专业 Agent 同时运行，通过消息总线和共享上下文通信
- **LLM 集成** — 内置 Anthropic API 客户端，支持流式 SSE 响应
- **工具执行隔离** — 外部工具通过 QProcess 子进程隔离执行，支持超时和沙箱
- **实时监控** — 节点状态高亮、滚动日志、Agent 生命周期面板
- **工作流持久化** — JSON 格式保存/加载，支持版本管理

## 项目结构

```
C++Agent/
├── CMakeLists.txt              # 顶层构建配置
├── src/
│   ├── main.cpp                # 入口点、暗色主题、基础初始化
│   ├── CMakeLists.txt          # 可执行文件定义
│   ├── common/                 # 共享类型、常量、工具函数
│   │   ├── Types.h / .cpp      # AgentState, NodeState, DataPacket, WorkflowDescriptor...
│   │   ├── Constants.h         # 应用常量、默认值、消息主题
│   │   └── Utils.h / .cpp      # JSON 读写、ID 生成、文件系统
│   ├── core/                   # 核心引擎层（非 UI）
│   │   ├── Agent.h / .cpp      # 单个 Agent：独立线程 + 生命周期
│   │   ├── AgentManager.h/.cpp # Agent 管理器：创建/销毁/批量控制
│   │   ├── WorkflowEngine.h/.cpp # DAG 拓扑调度 + 并行执行
│   │   ├── MessageBus.h / .cpp # 发布/订阅消息总线（线程安全）
│   │   ├── ToolExecutor.h/.cpp # QProcess 工具隔离执行
│   │   ├── LLMClient.h / .cpp  # 异步 LLM API 客户端（含 SSE 流）
│   │   └── SharedContext.h/.cpp# 线程安全共享键值存储（黑板模式）
│   ├── nodes/                  # 工作流节点类型
│   │   ├── NodeBase.h / .cpp   # 节点抽象基类
│   │   ├── NodeRegistry.h/.cpp # 节点工厂注册表
│   │   ├── LLMNode.h / .cpp    # LLM 调用节点
│   │   ├── ToolNode.h / .cpp   # 外部工具执行节点
│   │   ├── ConditionNode.h/.cpp# 条件分支节点
│   │   └── StartEndNode.h/.cpp # 开始/结束节点
│   └── ui/                     # UI 层
│       ├── MainWindow.h / .cpp # 主窗口：菜单、工具栏、Dock 布局
│       ├── AgentPanel.h / .cpp # Agent 列表面板
│       ├── LogPanel.h / .cpp   # 日志面板（可过滤）
│       ├── ConfigDialog.h/.cpp # Agent 配置对话框
│       └── NodeEditor/         # 节点编辑器组件
│           ├── NodeEditorScene.h/.cpp  # 场景：节点管理、连线、序列化
│           ├── NodeEditorView.h / .cpp # 视图：缩放、平移、网格背景
│           ├── NodeItem.h / .cpp       # 节点图形项（可拖拽）
│           ├── PortItem.h / .cpp       # 端口图形项（输入/输出引脚）
│           └── ConnectionItem.h/.cpp   # 贝塞尔曲线连线
├── docs/
│   ├── architecture.md         # 架构设计文档
│   ├── roadmap.md              # 开发路线图
│   └── development.md          # 开发环境搭建指南
└── resources/                  # 图标和样式资源
```

## 快速开始

### 前置需求

- **CMake** >= 3.21
- **Qt 6.5+**（Core, Widgets, Network, Concurrent 模块）
- **C++17** 兼容编译器（MSVC 2022 / GCC 11+ / Clang 14+）

### 构建

```bash
# 配置
cmake -B build -DCMAKE_PREFIX_PATH=/path/to/Qt/6.x.x/gcc_64

# 编译
cmake --build build --parallel

# 运行
./build/CppAgent
```

Windows 用户可使用 Qt Creator 直接打开 `CMakeLists.txt`。

### 打包部署

```bash
# Windows
windeployqt build/CppAgent.exe

# macOS
macdeployqt build/CppAgent.app

# Linux
linuxdeployqt build/CppAgent
```

## 许可证

Apache 2.0
