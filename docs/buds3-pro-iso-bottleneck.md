# Galaxy Buds3 Pro 機械音：hastings 控制器 HCI ISO 吞吐瓶頸

## 現象

- POCO F5 Pro（`mondrian`，SM8475，藍牙控制器高通 `hastings`）安裝 v0.7.6 模組後，
  Pixel Buds Pro 2 以軟體 LC3 播放正常。
- Galaxy Buds3 Pro 以 LE Audio 播放時出現規律的機械音／斷續。
- 將 Media 設定由 7.5 ms 幀長改為 10 ms（`Lc3_48_2_Low_Latency`）後「好一點，但還是機械音」。
- 只戴單耳（另一耳放回充電盒）時機械音再改善一點，但仍存在。

## 直接原因：ISO 封包在藍牙 stack 被丟棄

播放期間 log 持續出現：

```
W bluetooth: .../stack/btm/btm_iso_impl.h:575 send_iso_data: dropping ISO packet, len: 100, iso credits: 0, iso handle: 0x3
```

`iso credits: 0` 代表主機端已經沒有可用的 ISO 傳送緩衝額度（flow-control credits），
新產生的 SDU 只能丟棄。被丟棄的 LC3 幀在耳機端造成缺幀，聽起來就是機械音。

## 瓶頸：3 個 ISO 緩衝格、約每 40 ms 歸還一次

從 HCI snoop 觀察送出的 ISO 封包與控制器回報的 Number Of Completed Packets（NCP）事件：

- 控制器提供的 ISO 傳送緩衝總數只有 **3 格**。
- 額度大約每 **40 ms** 才批次歸還一次。
- 因此 HCI ISO 路徑的吞吐上限約為 **3 × (1000 / 40) ≈ 75 個封包／秒**。
  實測送出的 ISO 封包速率約 **75 pkt/s**（兩段播放分別為 74.9 與 75.2 pkt/s）。

### 雙耳（兩條 CIS）

Buds3 Pro 左右耳各使用一條獨立的 CIS。10 ms 幀長下每耳每秒 100 個封包，合計需要
**200 pkt/s**，但只能送出約 75 pkt/s，約 **37.5%** 的吞吐；右耳約 75%、左耳約 50% 的封包被丟棄。
7.5 ms 幀長需要約 267 pkt/s，理論上只剩約 28%，所以改成 10 ms 會好一點，但仍然大量掉幀。

### 單耳（一條 CIS）

只連左耳時需求降為 **100 pkt/s**。掉包紀錄呈固定節拍：**每 40 ms 固定掉 1 包**。
也就是每 40 ms 產生 4 個封包，而控制器每 40 ms 只歸還 3 格額度，第 4 包必定被丟棄，
固定損失 **25%**。這與「單耳改善一點，但仍有規律機械音」的聽感一致。

## 已排除的因素

| 可能原因 | 檢查結果 |
| --- | --- |
| 軟體 LC3 編碼器時脈不穩 | 編碼輸出節奏穩定，未見抖動 |
| AudioFlinger underrun | 播放期間沒有 underrun |
| FMQ / HAL 資料路徑 | 資料持續送達藍牙 stack，掉包發生在 stack 送往控制器的 ISO 層 |
| `GetPresentationDelay` 40 ms 修補 | 只影響播放延遲緩衝，與 ISO 額度無關 |
| 改用 `High_Reliability` 設定或提高重傳次數 | 所有 48 kHz 設定的幀長最長為 10 ms，無法降低每秒封包數；重傳還會額外消耗額度 |

## 結論

瓶頸位於 `hastings` 控制器在**軟體編碼（HCI ISO）路徑**上的韌體限制：ISO 傳送緩衝只有 3 格、
約 40 ms 歸還一次，上限約 75 pkt/s。單 CIS 的 Pixel Buds Pro 2 在此上限內可以正常播放；
雙 CIS 的 Buds3 Pro 即使單耳也超出上限。調整 LE Audio 設定檔、重傳次數或本專案的修補都無法解決。

高通平台一般以 ADSP 硬體 Offload 傳送 LE Audio，資料不經過 HCI ISO 通道；但本機原廠
Android 12 vendor 缺少 Offload 所需的元件，見
[sm8475-hardware-offload-audit.md](sm8475-hardware-offload-audit.md)。

**目前建議：Buds3 Pro 使用 A2DP/AAC**（v0.7.5 起 A2DP 維持原廠 QTI HIDL 2.1 Offload）。
