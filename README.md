# awesome-m5stack-industrial

EspHub projects and firmware examples for the **M5Stack Industrial** series (`m5stack/dinmeter`, `m5stack/powerhub`, `m5stack/station`, `m5stack/vameter`).

## On EspHub

[EspHub](https://esphub.ai) gives coding agents such as Claude Code, Codex, and Cursor MCP tools to build, wirelessly OTA-flash, roll back, and remotely access ESP32 boards. The projects in this repository are published to the EspHub catalog and can be installed over the air.

- **Board pages:** [M5Stack DinMeter](https://esphub.ai/boards/m5stack/dinmeter) · [M5Stack PowerHub](https://esphub.ai/boards/m5stack/powerhub) · [M5Stack Station](https://esphub.ai/boards/m5stack/station) · [M5Stack VAMeter](https://esphub.ai/boards/m5stack/vameter)
- **Project pages:** [VAMeter Factory Demo](https://esphub.ai/projects/vameter-factory-demo) · [PowerHub Factory Demo](https://esphub.ai/projects/powerhub-factory-demo)
- **Compare:** [ESP32-S3 boards with display](https://esphub.ai/boards/best/esp32-s3-display) · [Battery-powered ESP32 boards](https://esphub.ai/boards/best/esp32-battery)
- **Browse:** [All M5Stack boards](https://esphub.ai/boards/m5stack) · [All ESP32 boards](https://esphub.ai/boards) · [All projects](https://esphub.ai/projects)

## Supported Boards

| Board ID | Model | SoC | Flash | `m5_board_id` |
|---|---|---|---|---|
| `m5stack/dinmeter` | M5Stack DinMeter | `esp32s3` | 8 MB (Quad) | `13` |
| `m5stack/powerhub` | M5Stack PowerHub | `esp32s3` | 16 MB (Quad) | `146` |
| `m5stack/station` | M5Stack Station | `esp32` | 16 MB (Quad) | `9` |
| `m5stack/vameter` | M5Stack VAMeter | `esp32s3` | 8 MB (Quad) | `16` |

## Projects

| Slug | Name | Boards | EspHub Project ID |
|---|---|---|---|
| `factory-demo` | VAMeter Factory Demo | `m5stack/vameter` | `c38b75c9-5eda-4800-8b12-2a0e422ed820` |
| `powerhub-factory-demo` | PowerHub Factory Demo | `m5stack/powerhub` | `10aaf17f-f4e4-4f07-a65f-a762706df15e` |

## Local Validation & Build

```bash
npm run validate
npm test
python3 scripts/build.py --all --out dist
```

## Return to EspHub Bootloader

Hold the listed button while powering on the board. Keep it pressed until the application samples it at startup.

| Board | Button |
|---|---|
| `m5stack/vameter` | BtnA (press the rotary encoder) |

For an in-app **Return to EspHub Bootloader** action, include `eh_agent.h` and call `eh_enter_bootloader()` after `eh_agent_start()` succeeds. The device restarts on success. If the call returns an error, report it in the application.
