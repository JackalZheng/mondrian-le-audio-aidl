#!/system/bin/sh
# v0.7.7: global APEX bind-mounts BEFORE zygote64 starts, so zygote64 (and every app
# forked from it, including com.android.bluetooth) inherits them.
# SHA-256 guarded; every failure path exits 0.

MODDIR="${0%/*}"
LOG="/data/adb/mondrian_le_audio_v07.log"

JNI_SRC="$MODDIR/files/libbluetooth_jni.so"
JNI_DST="/apex/com.android.btservices/lib64/libbluetooth_jni.so"
JNI_ORIG="fa15099c63a3095b5f918c989fd3e1945067a2e608213de1810de7baebf5e894"
JNI_V06="384507bd3617a486e01f46d39a810b3c29282a2a529d67fd26f3de0542a9b9d5"
JNI_NEW="09cd7f199987e9d831c713f3464cc78e1b1c4d2cc7014cccd51eb5e788b7b3bd"
JNI_V074="e0ce08d429d921def1f6a91de5373bfc68afa80913c81d6f2c44b9120def3746"
JNI_V075="a01064a631a32c559e6600845d95d8f29681cfd6018646502abddcbce3665cc0"
JNI_V07="9b20cac31a3eafcbb2b8331582fdee4999ee669b983351808ad195ecd77cf052"

SCN_SRC="$MODDIR/files/audio_set_scenarios.json"
SCN_DST="/apex/com.android.btservices/etc/bluetooth/le_audio/audio_set_scenarios.json"
SCN_ORIG="eb2f6fc63f53673dabb53fb2a22ab6e1be1a3330aa52088031013d5158934451"

CFG_SRC="$MODDIR/files/audio_set_configurations.json"
CFG_DST="/apex/com.android.btservices/etc/bluetooth/le_audio/audio_set_configurations.json"
CFG_ORIG="a852d9432f81f0fb01a1b0546f12ff34c476fbced5a2e7e210bd3cc442caccd8"


log_msg() {
  echo "$(date '+%Y-%m-%d %H:%M:%S' 2>/dev/null || echo boot) [post-fs-data] $1" >> "$LOG" 2>/dev/null
}
sha() { /system/bin/sha256sum "$1" 2>/dev/null | cut -d' ' -f1; }

# mount_global SRC DST NEWSHA CTX LABEL ALLOWED...
mount_global() {
  _src="$1"; _dst="$2"; _new="$3"; _ctx="$4"; _label="$5"
  shift 5
  if [ ! -f "$_src" ]; then log_msg "ERROR: $_label source missing: $_src; skip"; return 1; fi
  _gs="$(sha "$_src")"
  if [ "$_gs" != "$_new" ]; then log_msg "ERROR: $_label source SHA-256 mismatch (got=$_gs want=$_new); skip"; return 1; fi
  if [ ! -f "$_dst" ]; then log_msg "INFO: $_dst not present yet in post-fs-data; deferring to service.sh"; return 1; fi
  chown 1000:1000 "$_src" 2>/dev/null || true
  chmod 0644 "$_src" 2>/dev/null || true
  /system/bin/chcon "$_ctx" "$_src" 2>/dev/null || true
  _cur="$(sha "$_dst")"
  if [ "$_cur" = "$_new" ]; then log_msg "INFO: $_label already patched globally; nothing to do"; return 0; fi
  _ok=0
  for _a in "$@"; do [ "$_cur" = "$_a" ] && _ok=1; done
  if [ "$_ok" != "1" ]; then log_msg "WARN: $_label target SHA-256 unexpected (got=$_cur); OTA updated? Skipping safely"; return 1; fi
  if /system/bin/mount --bind "$_src" "$_dst" 2>>"$LOG"; then
    /system/bin/mount -o remount,ro,bind "$_dst" 2>/dev/null || true
    _after="$(sha "$_dst")"
    if [ "$_after" = "$_new" ]; then
      log_msg "OK: global bind-mount $_src -> $_dst (was $_cur)"
      return 0
    fi
    log_msg "ERROR: $_label mount returned success but SHA-256 after=$_after"
    return 1
  fi
  log_msg "ERROR: $_label global mount --bind failed"
  return 1
}

: > "$LOG" 2>/dev/null
log_msg "v0.7.7 start (MODDIR=$MODDIR)"
mount_global "$JNI_SRC" "$JNI_DST" "$JNI_NEW" u:object_r:system_lib_file:s0 "libbluetooth_jni.so" "$JNI_ORIG" "$JNI_V06" "$JNI_V07" "$JNI_V074" "$JNI_V075"
SCN_NEW="$(sha "$SCN_SRC")"
mount_global "$SCN_SRC" "$SCN_DST" "$SCN_NEW" u:object_r:system_file:s0 "audio_set_scenarios.json" "$SCN_ORIG"
if [ -f "$CFG_SRC" ]; then
  CFG_NEW="$(sha "$CFG_SRC")"
  mount_global "$CFG_SRC" "$CFG_DST" "$CFG_NEW" u:object_r:system_file:s0 "audio_set_configurations.json" "$CFG_ORIG"
fi
exit 0
