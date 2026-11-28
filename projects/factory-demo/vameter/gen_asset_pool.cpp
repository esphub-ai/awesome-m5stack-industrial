// SPDX-License-Identifier: MIT
// Host build-time tool that packs VAMeter-Firmware's static assets into a binary
// matching StaticAsset_t so it can be embedded directly in app.bin (.rodata)
// without requiring a separate flash partition.
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iostream>
#include <string>

#include "fonts/fonts.h"
#include "fonts/types.h"
#include "images/images.h"
#include "images/types.h"
#include "localization/types.h"
#include "theme/types.h"
#include "web/types.h"

struct StaticAsset_t
{
    FontPool_t Font;
    ImagePool_t Image;
    ColorPool_t Color;
    TextPool_t Text;
    WebPagePool_t WebPage;
};

static bool copy_file(const std::string& path, uint8_t* dst, size_t max_size)
{
    std::ifstream file(path, std::ios::binary | std::ios::ate);
    if (!file.is_open()) {
        std::cerr << "gen_asset_pool: failed to open " << path << "\n";
        return false;
    }
    const auto size = static_cast<size_t>(file.tellg());
    if (size > max_size) {
        std::cerr << "gen_asset_pool: " << path << " (" << size << " bytes) exceeds " << max_size << "\n";
        return false;
    }
    file.seekg(0, std::ios::beg);
    file.read(reinterpret_cast<char*>(dst), static_cast<std::streamsize>(size));
    return file.good();
}

int main(int argc, char** argv)
{
    if (argc != 3) {
        std::cerr << "usage: " << argv[0] << " <assets-dir> <output-bin>\n";
        return 1;
    }
    const std::string assets_dir = argv[1];
    const std::string out_bin = argv[2];
    auto* pool = new StaticAsset_t{};

    if (!copy_file(assets_dir + "/fonts/Montserrat-SemiBold-16.vlw", pool->Font.montserrat_semibold_16,
                   sizeof(pool->Font.montserrat_semibold_16)) ||
        !copy_file(assets_dir + "/fonts/Montserrat-SemiBold-24.vlw", pool->Font.montserrat_semibold_24,
                   sizeof(pool->Font.montserrat_semibold_24)) ||
        !copy_file(assets_dir + "/fonts/Montserrat-SemiBold-36.vlw", pool->Font.montserrat_semibold_36,
                   sizeof(pool->Font.montserrat_semibold_36)) ||
        !copy_file(assets_dir + "/fonts/Montserrat-SemiBoldItalic-14.vlw", pool->Font.montserrat_semibolditalic_14,
                   sizeof(pool->Font.montserrat_semibolditalic_14)) ||
        !copy_file(assets_dir + "/fonts/Montserrat-SemiBoldItalic-24.vlw", pool->Font.montserrat_semibolditalic_24,
                   sizeof(pool->Font.montserrat_semibolditalic_24)) ||
        !copy_file(assets_dir + "/fonts/Montserrat-SemiBoldItalic-72.vlw", pool->Font.montserrat_semibolditalic_72,
                   sizeof(pool->Font.montserrat_semibolditalic_72))) {
        return 1;
    }

    std::memcpy(pool->Font.efontCN_16_subset_data, efontCN_16_subset_data, efontCN_16_subset_data_size);
    std::memcpy(pool->Font.efontCN_24_subset_data, efontCN_24_subset_data, efontCN_24_subset_data_size);
    std::memcpy(pool->Font.efontJA_16_subset_data, efontJA_16_subset_data, efontJA_16_subset_data_size);
    std::memcpy(pool->Font.efontJA_24_subset_data, efontJA_24_subset_data, efontJA_24_subset_data_size);

    std::memcpy(pool->Image.AppFile.app_icon, image_data_icon_app_files, image_data_icon_app_files_size);
    std::memcpy(pool->Image.AppLauncher.next_icon, image_data_icon_next, image_data_icon_next_size);
    std::memcpy(pool->Image.AppLauncher.vameter_logo, image_data_vameter_logo, image_data_vameter_logo_size);
    std::memcpy(pool->Image.AppLauncher.vameter_logo_light, image_data_vameter_logo_light, image_data_vameter_logo_light_size);
    std::memcpy(pool->Image.AppLauncher.guide_map, image_data_guide_map, image_data_guide_map_size);
    std::memcpy(pool->Image.AppPowerMonitor.app_icon, image_data_icon_app_power_monitor, image_data_icon_app_power_monitor_size);
    std::memcpy(pool->Image.AppPowerMonitor.page_bus_power_panel, image_data_panel_app_bus_power, image_data_panel_app_bus_power_size);
    std::memcpy(pool->Image.AppPowerMonitor.page_bus_volt_panel, image_data_panel_app_bus_volt, image_data_panel_app_bus_volt_size);
    std::memcpy(pool->Image.AppPowerMonitor.page_shunt_current_panel, image_data_panel_app_shunt_current, image_data_panel_app_shunt_current_size);
    std::memcpy(pool->Image.AppPowerMonitor.page_shunt_volt_panel, image_data_panel_app_shunt_volt, image_data_panel_app_shunt_volt_size);
    std::memcpy(pool->Image.AppPowerMonitor.spinner_icon, image_data_spinner, image_data_spinner_size);
    std::memcpy(pool->Image.AppWaveform.app_icon, image_data_icon_app_waveform, image_data_icon_app_waveform_size);
    std::memcpy(pool->Image.AppWaveform.current_panel, image_data_panel_app_waveform_a, image_data_panel_app_waveform_a_size);
    std::memcpy(pool->Image.AppWaveform.voltage_panel, image_data_panel_app_waveform_v, image_data_panel_app_waveform_v_size);
    std::memcpy(pool->Image.AppRemote.app_icon, image_data_icon_app_remote, image_data_icon_app_remote_size);
    std::memcpy(pool->Image.AppSettings.app_icon, image_data_icon_app_settings, image_data_icon_app_settings_size);
    std::memcpy(pool->Image.AppSettings.avatar_forairaaaaa, image_data_avatar_forairaaaaa, image_data_avatar_forairaaaaa_size);
    std::memcpy(pool->Image.AppSettings.avatar_gtxyj, image_data_avatar_gtxyj, image_data_avatar_gtxyj_size);

    if (!copy_file(assets_dir + "/web/syscfg.html", pool->WebPage.syscfg, sizeof(pool->WebPage.syscfg)) ||
        !copy_file(assets_dir + "/web/favicon.ico", pool->WebPage.favicon, sizeof(pool->WebPage.favicon))) {
        return 1;
    }

    std::ofstream out(out_bin, std::ios::binary);
    out.write(reinterpret_cast<const char*>(pool), sizeof(StaticAsset_t));
    if (!out.good()) {
        std::cerr << "gen_asset_pool: failed to write " << out_bin << "\n";
        return 1;
    }
    delete pool;
    return 0;
}
