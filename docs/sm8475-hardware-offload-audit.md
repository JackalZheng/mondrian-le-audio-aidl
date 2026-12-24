# SM8475（POCO F5 Pro）LE Audio 硬體 Offload 可行性盤點

目的：確認能否在原廠 HyperOS（Android 12 `/vendor`）上啟用 LE Audio **硬體 Offload**，
讓 LE Audio 音訊改由 ADSP 處理、不經過 HCI ISO 通道，以避開
[Buds3 Pro 遇到的 HCI ISO 吞吐瓶頸](buds3-pro-iso-bottleneck.md)。

盤點方式：唯讀檢查手機 `/vendor` 的函式庫、設定檔、ACDB 與 ADSP 韌體，
並與 LineageOS SM8450 CAF 的開源 PAL（AudioReach PAL）原始碼比對。

## 原廠 `/vendor` 盤點

### 已存在的元件

- ADSP 韌體（`adsp.b18`）內含 LC3 編解碼模組（`lc3_enc_module` / `lc3_dec_module`）。
- `/vendor/lib64/lib_bt_ble.so` 存在；`resourcemanager_*.xml` 內有
  `CODEC_TYPE_LC3` 對應 `lib_bt_ble.so` 的設定，目前用於 A2DP / SCO 的 LC3。
- 系統屬性 `ro.bluetooth.leaudio_offload.supported=true`，但模組將
  `persist.bluetooth.leaudio_offload.disabled` 設為 `true` 以強制軟體 LC3。

### 缺少的四層

| 層級 | 檢查結果 |
| --- | --- |
| 1. PAL 與 Primary Audio HAL | `libar-pal.so` 完全沒有 `PAL_DEVICE_OUT_BLUETOOTH_BLE` / `PAL_DEVICE_IN_BLUETOOTH_BLE`；`audio.primary.taro.so` 也沒有 BLE 輸出裝置 |
| 2. PAL 設定檔 | 所有 `resourcemanager_*.xml` 與 `usecaseKvManager.xml` 都沒有 `BLUETOOTH_BLE`，也沒有 BLE 的 `BT_PROFILE`（`0xB4000003`） |
| 3. ACDB 校準檔 | 檢查全部 11 份 `*_acdb_cal.acdb`（含本機使用的 `Tutu_acdb_cal.acdb`），只有 A2DP（`0xB4000002`）與 SCO（`0xB4000001`）的圖，沒有 BLE（`0xB4000003`）的圖 |
| 4. Offload 橋接層 | `btaudio_offload_if.so` 只提供舊版 HIDL 2.0/2.1 A2DP 介面，沒有新版 PAL 使用的 AIDL `audio_stream_open_api(LE_AUDIO_HARDWARE_OFFLOAD_...)` |

本專案模組的 `BluetoothAudioProviderFactory` 也不提供 Offload provider，
`BluetoothLeAudioCodecsProvider` 以 `compat/` 內的最小實作替代。

## 若從原始碼建置硬體 Offload

1. **AIDL Bluetooth Audio HAL（Offload 版）**
   以本儲存庫 `src/` 內完整的 AOSP 原始碼，改用 `LeAudioOffloadAudioProvider.cpp` 與完整版
   `BluetoothLeAudioCodecsProvider.cpp`，並補上 `/vendor/etc/le_audio_codec_capabilities.xml`。
   這一步以現有 NDK 環境即可完成。
2. **AudioReach PAL + AGM**
   取得 LineageOS `android_vendor_qcom_opensource_arpal-lx` 與 `agm`。SM8450 CAF 的
   `lineage-20.0` PAL 同樣沒有 BLE；`lineage-22.x-caf-sm8450` 的 PAL 才有
   `PAL_DEVICE_OUT_BLUETOOTH_BLE`。需要完整 AOSP / Soong 環境建置，並補齊
   `resourcemanager`、`usecaseKvManager.xml` 與 `audio_policy_configuration.xml`（BLE 裝置需掛入 `primary` 模組）。
3. **Primary Audio HAL 與 AIDL 版 `btaudio_offload_if.so`**
   讓 `audio.primary.taro.so` 能將 `AUDIO_DEVICE_OUT_BLE_HEADSET` 導入 PAL，
   並透過 AIDL 介面與 Bluetooth Audio HAL 溝通。
4. **ACDB（閉源門檻）**
   前三步完成後，PAL 開啟 BLE 串流時會以 `0xB4000003` 向 ACDB 查詢 DSP 音訊圖；
   原廠 ACDB 沒有這張圖，會直接失敗。ACDB 只能由高通閉源校準工具產生，
   或從**同平台 SM8475（`taro`）且原廠已實作 LE Audio Offload 的 ROM** 整套移植
   ACDB + PAL + Audio HAL + `btaudio_offload_if`，同時必須通過 Android 12 vendor 的 ABI 相容性。
   目前尚未確認哪一台 SM8475 的原廠 ROM 具備這套元件。

## 結論

在原廠 HyperOS 上，**無法只靠開源編譯或 KernelSU 模組啟用 LE Audio 硬體 Offload**。
DSP 端已有 LC3 模組，但 PAL、PAL 設定檔、ACDB BLE 音訊圖與 AIDL Offload 橋接層四層都缺少，
其中 **ACDB 的 BLE 圖屬閉源產物**，是最難跨越的門檻。

實務上：Pixel Buds Pro 2 可繼續使用本專案的軟體 LC3；Buds3 Pro 建議使用 A2DP/AAC。
