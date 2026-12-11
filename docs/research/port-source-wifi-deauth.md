# Port source: Wi-Fi deauth app — ticket #8

> Authorized security testing only (networks you own / are permitted to test). Gated behind the
> Settings TX-unlock toggle, which resets OFF each boot. This is deauth only — NOT RF jamming.

## Recommendation
Port from **ESP32 Marauder (justcallmekoko, MIT)** — the only candidate that is MIT-licensed, actively
maintained, and **confirmed to build on Arduino-ESP32 3.x / ESP-IDF 5.x and run on the ESP32-S3 while
actually transmitting deauth frames**. Take two small pieces (~100–150 lines) and rewrite everything else
around our LVGL UI. Do **not** use SpacehuhnTech's deauther (ESP8266-only, maintainer declines ESP32).

## Candidates
- **ESP32 Marauder** (MIT) — scan (`WiFi.scanNetworks`) + targeted/broadcast deauth; S3 + core 3.3.x in CI.
  Structurally a 13k-line monolith coupled to TFT_eSPI/SD/BLE/GPS — extract the deauth island only. **Chosen.**
- **SpacehuhnTech esp8266_deauther** (GPLv3) — ESP8266-only by design. Ruled out.
- **Raw `esp_wifi_80211_tx`** — you'd rediscover Marauder's exact bypass; start from Marauder instead.

## ESP32-S3 / IDF 5.x caveats
- `esp_wifi_80211_tx` **rejects deauth frames by default** (filtered by `ieee80211_raw_frame_sanity_check`).
- **Marauder's bypass (the thing to take):** define a strong C symbol overriding the SDK's weak one:
  `extern "C" int ieee80211_raw_frame_sanity_check(int32_t a,int32_t,int32_t){return a==31337?1:0;}` and
  self-check `...(31337,0,0)==1` at boot. Cleaner than `-Wl,--wrap`; no build-flag surgery.
- Confirmed linking/running on esp32-s3 + Arduino-ESP32 core 3.3.4 (IDF 5.x) in Marauder's CI matrix.
- **Effectiveness ceiling (not a bug):** 802.11w PMF (mandatory on WPA3, common on WPA2) defeats deauth.
  Single 2.4 GHz radio = one channel at a time; `esp_wifi_set_channel` to the target before TX.
- Override is fragile (undocumented symbol) — keep the self-check so a broken bypass fails loud.

## Take vs rewrite
- **Take (~verbatim, keep MIT attribution):** the sanity-check override + 31337 self-check; the
  `deauth_frame_default` template + `sendDeauthFrame()` (`esp_wifi_80211_tx(WIFI_IF_AP,…)`, 3×-burst);
  the channel-set-then-TX sequence and the scan-result parsing.
- **Rewrite:** everything else into `apps/wifi/` (`on_enter`/`on_exit`), AP-list model, LVGL views, and the
  Settings-toggle gating (Marauder has no such safety). Replicate Marauder's AP/APSTA init before TX.
- **Board note:** native ESP32-S3 Wi-Fi — independent of the 3V3_RF SPI bus; **no RF_EN, no bus mutex.**

## Sources
- https://github.com/justcallmekoko/ESP32Marauder  (MIT; WiFiScan.cpp override + sendDeauthFrame)
- https://github.com/SpacehuhnTech/esp8266_deauther/wiki/Supported-Devices  (ESP32 not supported)
- https://docs.espressif.com/projects/esp-idf/en/v6.0/esp32/api-guides/wifi-driver/wifi-vendor-features.html
- https://wildspider.github.io/2021/07/01/esp32-bad-wifi.html  (sanity-check gate)
- https://docs.espressif.com/projects/esp-idf/en/release-v6.1/esp32s3/api-guides/wifi-security.html  (PMF)
