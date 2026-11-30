# PowerHub simulation

The portal is M5Stack PowerHub UserDemo's unmodified `powerhub/data/index.html.gz` from commit `b85316bd10e3ab676371f5af24bdef5f8c00d309`. Source files identify M5Stack Technology CO LTD as the copyright holder and include SPDX notices. See [LICENSE.upstream](../LICENSE.upstream).

## Browser

Install Python Playwright and Chromium, then run from the project directory:

```bash
python simulation/web.py /path/to/pinned/upstream/powerhub/data images --chromium /usr/bin/chromium
```

The loopback server serves the upstream gzip bytes and mocks the firmware HTTP responses. The browser exercises the Wi-Fi scan, network selection, configuration submission, poster start, and EzData token-pending screen. See `web.log` for the run. This simulates the portal's client behavior. Real AP/STA, BluFi, EzData, and physical output control need hardware.

## ESP32-S3 QEMU

Use the ESP-IDF v5.5.4 build with `IDF_TARGET=esp32s3`, the repository's 16 MiB partition layout, and the PowerHub project defaults. Build both the application and the ESP-IDF bootloader. The flash helper places the app in EspHub's `ota_2` slot, keeps the data partition erased for first boot, and writes a matching OTA selector.

Run with Espressif QEMU 9.2.2 and the ESP32-S3 rev 0.3 eFuse image that `idf.py qemu` generates:

```bash
python simulation/qemu_flash.py "$BUILD_DIR" "$BUILD_DIR/powerhub-factory-demo.bin" flash.bin
timeout 70 qemu-system-xtensa -M esp32s3 -nographic -serial mon:stdio -nic none \
  -drive file=flash.bin,if=mtd,format=raw \
  -drive "file=$BUILD_DIR/qemu_efuse.bin,if=none,format=raw,id=efuse" \
  -global driver=nvram.esp32s3.efuse,property=drive,value=efuse \
  -global driver=timer.esp32s3.timg,property=wdt_disable,value=true 2>&1 | tee qemu.log
```

See `qemu.log` for the real firmware boot. The bootloader selected `ota_2` at `0x220000`, the EspHub agent started, the blank LittleFS volume initialized, and the upstream launcher reached the setup AP call. The run reached Wi-Fi PHY calibration. The external PowerHub controller timed out over I²C in QEMU. Real SoftAP, Wi-Fi association, BluFi, EzData and power outputs remain unverified.
