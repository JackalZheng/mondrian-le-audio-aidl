# POCO F5 Pro (mondrian) LE Audio AIDL HAL — 軟體 LC3（v0.7.8）

在 **POCO F5 Pro**（代號 `mondrian`，Snapdragon 8+ Gen 1 / SM8475，藍牙控制器為高通 `hastings`）的原廠系統上，
以 **KernelSU-Next 模組**補上 AOSP 的 **AIDL Bluetooth Audio HAL**，讓 LE Audio 以
**主機端軟體 LC3 編碼（Host-side Software LC3）** 運作。

目標環境：

| 項目 | 內容 |
| --- | --- |
| 機型 | POCO F5 Pro / Redmi K60（`mondrian`，SM8475 `taro`） |
| 系統 | HyperOS 3（中國版）：`/system` 為 Android 15，`/vendor` 為 Android 12（VNDK v31） |
| Root | KernelSU-Next（模組格式亦相容 Magisk） |
| 模組版本 | `v0.7.8`（`ksu_module/module.prop`） |

> 原廠 vendor 沒有 LE Audio 硬體 Offload 所需的 PAL / ACDB 支援，因此本專案走軟體編碼路徑。
> 可行性盤點見 [docs/sm8475-hardware-offload-audit.md](docs/sm8475-hardware-offload-audit.md)。

## 目前驗證狀態

| 耳機 | LE Audio 拓樸 | 結果 |
| --- | --- | --- |
| Google Pixel Buds Pro 2 | 單一 CIS（左右耳共用一條等時串流） | **可用**：軟體 LC3 播放正常 |
| Samsung Galaxy Buds3 Pro | 雙 CIS（左右耳各一條獨立串流） | **不可用**：出現規律的機械音／斷續 |

Buds3 Pro 的機械音不是編碼或排程問題，而是 `hastings` 控制器在 HCI ISO（軟體編碼）路徑上的
傳送緩衝上限：控制器只提供 **3 個 ISO 緩衝格**，且約每 **40 ms** 才歸還一次，吞吐上限約
**75 個 ISO 封包／秒**。Buds3 Pro 雙耳在 10 ms 幀長下需要 200 封包／秒，大量封包在藍牙 stack
被丟棄（`dropping ISO packet ... iso credits: 0`）。詳細量測見
[docs/buds3-pro-iso-bottleneck.md](docs/buds3-pro-iso-bottleneck.md)。

**建議：Buds3 Pro 維持使用 A2DP/AAC。** v0.7.5 之後的模組已讓 A2DP 繼續走原廠 QTI HIDL 2.1
Offload，LE Audio 則走 AIDL，兩者可以並存。

## 架構

```
 AudioFlinger
     │  audio HAL module "bluetooth_aidl"
     ▼
 audio.bluetooth_aidl.default.so ──── libbluetooth_audio_session_aidl.so
     │                                         ▲
     │                                         │ AIDL android.hardware.bluetooth.audio V4
     ▼                                         │ (LE_AUDIO_SOFTWARE_ENCODING_DATAPATH)
 android.hardware.audio.service_64 ── android.hardware.bluetooth.audio-impl.so
                                               ▲
                                               │ FMQ
                                   com.android.bluetooth (MiuiBluetooth, APEX)
                                               │ patched libbluetooth_jni.so
                                               ▼
                 IBluetoothHci@1.1 wrapper (android.hardware.bluetooth@1.0-service-qti)
                                               │
                 patched android.hardware.bluetooth@1.0-impl-qti.so ──► hastings 控制器 (HCI ISO)
```

### 1. AIDL Bluetooth Audio HAL（軟體編碼資料路徑）

- 以 AOSP `hardware/interfaces/bluetooth/audio`（V4）、`audio/bluetooth_hal`、`libfmq` 原始碼，
  用 Android NDK r27c 直接編成 vendor 端 ELF，連結目標機的 VNDK v31 / LLNDK 函式庫。
- `compat/` 提供在 VNDK v31 上編譯所需的替代標頭與最小實作；
  `compat/BluetoothAudioProviderFactory_mvp.cpp` 只建立軟體編碼 provider，Offload provider 回傳 null。
- `android.hardware.audio.service_64` 由 `compat/service_v31.cpp` 提供，負責註冊 AIDL
  `IBluetoothAudioProviderFactory/default`。
- 音訊 HAL 模組安裝為 `audio.bluetooth_aidl.default.so`，audio policy 內的模組命名為
  `bluetooth_aidl`，避免 AudioFlinger `loadHwModule_l` 以 `strncmp(..., "bluetooth", 9)` 比對時
  與原廠 `bluetooth_qti` 模組衝突。audio policy 另外加入 BLE Headset / Speaker 輸出與 BLE Headset 輸入路由。
- `src/audio_bluetooth_hw/stream_apis.cc`：v0.7.2 起將可接受的 `delay_report` 下限由 50 ms 改為
  > 0 ms，避免 LE Audio Low_Latency 回報的 22 ms 被判定為無效。

### 2. `IBluetoothHci@1.1` 包裝層（`hci_v11/`）

- 原廠只提供 `IBluetoothHci@1.0`，無法傳送／接收 HCI ISO 資料封包（packet type 0x05）。
- `hci_v11/src/BluetoothHciV11.cpp` 實作 `@1.1::IBluetoothHci`，對外宣告 `@1.1`，
  內部轉呼叫原廠 QTI 1.0 實作，並把收到的 ISO 封包以 `isoDataReceived` 回報給藍牙 stack。
- `hci_v11/patch_impl_qti.py` 修補原廠 `android.hardware.bluetooth@1.0-impl-qti.so`，
  讓 UART 接收端接受並正確解析 HCI ISO 封包（RX 0x05），並抑制
  `Received packet with wrong packet type:05` 的錯誤日誌。

### 3. `libbluetooth_jni.so` 修補（`patch_bt_jni.py`）

對 APEX `com.android.btservices` 內的小米 `libbluetooth_jni.so` 做定點修補（v0.7.6 共 39 條指令），
腳本會先核對原廠 SHA-256 與每個位址的原始指令，最後核對輸出 SHA-256：

| 版本 | 內容 |
| --- | --- |
| v0.6 | 還原小米修改過的 `LeAudioCodecConfiguration::IsInvalid()` 判斷（4 條指令），修正軟體 LC3 下 `data_interval_us = 0` |
| v0.7 | LC3 `GetBitsPerSample` 回報 16 bit |
| v0.7.4 | `GetPresentationDelay` 在偏好延遲為 0 時改回傳 `pres_delay_max`（Pixel Buds Pro 2 為 40 ms） |
| v0.7.5 | 32 處 A2DP 專用 transport 比較改寫，讓 A2DP 繼續使用原廠 QTI HIDL 2.1 Offload |
| v0.7.6 | 修正 v0.7.5 在 `0x6d8200` 的 ICF 衝突（該處被還原），改在 `A2dpCodecs::init()` 呼叫點 `0x86dbf8` 讓 A2DP Opus 判斷回傳 false |

### 4. KernelSU 模組掛載配置

| 模組內路徑 | 裝置上的位置 | 方式 |
| --- | --- | --- |
| `system/vendor/bin/hw/android.hardware.audio.service_64` | `/vendor/bin/hw/` | KSU magic mount |
| `system/vendor/lib64/android.hardware.bluetooth.audio-impl.so` | `/vendor/lib64/` | KSU magic mount |
| `system/vendor/lib64/libbluetooth_audio_session_aidl.so` | `/vendor/lib64/` | KSU magic mount |
| `system/vendor/lib64/hw/audio.bluetooth_aidl.default.so` | `/vendor/lib64/hw/` | KSU magic mount |
| `system/vendor/etc/vintf/manifest/bluetooth_audio.xml` | `/vendor/etc/vintf/manifest/` | 宣告 AIDL BT Audio V4 |
| `system/vendor/etc/audio/sku_cape_qssi/audio_policy_configuration.xml` | `/vendor/etc/audio/sku_cape_qssi/` | 加入 `bluetooth_aidl` 模組 |
| `system/vendor/bin/hw/android.hardware.bluetooth@1.0-service-qti` | `/vendor/bin/hw/` | 取代為 `@1.1` 包裝服務 |
| `system/vendor/lib64/hw/android.hardware.bluetooth@1.0-impl-qti.so` | `/vendor/lib64/hw/` | 修補後的原廠實作 |
| `system/vendor/lib64/android.hardware.bluetooth@1.1.so` | `/vendor/lib64/` | HIDL 1.1 介面函式庫 |
| `system/vendor/etc/vintf/manifest/bluetooth_hci_1_1.xml` | `/vendor/etc/vintf/manifest/` | 宣告 `@1.1::IBluetoothHci` |
| `files/libbluetooth_jni.so` | `/apex/com.android.btservices/lib64/libbluetooth_jni.so` | bind mount（SHA-256 防護） |
| `files/audio_set_scenarios.json` | `/apex/com.android.btservices/etc/bluetooth/le_audio/audio_set_scenarios.json` | bind mount |
| `files/audio_set_configurations.json` | `/apex/com.android.btservices/etc/bluetooth/le_audio/audio_set_configurations.json` | bind mount（v0.7.8 起：`One-TwoChan-SnkAse-Lc3_48_1` 為 10 ms / 每聲道 75 octets，雙聲道 SDU 150 B，120 kbps） |

- `post-fs-data.sh`：在 zygote64 啟動前做全域 APEX bind mount。
- `service.sh`：開機完成後確認 zygote64（嚴格比對 `argv[0]==zygote64 && Uid==0`）與 PID 1 的
  mount namespace 都看得到修補後的 APEX 檔案，必要時以 `nsenter` 補掛；若
  `com.android.bluetooth` 仍看到原廠檔案則重啟一次。v0.7.7 起 `service.sh` 不再等到 `sys.boot_completed=1` 之後 5 秒：一偵測到 zygote64 且其內的 `com.android.btservices` APEX 可讀（每 0.5 秒輪詢，最多 60 秒）就立刻把 3 個檔案補掛進 zygote64 與 PID 1，搶在 `com.android.bluetooth` 第一次啟動之前；開機完成後再複驗一次，只有藍牙程序仍看到舊檔時才重啟一次作為後備。日誌寫入 `/data/adb/mondrian_le_audio_v07.log`。
- `system.prop`：啟用 BAP / CSIP / VCP 等 LE Audio 相關 profile，並設定
  `persist.bluetooth.leaudio_offload.disabled=true` 強制軟體 LC3。
- `sepolicy.rule`：允許 audio HAL 註冊 AIDL 服務，以及藍牙程序與 audio HAL 之間的 binder / FMQ 通訊。
- 停用或移除模組即可完全回復原廠狀態。

## 儲存庫內容

```
.
├── README.md
├── docs/
│   ├── buds3-pro-iso-bottleneck.md        # hastings HCI ISO 吞吐瓶頸分析
│   └── sm8475-hardware-offload-audit.md   # 原廠 vendor 硬體 Offload 可行性盤點
├── src/                  # AOSP 原始碼與標頭（bluetooth audio HAL、libfmq、libbase、VNDK 標頭）
├── gen/                  # 由 src/aidl 產生的 AIDL NDK C++ 繫結（可用 gen_aidl.sh 重新產生）
├── compat/               # VNDK v31 相容層與 MVP factory / service
├── hci_v11/              # IBluetoothHci@1.1 包裝服務原始碼、建置腳本、impl-qti 修補腳本
├── ksu_module/           # KernelSU 模組的文字／設定檔（不含任何二進位）
├── scripts/
│   ├── verify_dist.py    # 檢查建置產物的 NEEDED 與未解析符號
│   └── check_syms.py     # 以參考 ROM 的 BT audio 函式庫比對符號（需自行準備 ref_libs/）
├── gen_aidl.sh
├── build_step1.sh        # 編譯 AIDL 繫結、libfmq、libbase 靜態庫
├── build_all.sh          # 編譯 4 個 vendor ELF
├── patch_bt_jni.py       # 產生 v0.7.6 修補版 libbluetooth_jni.so
└── pack_ksu.py           # 組裝並打包模組 zip
```

### 不包含在儲存庫中的檔案

基於授權與隱私，下列檔案**不**放入版本庫，需在建置時自行準備：

- Android NDK r27c（`toolchain/android-ndk-r27c`）與 build-tools 35 的 `aidl`。
- 從目標機取出的連結用系統函式庫 `device_libs/`：
  `libbinder_ndk.so`、`libbinder.so`、`libhidlbase.so`、`libcutils.so`、`libutils.so`、
  `liblog.so`、`libbase.so`、`libc++.so`、`libc.so`、`libm.so`、`libdl.so` 等。
- `hci_v11` 連結用的 vendor 函式庫 `hci_v11/vendor_libs/`：
  `android.hardware.bluetooth@1.0.so`、`android.hardware.bluetooth@1.1.so`、
  `libqti_vndfwk_detect_vendor.so` 等。
- 原廠 `libbluetooth_jni.so`（`/apex/com.android.btservices/lib64/`）與原廠
  `android.hardware.bluetooth@1.0-impl-qti.so`（`/vendor/lib64/hw/`）。
- 所有建置產物（`.so`、執行檔、模組 zip）與手機 log。

## 建置與打包

```bash
# 0) 準備工具鏈與目標機函式庫（不在版本庫內）
#    toolchain/android-ndk-r27c/、device_libs/、hci_v11/vendor_libs/
#    也可以用環境變數指定：NDK=...  DEVICE_LIBS=...  VLIBS=...  AIDL=...

# 1) （可選）重新產生 AIDL 繫結
AIDL=/path/to/build-tools/35.0.0/aidl ./gen_aidl.sh

# 2) 編譯 AIDL Bluetooth Audio HAL
./build_step1.sh
./build_all.sh
python3 scripts/verify_dist.py        # 應顯示 PASS

# 3) 編譯 IBluetoothHci@1.1 包裝服務
hci_v11/build.sh                     # 產生 hci_v11/out/android.hardware.bluetooth@1.0-service-qti
                                     # 並複製 android.hardware.bluetooth@1.1.so 到 hci_v11/out/

# 4) 修補原廠函式庫（從自己的手機取出）
adb pull /apex/com.android.btservices/lib64/libbluetooth_jni.so stock_libbluetooth_jni.so
adb pull /vendor/lib64/hw/android.hardware.bluetooth@1.0-impl-qti.so stock_impl_qti.so
python3 patch_bt_jni.py stock_libbluetooth_jni.so ksu_module/files/libbluetooth_jni.so
python3 hci_v11/patch_impl_qti.py stock_impl_qti.so hci_v11/out/android.hardware.bluetooth@1.0-impl-qti.so

# 5) 打包 KernelSU 模組
python3 pack_ksu.py
# -> dist/KSU-POCO-F5-Pro-LE-Audio-AIDL-MVP-v0.7.8.zip
```

`pack_ksu.py` 會把 `ksu_module/` 的文字檔複製到 `build/ksu_stage/`，再放入下列二進位後打包：

| 放入 `ksu_module/` 的位置 | 來源 |
| --- | --- |
| `system/vendor/bin/hw/android.hardware.audio.service_64` | `build/dist/bin/hw/` |
| `system/vendor/lib64/libbluetooth_audio_session_aidl.so` | `build/dist/lib64/` |
| `system/vendor/lib64/android.hardware.bluetooth.audio-impl.so` | `build/dist/lib64/` |
| `system/vendor/lib64/hw/audio.bluetooth_aidl.default.so` | `build/dist/lib64/hw/audio.bluetooth.default.so`（改名） |
| `system/vendor/bin/hw/android.hardware.bluetooth@1.0-service-qti` | `hci_v11/out/` |
| `system/vendor/lib64/android.hardware.bluetooth@1.1.so` | `hci_v11/out/` |
| `system/vendor/lib64/hw/android.hardware.bluetooth@1.0-impl-qti.so` | `hci_v11/patch_impl_qti.py` 輸出 |
| `files/libbluetooth_jni.so` | `patch_bt_jni.py` 輸出（v0.7.6） |

腳本會核對四個修補／HCI 檔案的 SHA-256 是否與 v0.7.6 發布版一致。使用原本建置環境產生的 HAL 函式庫打包時，模組內容與已發布的 v0.7.6 zip 逐檔相同。
本儲存庫的建置腳本加入了 `-ffile-prefix-map`，避免把建置機器的絕對路徑寫進二進位，
因此重新編譯出的 3 個 HAL 函式庫（不含路徑字串）與發布版的位元組不同，但 `scripts/verify_dist.py` 同樣通過。

> 注意：`patch_bt_jni.py` 與 `patch_impl_qti.py` 的位址只適用於本專案驗證過的原廠版本
> （以 SHA-256 辨識）。系統更新後若原廠檔案改變，腳本會拒絕修補。

## 授權

`src/` 內的 AOSP 原始碼依其檔頭採用 Apache License 2.0。原廠專有函式庫不在本儲存庫內。

## 變更紀錄

### v0.7.8
- `files/audio_set_configurations.json`：`One-TwoChan-SnkAse-Lc3_48_1` 由 7.5 ms / 每聲道 68 octets（`frame_duration: [0]`、`octets_per_codec_frame: [68, 0]`）
  改回 10 ms / 每聲道 75 octets（`frame_duration: [1]`、`octets_per_codec_frame: [75, 0]`），雙聲道 SDU 150 B、120 kbps、每秒 100 個封包，
  低於 `hastings` 的 155 B MTU。`One-TwoChan-SnkAse-Lc3_48_1_Low_Latency` 的 QoS 改指向新增的 `QoS_Config_10ms_75oct`
  （`target_latency: LOW`、`retransmission_number: 2`、`max_transport_latency: 10`）。其餘內容與 v0.7.7 相同。
- 原因：7.5 ms（7500 µs）週期在手機有負載時，軟體 LC3 的 `repeating_timer` 曾超時（最長 9420 µs），造成 ISO 連續丟包（每分鐘 19–57 包），
  Pixel Buds Pro 2 出現左右聲道不同步（左右平衡跑掉）。10 ms 週期多出 33% 的 CPU 餘裕，封包速率也符合 `hastings` 每秒歸還 100 個 ISO credit 的節奏。
- `service.sh`：完全沿用 v0.7.7，每 0.5 秒持續檢查 zygote64 的掛載直到 `sys.boot_completed=1`；實測開機時藍牙零重啟。
- `module.prop`：`v0.7.8` / `versionCode=708`；`customize.sh`、`pack_ksu.py` 版本標記同步更新。

### v0.7.7
- `files/audio_set_configurations.json`：把這個檔案納入模組的 bind mount（先前是在手機上以熱更新方式加入）。
  `One-TwoChan-SnkAse-Lc3_48_1` 維持 7.5 ms 幀長（`frame_duration: [0]`），每聲道 `octets_per_codec_frame` 由 75 改為 68，
  雙聲道 SDU 為 136 B。Pixel Buds Pro 2 實測穩態丟包明顯少於 7.5 ms / 70 octets 與 10 ms / 75 octets。其餘內容與原廠相同。
- `service.sh`：開機時 zygote64 會建立自己的 mount namespace，使 `post-fs-data.sh` 的 APEX bind mount 失效。
  舊版等到 `boot_completed` 後 5 秒才補掛，第一個 `com.android.bluetooth` 因此以原廠檔案啟動，耳機連上又斷開數次，最後藍牙被重啟一次。
  新版在背景先修正檔案屬性，再每 0.5 秒輪詢 zygote64 與 btservices APEX，就緒就立刻補掛；開機完成後再複驗，
  藍牙程序若已看到修補後的檔案就不重啟。
- `post-fs-data.sh`：版本標記更新為 v0.7.7，仍掛載全部 3 個檔案。
