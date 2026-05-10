# ── Main executable ─────────────────────────────────────────────

set(SOURCES
    main.cpp
)

add_executable(CppAgent ${SOURCES})

target_link_libraries(CppAgent PRIVATE
    cppagent_common
    cppagent_core
    cppagent_nodes
    cppagent_ui
    Qt6::Core
    Qt6::Widgets
    Qt6::Network
    Qt6::Concurrent
)

target_include_directories(CppAgent PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

# ── Install + windeployqt ──────────────────────────────────────
install(TARGETS CppAgent
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

qt_generate_deploy_app_script(
    TARGET CppAgent
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
