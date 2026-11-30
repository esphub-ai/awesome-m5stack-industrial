# awesome-m5stack-industrial

EspHub projects and firmware examples for the **M5Stack Industrial** series (`m5stack/dinmeter`, `m5stack/powerhub`, `m5stack/station`, `m5stack/vameter`).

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
