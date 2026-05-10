# C++Agent 开发环境搭建指南

## 环境要求

| 组件 | 最低版本 | 推荐版本 |
|------|----------|----------|
| Windows | Windows 10 | Windows 11 |
| CMake | 3.21 | 3.28+ |
| Qt | 6.5.0 | 6.7+ |
| 编译器 | MSVC 2022 / GCC 11 / Clang 14 | MSVC 2022 17.9+ |
| IDE | Qt Creator 12+ / VS Code + CMake Tools | Qt Creator 13 |

## 安装步骤

### 1. 安装 Qt6

**方式 A: Qt Online Installer（推荐）**

1. 下载 [Qt Online Installer](https://www.qt.io/download-qt-installer)
2. 选择组件：
   - Qt 6.7+ → MSVC 2022 64-bit (Windows) / GCC 64-bit (Linux) / macOS
   - Qt → Qt Creator
   - Qt → CMake
   - Qt → Ninja

**方式 B: 包管理器**

```bash
# Windows (vcpkg)
vcpkg install qt6[core,network,widgets,concurrent]:x64-windows

# macOS (Homebrew)
brew install qt@6

# Linux (apt)
sudo apt install qt6-base-dev libqt6network6 libqt6concurrent6 qt6-tools-dev
```

### 2. 安装 CMake

```bash
# Windows
winget install Kitware.CMake

# macOS
brew install cmake

# Linux
sudo apt install cmake
```

### 3. 克隆项目

```bash
git clone <repo-url> CppAgent
cd CppAgent
```

### 4. 配置并构建

```bash
# 配置 (Windows / Qt6 MSVC)
cmake -B build -G "Visual Studio 17 2022" -A x64 ^
      -DCMAKE_PREFIX_PATH=C:/Qt/6.7.0/msvc2022_64

# 配置 (macOS / Qt6 Homebrew)
cmake -B build -G Ninja \
      -DCMAKE_PREFIX_PATH=$(brew --prefix qt@6)

# 配置 (Linux)
cmake -B build -G Ninja \
      -DCMAKE_PREFIX_PATH=/usr/lib/x86_64-linux-gnu/cmake/Qt6

# 构建
cmake --build build --parallel

# 运行
./build/CppAgent          # macOS/Linux
build\CppAgent.exe        # Windows
```

### 5. 使用 Qt Creator

1. File → Open File or Project → 选择 `CMakeLists.txt`
2. 选择 Kit（Qt 6.7.0 MSVC 2022 64-bit）
3. 点击 Configure Project
4. Ctrl+R 运行

## 项目模块依赖关系

```
cppagent_common (Types, Constants, Utils)
       │
       ▼
cppagent_core (Agent, WorkflowEngine, MessageBus, LLMClient...)
       │
       ▼
cppagent_nodes (NodeBase, LLMNode, ToolNode, ConditionNode...)
       │
       ▼
cppagent_ui (MainWindow, NodeEditor, AgentPanel, LogPanel...)
       │
       ▼
CppAgent (main.cpp → 可执行文件)
```

## 编码规范

### 命名约定

| 元素 | 风格 | 示例 |
|------|------|------|
| 类/结构体 | PascalCase | `WorkflowEngine`, `NodeDescriptor` |
| 函数/方法 | camelCase | `loadWorkflow()`, `nodeState()` |
| 成员变量 | m_camelCase | `m_nodeStates`, `m_activeReply` |
| 静态/全局变量 | s_camelCase / g_camelCase | `s_instance` |
| 常量 | UPPER_SNAKE_CASE | `MAX_LOG_ENTRIES`, `DEFAULT_TIMEOUT` |
| 命名空间 | PascalCase | `CppAgent` |
| 头文件保护 | CPPAGENT_MODULE_CLASS_H | `CPPAGENT_CORE_AGENT_H` |

### 线程安全规则

1. **UI 组件只在主线程操作** — 使用 `QMetaObject::invokeMethod(Qt::QueuedConnection)` 从工作线程更新 UI
2. **Agent 内部状态只在所属线程修改** — 外部通过信号请求操作
3. **SharedContext 使用 QReadWriteLock** — 读多写少的典型场景
4. **MessageBus 使用 QMutex** — 订阅表修改频率低，锁持有时间短
5. **QProcess 在主线程创建和管理** — 子进程信号需要事件循环

### 信号/槽连接类型

```cpp
// 同线程（默认 Qt::AutoConnection → DirectConnection）
connect(a, &A::sig, b, &B::slot);

// 跨线程 — 必须显示指定
connect(a, &A::sig, b, &B::slot, Qt::QueuedConnection);

// 工作线程 → UI 线程（推荐方式）
QMetaObject::invokeMethod(uiObject, [uiObject]() {
    uiObject->updateDisplay(data);
}, Qt::QueuedConnection);
```

## 调试技巧

### Qt 日志自定义

```cpp
qInstallMessageHandler([](QtMsgType type, const QMessageLogContext& ctx, const QString& msg) {
    // 自定义日志处理：写入文件 + 转发到 UI 面板
    QString formatted = QString("[%1] %2").arg(
        QDateTime::currentDateTime().toString("HH:mm:ss"), msg);
    // ...
});
```

### GammaRay 运行时调试

[GammaRay](https://www.kdab.com/gammaray/) 是 Qt 的运行时自省工具，可以检查 QObject 树、信号/槽连接、属性值、布局等。

### Qt Creator 调试器

- F5: 开始调试
- F9: 切换断点
- F10: 单步跳过
- F11: 单步进入
- Ctrl+Shift+F10: 运行到光标

## 测试

```bash
# 项目后续会引入 CTest
cmake --build build --target test
```

测试框架推荐：Qt Test（qtestlib）用于模块单元测试。
