configure_file(game_version.cpp.in "${CMAKE_BINARY_DIR}/src/gui/game_version.cpp")

file(GLOB GAME_GUI_SRC
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
)

file(GLOB IMGUI_BACKENDS_SRC
    "${CMAKE_BINARY_DIR}/imgui/backends/*.cpp"
)

add_executable(${PROJECT_NAME} MACOSX_BUNDLE WIN32
    ${GAME_GUI_SRC}
    ${IMGUI_BACKENDS_SRC}
    ${CMAKE_BINARY_DIR}/src/gui/game_version.cpp
)

set_source_files_properties(${IMGUI_BACKENDS_SRC}
    PROPERTIES
        SKIP_LINTING ON
)

if (MSVC)
    target_link_options(${PROJECT_NAME} PRIVATE "/SUBSYSTEM:WINDOWS" "/ENTRY:mainCRTStartup")
endif()

set_target_properties(${PROJECT_NAME}
    PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
)

target_include_directories(${PROJECT_NAME} PRIVATE
    ${PROJECT_SOURCE_DIR}/include
    "${CMAKE_BINARY_DIR}/imgui/backends"
)

find_package(SDL3 CONFIG REQUIRED)
find_package(SDL3_image CONFIG REQUIRED)
find_package(spdlog REQUIRED)
find_package(imgui CONFIG REQUIRED)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
        SDL3::SDL3 SDL3_image::SDL3_image spdlog::spdlog imgui::imgui ${PROJECT_NAME}-core
)

add_custom_command(
    TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${PROJECT_SOURCE_DIR}/assets/ship
    ${CMAKE_BINARY_DIR}/assets
)

if (CMAKE_SYSTEM_NAME STREQUAL "Windows")
    set(MSWPR_ICON_FILE "${CMAKE_SOURCE_DIR}/assets/do_not_ship/icons/mswpr.ico")
    configure_file(${CMAKE_SOURCE_DIR}/assets/do_not_ship/icons/app.rc.in "${CMAKE_BINARY_DIR}/assets/icons/app.rc")

    target_sources(${PROJECT_NAME}
        PRIVATE
            ${CMAKE_BINARY_DIR}/assets/icons/app.rc
    )
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    set(MSWPR_ICON_FILE "${CMAKE_SOURCE_DIR}/assets/ship/mswpr.png")
    set(MSWPR_MANIFEST_FILE "${CMAKE_SOURCE_DIR}/assets/ship/mswpr.desktop")
    configure_file("${MSWPR_MANIFEST_FILE}.in" "${MSWPR_MANIFEST_FILE}")

    install(
        FILES ${MSWPR_ICON_FILE}
        DESTINATION share/pixmaps
    )
    install(
        FILES ${MSWPR_MANIFEST_FILE}
        DESTINATION share/applications
    )
elseif(CMAKE_SYSTEM_NAME STREQUAL "Darwin")
    set(MSWPR_ICON_FILE "${CMAKE_SOURCE_DIR}/assets/ship/mswpr.icns")
    set(MSWPR_MANIFEST_FILE "${CMAKE_SOURCE_DIR}/assets/ship/Info.plist.in")
    set(CMAKE_OSX_DEPLOYMENT_TARGET "14.0")

    target_sources(${PROJECT_NAME} PRIVATE ${MSWPR_ICON_FILE})
    set_source_files_properties(${MSWPR_ICON_FILE}
        PROPERTIES
            MACOSX_PACKAGE_LOCATION "Resources"
    )
    set_target_properties(${PROJECT_NAME}
        PROPERTIES
            INSTALL_RPATH @executable_path/../Frameworks
            MACOSX_BUNDLE_ICON_FILE "mswpr.icns"
            MACOSX_BUNDLE_INFO_PLIST ${MSWPR_MANIFEST_FILE}
            MACOSX_BUNDLE_SHORT_VERSION_STRING "${MSWPR_VERSION}"
            MACOSX_BUNDLE_BUNDLE_VERSION "${MSWPR_VERSION}"
            MACOSX_BUNDLE_GUI_IDENTIFIER "${PROJECT_COMPANY_NAMESPACE}.${PROJECT_NAME}"
            MACOSX_BUNDLE_BUNDLE_NAME "${PROJECT_NAME}"
    )
elseif(CMAKE_SYSTEM_NAME STREQUAL "Emscripten")
    set(MSWPR_EMCC_HTML_FILE "${CMAKE_SOURCE_DIR}/assets/do_not_ship/html/mswpr_template.html")
    target_link_options(${PROJECT_NAME}
        PRIVATE
            -fexceptions
            "SHELL:--preload-file ${CMAKE_SOURCE_DIR}/assets/ship/winxpskin.bmp@assets/winxpskin.bmp"
            "SHELL:--shell-file ${MSWPR_EMCC_HTML_FILE}"
    )
    set_target_properties(${PROJECT_NAME}
        PROPERTIES
            SUFFIX ".html"
            LINK_DEPENDS "${MSWPR_EMCC_HTML_FILE}"
    )

    set(WASM_ARTIFACT_PREFIX "$<TARGET_FILE_DIR:${PROJECT_NAME}>/$<TARGET_FILE_BASE_NAME:${PROJECT_NAME}>")
    install(
        FILES $<TARGET_FILE:${PROJECT_NAME}>
        DESTINATION site
        RENAME index.html
    )
    install(
        FILES "${CMAKE_SOURCE_DIR}/assets/do_not_ship/icons/mswpr.ico"
        DESTINATION site
        RENAME favicon.ico
    )
    install(
        FILES
            ${WASM_ARTIFACT_PREFIX}.js
            ${WASM_ARTIFACT_PREFIX}.wasm
            ${WASM_ARTIFACT_PREFIX}.data
        DESTINATION site
    )
endif()
