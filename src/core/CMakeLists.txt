# ── Core engine library ─────────────────────────────────────────

set(HEADERS
    Agent.h
    AgentManager.h
    WorkflowEngine.h
    MessageBus.h
    ToolExecutor.h
    LLMClient.h
    SharedContext.h
)

set(SOURCES
    Agent.cpp
    AgentManager.cpp
    WorkflowEngine.cpp
    MessageBus.cpp
    ToolExecutor.cpp
    LLMClient.cpp
    SharedContext.cpp
)

add_library(cppagent_core STATIC ${HEADERS} ${SOURCES})

target_link_libraries(cppagent_core PUBLIC
    cppagent_common
    Qt6::Core
    Qt6::Network
    Qt6::Concurrent
)

target_include_directories(cppagent_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/..
)
