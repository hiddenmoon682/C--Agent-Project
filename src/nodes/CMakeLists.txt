# ── Node system library ─────────────────────────────────────────

set(HEADERS
    NodeBase.h
    NodeRegistry.h
    LLMNode.h
    ToolNode.h
    ConditionNode.h
    StartEndNode.h
)

set(SOURCES
    NodeBase.cpp
    NodeRegistry.cpp
    LLMNode.cpp
    ToolNode.cpp
    ConditionNode.cpp
    StartEndNode.cpp
)

add_library(cppagent_nodes STATIC ${HEADERS} ${SOURCES})

target_link_libraries(cppagent_nodes PUBLIC
    cppagent_common
    cppagent_core
    Qt6::Core
)

target_include_directories(cppagent_nodes PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/..
)
