# ── Common types & utilities library ────────────────────────────

set(HEADERS
    Types.h
    Constants.h
    Utils.h
)

set(SOURCES
    Types.cpp
    Utils.cpp
)

add_library(cppagent_common STATIC ${HEADERS} ${SOURCES})

target_link_libraries(cppagent_common PUBLIC
    Qt6::Core
)

target_include_directories(cppagent_common PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
