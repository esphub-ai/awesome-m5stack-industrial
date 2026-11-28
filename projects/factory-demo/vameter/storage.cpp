// SPDX-License-Identifier: MIT
#include <algorithm>
#include <array>
#include <cstdint>
#include "esp_littlefs.h"
#include "esp_log.h"
#include "esp_partition.h"

extern "C" {

static const char* TAG = "fs";
static const char* kBasePath = "/spiflash";
static const char* kPartitionLabel = "data";

static bool is_erased(const esp_partition_t& partition)
{
    std::array<uint8_t, 1024> buffer;
    for (size_t offset = 0; offset < partition.size; offset += buffer.size()) {
        size_t length = std::min<size_t>(buffer.size(), partition.size - offset);
        if (esp_partition_read(&partition, offset, buffer.data(), length) != ESP_OK ||
            !std::all_of(buffer.begin(), buffer.begin() + length, [](uint8_t byte) { return byte == 0xff; })) {
            return false;
        }
    }
    return true;
}

uint8_t fs_init()
{
    esp_vfs_littlefs_conf_t conf = {};
    conf.base_path = kBasePath;
    conf.partition_label = kPartitionLabel;
    esp_err_t err = esp_vfs_littlefs_register(&conf);
    if (err == ESP_FAIL) {
        const auto* partition = esp_partition_find_first(
            ESP_PARTITION_TYPE_DATA, ESP_PARTITION_SUBTYPE_DATA_LITTLEFS, kPartitionLabel);
        if (partition && is_erased(*partition)) {
            conf.format_if_mount_failed = true;
            err = esp_vfs_littlefs_register(&conf);
        }
    }
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Failed to mount LittleFS (%s)", esp_err_to_name(err));
        return 0;
    }
    return 1;
}

uint8_t fs_deinit()
{
    esp_err_t err = esp_vfs_littlefs_unregister(kPartitionLabel);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Failed to unmount LittleFS (%s)", esp_err_to_name(err));
        return 0;
    }
    return 1;
}

uint8_t fs_format()
{
    esp_err_t err = esp_littlefs_format(kPartitionLabel);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Failed to format LittleFS (%s)", esp_err_to_name(err));
        return 0;
    }
    return 1;
}

const char* fs_get_base_path()
{
    return kBasePath;
}

void* fs_get_wl_handler()
{
    return nullptr;
}

uint8_t msc_mode_init()
{
    ESP_LOGW(TAG, "USB MSC mode is unavailable on the EspHub LittleFS data partition");
    return 0;
}

uint8_t msc_mode_deinit()
{
    return 1;
}

} // extern "C"
