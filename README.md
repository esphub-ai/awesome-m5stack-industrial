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
| `blink` | PowerHub Blink | `m5stack/powerhub` | `5c5d06ad-58ba-497f-9086-f4c8c52c0a26` |
| `bus-voltage` | VAMeter Bus Voltage | `m5stack/vameter` | `c38b75c9-5eda-4800-8b12-2a0e422ed820` |
| `buttons` | Station Buttons | `m5stack/station` | `fb9f55fe-3b36-4b01-9340-5274c9360df9` |
| `hello-display` | DinMeter Hello Display | `m5stack/dinmeter` | `1591e6ea-a913-420c-98d0-1ffe2b2fdece` |

## Local Validation & Build

```bash
npm run validate
npm test
python3 scripts/build.py --all --out dist
```
