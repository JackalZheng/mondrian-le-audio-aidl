#!/system/bin/sh
ui_print "- Installing POCO F5 Pro LE Audio AIDL HAL MVP v0.7.8"
ui_print "- Target: mondrian (HyperOS 3 / Android 15 system + Android 12 VNDK v31 vendor)"
ui_print "- Changes through v0.7.8:"
ui_print "  1. IBluetoothHci@1.1 wrapper + RX 0x05 & ring_buffer quiet impl-qti + bluetooth@1.1.so"
ui_print "  2. LE Audio microphone route in bluetooth_aidl audio policy"
ui_print "  3. 5-instruction patched libbluetooth_jni.so + scenarios JSON (SDU <= 155 B)"
ui_print "  4. v0.7.2: HAL delay_report >=1 ms accepted, post-boot zygote64/PID 1 APEX mount"
ui_print "  5. v0.7.3: Conversational/Live 7.5 ms (16_1) fix, quiet wrong packet type:05, strict zygote64 PID"
ui_print "  6. v0.7.4: Media back to Low_Latency (mtl=8 ms); presentation delay = pres_delay_max (40 ms); stock audio_set_configurations.json"
ui_print "  7. v0.7.5: A2DP/AAC back on stock QTI HIDL 2.1 offload (A2DP-only transport compares patched); LE Audio keeps AIDL"
ui_print "  8. v0.7.6: fix 0x6d8200 ICF collision (LE Audio broadcast/offload checks restored); A2DP Opus disabled only at the A2dpCodecs::init() call site 0x86dbf8"
ui_print "  9. v0.7.7: audio_set_configurations.json 48 kHz stereo 7.5 ms / 68 octets (136 B stereo SDU); service.sh early zygote64 mount (0.5 s poll) before com.android.bluetooth starts"
ui_print " 10. v0.7.8: audio_set_configurations.json 48 kHz stereo back to 10 ms / 75 octets (150 B stereo SDU, 120 kbps); keeps v0.7.7 service.sh zygote64 watcher"
ui_print "- Setting permissions and SELinux contexts..."

set_perm_recursive "$MODPATH/system/vendor" 0 0 0755 0644
set_perm "$MODPATH/system/vendor/bin/hw/android.hardware.audio.service_64" 0 2000 0755 u:object_r:hal_audio_default_exec:s0
set_perm "$MODPATH/system/vendor/lib64/libbluetooth_audio_session_aidl.so" 0 0 0644 u:object_r:vendor_file:s0
set_perm "$MODPATH/system/vendor/lib64/android.hardware.bluetooth.audio-impl.so" 0 0 0644 u:object_r:vendor_file:s0
set_perm "$MODPATH/system/vendor/lib64/hw/audio.bluetooth_aidl.default.so" 0 0 0644 u:object_r:vendor_file:s0
set_perm "$MODPATH/system/vendor/etc/vintf/manifest/bluetooth_audio.xml" 0 0 0644 u:object_r:vendor_configs_file:s0
set_perm "$MODPATH/system/vendor/etc/vintf/manifest/bluetooth_hci_1_1.xml" 0 0 0644 u:object_r:vendor_configs_file:s0
set_perm "$MODPATH/system/vendor/etc/audio/sku_cape_qssi/audio_policy_configuration.xml" 0 0 0644 u:object_r:vendor_configs_file:s0

# IBluetoothHci@1.1 (contexts match stock phone: service bluetooth:bluetooth 0755 hal_bluetooth_default_exec; libs root:root 0644 vendor_file)
set_perm "$MODPATH/system/vendor/bin/hw/android.hardware.bluetooth@1.0-service-qti" 1002 1002 0755 u:object_r:hal_bluetooth_default_exec:s0
set_perm "$MODPATH/system/vendor/lib64/hw/android.hardware.bluetooth@1.0-impl-qti.so" 0 0 0644 u:object_r:vendor_file:s0
set_perm "$MODPATH/system/vendor/lib64/android.hardware.bluetooth@1.1.so" 0 0 0644 u:object_r:vendor_file:s0

set_perm "$MODPATH/files" 0 0 0755 u:object_r:system_file:s0
set_perm "$MODPATH/files/libbluetooth_jni.so" 1000 1000 0644 u:object_r:system_lib_file:s0
set_perm "$MODPATH/files/audio_set_scenarios.json" 1000 1000 0644 u:object_r:system_file:s0
set_perm "$MODPATH/files/audio_set_configurations.json" 1000 1000 0644 u:object_r:system_file:s0
set_perm "$MODPATH/post-fs-data.sh" 0 0 0755
set_perm "$MODPATH/service.sh" 0 0 0755

ui_print "- Done! Reboot to activate. Disable/remove module in KernelSU-Next to fully revert."
