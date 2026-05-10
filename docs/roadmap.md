# C++Agent 开发路线图

## Phase 1: 核心引擎 — 单 Agent 端到端 (v0.1)

**目标**: 不依赖 UI，通过命令行和 JSON 配置文件跑通一个 Agent 的完整生命周期。

- [x] 项目骨架搭建（CMake + Qt6 + 模块划分）
- [ ] Agent 核心类实现与线程模型验证
- [ ] WorkflowEngine DAG 解析与拓扑调度
- [ ] NodeRegistry + 内置节点类型（Start, End, LLM, Tool, Condition）
- [ ] LLMClient 完成 Anthropic API 对接
- [ ] ToolExecutor QProcess 隔离执行
- [ ] 命令行加载 workflow JSON → 执行 → 输出结果
- [ ] 基础单元测试覆盖引擎层

**验证标准**: `./CppAgent --run workflow-demo.wag` 能正确执行一个简单工作流并输出结果。

---

## Phase 2: 节点编辑器 MVP (v0.2)

**目标**: 可视化的节点编辑体验，能拖节点、连线、保存/加载。

- [ ] NodeEditorScene: 完整的节点 CRUD、连线管理、场景序列化
- [ ] NodeEditorView: 缩放、平移、网格背景、右键菜单
- [ ] NodeItem 渲染优化：状态颜色、类型图标、端口布局
- [ ] PortItem 拖拽连线交互完善
- [ ] ConnectionItem 贝塞尔曲线 + 箭头绘制
- [ ] 剪贴板操作 (Copy/Cut/Paste)
- [ ] JSON 工作流保存/加载（.wag 文件格式确定）
- [ ] 属性面板：选中节点后可编辑其 properties
- [ ] 操作历史 (Undo/Redo via QUndoStack)

**验证标准**: 能通过节点编辑器设计工作流并导出为 JSON。

---

## Phase 3: 运行时可视化 + 多 Agent (v0.3)

**目标**: 编辑器与执行引擎打通，支持多个 Agent 同时运行并可视化监控。

- [ ] MainWindow 布局成型：编辑器 + Agent 面板 + 日志面板
- [ ] AgentManager 多 Agent 生命周期管理
- [ ] AgentPanel 状态显示与控制按钮
- [ ] LogPanel 实时日志 + 级别/Agent 过滤
- [ ] 执行时节点状态高亮（Idle → Running → Success → Failed）
- [ ] ConfigDialog: Agent 配置 UI（模型选择、系统提示词、超时等）
- [ ] 工作流与 Agent 关联：一个 Agent 绑定一个工作流文件
- [ ] 一键运行/停止所有 Agent

**验证标准**: 创建 2 个 Agent，分别加载不同工作流，点击 Run All 后能看到节点逐个变绿、日志滚动。

---

## Phase 4: 多 Agent 协作 (v0.4)

**目标**: Agent 之间能通信、共享上下文、协同完成复杂任务。

- [ ] MessageBus 完善：Agent 间跨线程消息传递
- [ ] SharedContext 完善：Agent 共享白板读写
- [ ] Orchestrator Agent 概念：主管 Agent 分配子任务
- [ ] Agent 间对话/协商协议定义
- [ ] 任务拆分与结果汇总节点
- [ ] 条件分支在运行时动态决定下游路径
- [ ] 子图/嵌套工作流节点（一个节点封装一个子工作流）

**验证标准**: Orchestrator 将"分析代码仓库"任务拆给 Search Agent → Coder Agent → Review Agent，三者协作完成。

---

## Phase 5: 高级特性 (v0.5)

**目标**: 记忆系统、插件生态、调试工具。

- [ ] Agent 记忆系统：短期（上下文窗口管理）、长期（SQLite/向量数据库摘要存储）
- [ ] 向量数据库集成（可选：ChromaDB / FAISS）
- [ ] 工作流模板库（预置常用工作流）
- [ ] 流式输出面板：LLM 节点 token 逐字显示
- [ ] 断点调试：单步执行节点、查看中间数据、修改后继续
- [ ] 节点搜索与导航（Ctrl+P 模糊搜索节点）
- [ ] 工作流 Diff/版本对比
- [ ] 性能分析面板（每个节点耗时、LLM 调用延迟统计）

---

## Phase 6: 生态与产品化 (v0.6+)

**目标**: 可分发、可扩展、可协作。

- [ ] 插件系统：QPluginLoader 加载自定义节点类型
- [ ] 自定义工具编辑器（GUI 配置工具路径、参数模板）
- [ ] 多语言支持（i18n via Qt Linguist）
- [ ] 自动更新机制
- [ ] 安装包制作（Windows MSI / macOS DMG / Linux AppImage）
- [ ] CI/CD 流水线（GitHub Actions 构建 + 测试 + 打包）
- [ ] 用户文档站
- [ ] 社区节点市场（在线分享/下载工作流和节点插件）

---

## 当前状态总览

| Phase | 状态 | 完成度 |
|-------|------|--------|
| Phase 1 | 进行中 | ~30% (骨架完成，待实现引擎细节) |
| Phase 2 | 未开始 | ~15% (UI 骨架完成，交互细节待完善) |
| Phase 3 | 未开始 | 0% |
| Phase 4 | 未开始 | 0% |
| Phase 5 | 未开始 | 0% |
| Phase 6 | 未开始 | 0% |
