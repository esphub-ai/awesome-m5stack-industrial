# PowerHub simulation

The portal is M5Stack PowerHub UserDemo's unmodified `powerhub/data/index.html.gz` from commit `b85316bd10e3ab676371f5af24bdef5f8c00d309`. Source files identify M5Stack Technology CO LTD as the copyright holder and include SPDX notices.

## Browser

Install Python Playwright and Chromium, then run from the project directory:

```bash
python simulation/web.py /path/to/pinned/upstream/powerhub/data images --chromium /usr/bin/chromium
```

The loopback server serves the upstream gzip bytes and mocks the firmware HTTP responses. The browser exercises the Wi-Fi scan, network selection, configuration submission, poster start, and EzData token-pending screen. See `web.log` for the run. This simulates the portal's client behavior. Real AP/STA, BluFi, EzData, and physical output control need hardware.
