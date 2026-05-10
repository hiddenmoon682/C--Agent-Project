cmake_minimum_required(VERSION 3.21)

project(CppAgent VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# ── Qt6 Configuration ──────────────────────────────────────────
find_package(Qt6 REQUIRED COMPONENTS
    Core
    Widgets
    Network
    Concurrent
)

# ── Global compile options ──────────────────────────────────────
add_compile_definitions(
    QT_DISABLE_DEPRECATED_BEFORE=0x060000
    CPPAGENT_VERSION="${PROJECT_VERSION}"
)

if(MSVC)
    add_compile_options(/W4 /utf-8)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# ── Subdirectories ──────────────────────────────────────────────
add_subdirectory(src/common)
add_subdirectory(src/core)
add_subdirectory(src/nodes)
add_subdirectory(src/ui)
add_subdirectory(src)

# ── Packaging (CPack) ───────────────────────────────────────────
set(CPACK_PACKAGE_NAME "CppAgent")
set(CPACK_PACKAGE_VERSION "${PROJECT_VERSION}")
set(CPACK_PACKAGE_VENDOR "CppAgent Team")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "C++ Agent Application")
set(CPACK_PACKAGE_INSTALL_DIRECTORY "CppAgent")

set(CPACK_GENERATOR "NSIS;ZIP")

# NSIS options
set(CPACK_NSIS_DISPLAY_NAME "${CPACK_PACKAGE_NAME}")
set(CPACK_NSIS_INSTALL_ROOT "$PROGRAMFILES64")
set(CPACK_NSIS_MENU_LINKS "bin/CppAgent.exe" "CppAgent")
set(CPACK_NSIS_CREATE_ICONS_EXTRA
    "CreateShortCut '$SMPROGRAMS\\\\$STARTMENU_FOLDER\\\\CppAgent.lnk' '$INSTDIR\\\\bin\\\\CppAgent.exe'"
)
set(CPACK_NSIS_DELETE_ICONS_EXTRA
    "Delete '$SMPROGRAMS\\\\$STARTMENU_FOLDER\\\\CppAgent.lnk'"
)

# ZIP options - 打包时可以选这个直接出绿色版
set(CPACK_ARCHIVE_FILE_NAME "${CPACK_PACKAGE_NAME}-${CPACK_PACKAGE_VERSION}-win64")

include(CPack)
