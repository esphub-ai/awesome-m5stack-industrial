if(NOT CMAKE_BUILD_EARLY_EXPANSION)
    include(FetchContent)
    FetchContent_Declare(powerhub_upstream
        URL https://codeload.github.com/m5stack/M5PowerHub-UserDemo/tar.gz/b85316bd10e3ab676371f5af24bdef5f8c00d309
        URL_HASH SHA256=207ebfe474d952fafd4573a18ce0de7ffce2ff7f5e36fbd50157214af337eeb1
        PATCH_COMMAND git apply --no-index --whitespace=nowarn "${CMAKE_CURRENT_LIST_DIR}/esphub.patch")
    FetchContent_Declare(mooncake
        URL https://codeload.github.com/Forairaaaaa/mooncake/tar.gz/refs/tags/v2.1.0
        URL_HASH SHA256=706182da9f44ffd86f7a29776f8ceebe67c0813744599542b730699f4ada40de)
    FetchContent_Declare(mooncake_log
        URL https://codeload.github.com/Forairaaaaa/mooncake_log/tar.gz/refs/tags/v1.0.0
        URL_HASH SHA256=a76e1ef14e0b1c46b1950e635dcf480cdd22039b31bd0910c94243406b55b720)

    foreach(dep powerhub_upstream mooncake mooncake_log)
        FetchContent_GetProperties(${dep})
        if(NOT ${dep}_POPULATED)
            FetchContent_Populate(${dep})
        endif()
    endforeach()

    set(firmware "${powerhub_upstream_SOURCE_DIR}/powerhub")
    set(demo "${firmware}/main")
    file(GLOB_RECURSE sources
        "${firmware}/app/*.c" "${firmware}/app/*.cc" "${firmware}/app/*.cpp"
        "${demo}/*.c" "${demo}/*.cc" "${demo}/*.cpp"
        "${mooncake_SOURCE_DIR}/src/*.cpp" "${mooncake_SOURCE_DIR}/src/*.cc"
        "${mooncake_log_SOURCE_DIR}/src/*.cpp" "${mooncake_log_SOURCE_DIR}/src/*.cc")
    set_source_files_properties("${demo}/app_main.cpp"
        PROPERTIES COMPILE_DEFINITIONS "app_main=powerhub_factory_main")
    set(includes
        "${firmware}/app"
        "${demo}"
        "${demo}/hal/utils/i2c_bus"
        "${demo}/hal/utils/powerhub"
        "${demo}/hal/utils/arduinoWebSockets/src"
        "${mooncake_SOURCE_DIR}/src"
        "${mooncake_log_SOURCE_DIR}/src")
    set(assets "${firmware}/data/index.html.gz" "${firmware}/data/config.json")
endif()

idf_component_register(
    SRCS ${sources}
    PRIV_INCLUDE_DIRS ${includes}
    PRIV_REQUIRES eh_agent espressif__arduino-esp32 esp32async__asynctcp
        esp32async__espasyncwebserver bblanchon__arduinojson bt driver esp_timer
        esp_wifi esp_netif esp_event mbedtls nvs_flash
    EMBED_FILES ${assets})

if(NOT CMAKE_BUILD_EARLY_EXPANSION)
    target_compile_options(${COMPONENT_LIB} PRIVATE -Wno-error)

    # AsyncWebServer includes Arduino WiFi.h, which exposes Wi-Fi and provisioning headers.
    idf_component_get_property(webserver esp32async__espasyncwebserver COMPONENT_LIB)
    target_link_libraries(${webserver} PRIVATE idf::esp_wifi idf::espressif__network_provisioning)
endif()
