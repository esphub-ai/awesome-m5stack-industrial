# Build M5Stack VAMeter-Firmware from its immutable upstream commit with pinned repos.json dependencies.
if(NOT CMAKE_BUILD_EARLY_EXPANSION)
    include(FetchContent)

    FetchContent_Declare(vameter_firmware
        URL https://codeload.github.com/m5stack/VAMeter-Firmware/tar.gz/5e8f847bbc771da2d354be7472c6345acb5655ac
        URL_HASH SHA256=93b9324b9b2ee0818a9fe18a840780bc111e17edc022030545510526a9c619cb
        PATCH_COMMAND git apply --no-index --whitespace=nowarn "${CMAKE_CURRENT_LIST_DIR}/esphub.patch")

    # Upstream repos.json dependencies pinned to immutable commits.
    # arduino_lite v3.0.0-rc3 (IDF 5.1 only) is satisfied via espressif/arduino-esp32 3.3.13 in idf_component.yml.
    # LovyanGFX uses 1.2.36 for ESP-IDF v5.5 compatibility.
    FetchContent_Declare(smooth_ui_toolkit
        URL https://codeload.github.com/Forairaaaaa/smooth_ui_toolkit/tar.gz/db66713bf8e275595627e52ed83c3415cb451d84
        URL_HASH SHA256=2f5d1e213790a0b3dde93c50b5f702fde905eddb3d3da6571702895a29678ca3)
    FetchContent_Declare(mooncake
        URL https://codeload.github.com/Forairaaaaa/mooncake/tar.gz/52ce99196438ba03706cbb6aca33049520ccba3e
        URL_HASH SHA256=3e181e08547ce209ff6778b99c3256af0e12d8077aec8878eac65ed47af8dc26)
    FetchContent_Declare(lovyangfx
        URL https://codeload.github.com/lovyan03/LovyanGFX/tar.gz/fb494c62e63fdb081c6bdca2761bc552c81bb585
        URL_HASH SHA256=dc2a66a92e77d098fc304ea3fa720bf979852574ce202943b12f51a513d8feb3)
    FetchContent_Declare(arduinojson
        URL https://codeload.github.com/bblanchon/ArduinoJson/tar.gz/36e1eecc7d246d829bc51e61d6ac541893c646a3
        URL_HASH SHA256=4cf6ea1e9bd3b49c7a166262d4cde1e43a90db5af94804e7a8cd0581b6856fa2)
    FetchContent_Declare(esp32encoder
        URL https://codeload.github.com/Forairaaaaa/ESP32Encoder/tar.gz/ba7f6c6253666ec18b6f35744da1e773038bbe72
        URL_HASH SHA256=97817e4baf7127e6120685f76813571c34685cb89b45336e959ed966a935ed0a)
    FetchContent_Declare(psychichttp
        URL https://codeload.github.com/Forairaaaaa/PsychicHttp/tar.gz/44948e612ef50730ed0338baba6dc36c42e4768d
        URL_HASH SHA256=156ba2f10bc0b28b779f091c823aa11a7fdef3dc9b4f467ced810af677e99058)

    foreach(dep vameter_firmware smooth_ui_toolkit mooncake lovyangfx arduinojson esp32encoder psychichttp)
        FetchContent_GetProperties(${dep})
        if(NOT ${dep}_POPULATED)
            FetchContent_Populate(${dep})
        endif()
    endforeach()

    # Build the static asset pool binary on the host so it can be embedded in app.bin (.rodata).
    set(_assets_dir "${vameter_firmware_SOURCE_DIR}/app/assets")
    set(_gen_exe "${CMAKE_CURRENT_BINARY_DIR}/gen_asset_pool")
    set(_asset_bin "${CMAKE_CURRENT_BINARY_DIR}/AssetPool-VAMeter.bin")
    if(NOT EXISTS "${_asset_bin}")
        execute_process(
            COMMAND g++ -std=c++17 -O2
                "-I${_assets_dir}"
                "${CMAKE_CURRENT_LIST_DIR}/gen_asset_pool.cpp"
                "${_assets_dir}/fonts/efontCN_16_subset.cpp"
                "${_assets_dir}/fonts/efontCN_24_subset.cpp"
                "${_assets_dir}/fonts/efontJA_16_subset.cpp"
                "${_assets_dir}/fonts/efontJA_24_subset.cpp"
                -o "${_gen_exe}"
            RESULT_VARIABLE _gen_cc_res)
        if(NOT _gen_cc_res EQUAL 0)
            message(FATAL_ERROR "Failed to compile host gen_asset_pool helper (exit ${_gen_cc_res})")
        endif()
        execute_process(
            COMMAND "${_gen_exe}" "${_assets_dir}" "${_asset_bin}"
            RESULT_VARIABLE _gen_run_res)
        if(NOT _gen_run_res EQUAL 0)
            message(FATAL_ERROR "Failed to generate AssetPool-VAMeter.bin (exit ${_gen_run_res})")
        endif()
    endif()

    set(app_dir "${vameter_firmware_SOURCE_DIR}/app")
    set(demo_dir "${vameter_firmware_SOURCE_DIR}/platforms/vameter/main")

    file(GLOB_RECURSE app_sources "${app_dir}/*.c" "${app_dir}/*.cpp")
    list(REMOVE_ITEM app_sources
        "${app_dir}/assets/fonts/efontCN_16_subset.cpp"
        "${app_dir}/assets/fonts/efontCN_24_subset.cpp"
        "${app_dir}/assets/fonts/efontJA_16_subset.cpp"
        "${app_dir}/assets/fonts/efontJA_24_subset.cpp")

    file(GLOB_RECURSE hal_sources "${demo_dir}/hal_vameter/*.c" "${demo_dir}/hal_vameter/*.cpp")
    list(REMOVE_ITEM hal_sources
        "${demo_dir}/hal_vameter/utils/wear_levelling/wear_levelling.c"
        "${demo_dir}/hal_vameter/utils/tusb_msc/tusb_msc.c")

    file(GLOB_RECURSE smooth_ui_sources "${smooth_ui_toolkit_SOURCE_DIR}/src/*.cpp")
    file(GLOB_RECURSE mooncake_sources "${mooncake_SOURCE_DIR}/src/*.c" "${mooncake_SOURCE_DIR}/src/*.cpp")
    file(GLOB_RECURSE encoder_sources "${esp32encoder_SOURCE_DIR}/src/*.c" "${esp32encoder_SOURCE_DIR}/src/*.cpp")
    file(GLOB_RECURSE psychic_sources "${psychichttp_SOURCE_DIR}/src/*.c" "${psychichttp_SOURCE_DIR}/src/*.cpp")
    list(REMOVE_ITEM psychic_sources "${psychichttp_SOURCE_DIR}/src/async_worker.cpp")

    set(lgfx_root "${lovyangfx_SOURCE_DIR}")
    set(lgfx_sources
        "${lgfx_root}/src/lgfx/v1/lgfx_v1.cpp"
        "${lgfx_root}/src/lgfx/v1/lgfx_v1_panel.cpp"
        "${lgfx_root}/src/lgfx/v1/lgfx_v1_touch.cpp"
        "${lgfx_root}/src/lgfx/v1/lgfx_v1_platforms.cpp"
        "${lgfx_root}/src/lgfx/v1/LGFXBase.cpp"
        "${lgfx_root}/src/lgfx/v1/lgfx_fonts.cpp"
        "${lgfx_root}/src/lgfx/v1/panel/Panel_M5HDMI.cpp"
        "${lgfx_root}/src/lgfx/v1/touch/Touch_GSLx680.cpp"
        "${lgfx_root}/src/lgfx/Fonts/efont/lgfx_efont_cn.c"
        "${lgfx_root}/src/lgfx/Fonts/efont/lgfx_efont_ja.c"
        "${lgfx_root}/src/lgfx/Fonts/efont/lgfx_efont_kr.c"
        "${lgfx_root}/src/lgfx/Fonts/efont/lgfx_efont_tw.c"
        "${lgfx_root}/src/lgfx/Fonts/IPA/lgfx_font_japan.c"
        "${lgfx_root}/src/lgfx/utility/lgfx_miniz.c"
        "${lgfx_root}/src/lgfx/utility/lgfx_pngle.c"
        "${lgfx_root}/src/lgfx/utility/lgfx_qoi.c"
        "${lgfx_root}/src/lgfx/utility/lgfx_qrcode.c"
        "${lgfx_root}/src/lgfx/utility/lgfx_tjpgd.c")

    set(sources
        "${demo_dir}/vameter_user_demo.cpp"
        "storage.cpp"
        ${app_sources}
        ${hal_sources}
        ${smooth_ui_sources}
        ${mooncake_sources}
        ${encoder_sources}
        ${psychic_sources}
        ${lgfx_sources})

    set_source_files_properties("${demo_dir}/vameter_user_demo.cpp"
        PROPERTIES COMPILE_DEFINITIONS "app_main=vameter_factory_main")

    set(includes
        "${CMAKE_CURRENT_LIST_DIR}/compat"
        "${demo_dir}"
        "${app_dir}"
        "${smooth_ui_toolkit_SOURCE_DIR}/src"
        "${mooncake_SOURCE_DIR}/src"
        "${mooncake_SOURCE_DIR}/src/spdlog/include"
        "${lovyangfx_SOURCE_DIR}/src"
        "${arduinojson_SOURCE_DIR}/src"
        "${esp32encoder_SOURCE_DIR}/src"
        "${psychichttp_SOURCE_DIR}/src")

    set(embed_files "${_asset_bin}")
endif()

idf_component_register(
    SRCS ${sources}
    PRIV_INCLUDE_DIRS ${includes}
    PRIV_REQUIRES
        eh_agent
        espressif__arduino-esp32
        espressif__network_provisioning
        joltwallet__littlefs
        driver
        efuse
        esp_lcd
        esp_mm
        esp_timer
        esp_wifi
        esp_netif
        esp_event
        esp_http_server
        esp_https_server
        esp_http_client
        esp_https_ota
        esp-tls
        mbedtls
        nvs_flash
        spi_flash
        app_update
        esp_partition
    EMBED_FILES ${embed_files})

if(NOT CMAKE_BUILD_EARLY_EXPANSION)
    target_compile_options(${COMPONENT_LIB} PRIVATE
        -Wno-format-truncation
        -Wno-error
        $<$<COMPILE_LANGUAGE:CXX>:-Wno-overloaded-virtual>
        $<$<COMPILE_LANGUAGE:CXX>:-Wno-dangling-reference>)
endif()
