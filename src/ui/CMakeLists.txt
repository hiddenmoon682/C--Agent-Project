# ── UI library ──────────────────────────────────────────────────

set(HEADERS
    MainWindow.h
    AgentPanel.h
    LogPanel.h
    ConfigDialog.h
    NodeEditor/NodeEditorScene.h
    NodeEditor/NodeEditorView.h
    NodeEditor/NodeItem.h
    NodeEditor/PortItem.h
    NodeEditor/ConnectionItem.h
)

set(SOURCES
    MainWindow.cpp
    AgentPanel.cpp
    LogPanel.cpp
    ConfigDialog.cpp
    NodeEditor/NodeEditorScene.cpp
    NodeEditor/NodeEditorView.cpp
    NodeEditor/NodeItem.cpp
    NodeEditor/PortItem.cpp
    NodeEditor/ConnectionItem.cpp
)

add_library(cppagent_ui STATIC ${HEADERS} ${SOURCES})

target_link_libraries(cppagent_ui PUBLIC
    cppagent_common
    cppagent_core
    cppagent_nodes
    Qt6::Core
    Qt6::Widgets
)

target_include_directories(cppagent_ui PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/..
)
