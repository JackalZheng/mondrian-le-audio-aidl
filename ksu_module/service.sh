#!/system/bin/sh
# v0.7.6: after boot completes (and zygote64's mount namespace has settled),
# make sure zygote64 (strictly argv[0]==zygote64 && Uid==0) and PID 1 see the
# patched APEX files (libbluetooth_jni.so, audio_set_scenarios.json). If com.android.bluetooth was started before
# the mount and still sees stock files, restart it once.
# Runs in background; never blocks boot.

MODDIR="${0%/*}"
LOG="/data/adb/mondrian_le_audio_v07.log"

JNI_SRC="$MODDIR/files/libbluetooth_jni.so"
JNI_DST="/apex/com.android.btservices/lib64/libbluetooth_jni.so"
JNI_NEW="09cd7f199987e9d831c713f3464cc78e1b1c4d2cc7014cccd51eb5e788b7b3bd"

SCN_SRC="$MODDIR/files/audio_set_scenarios.json"
SCN_DST="/apex/com.android.btservices/etc/bluetooth/le_audio/audio_set_scenarios.json"
SCN_NEW=""

BOOT_WAIT_MAX=120   # seconds to wait for sys.boot_completed=1
SETTLE_WAIT=5       # seconds after boot_completed for zygote64 ns to settle

log_msg() {
  echo "$(date '+%Y-%m-%d %H:%M:%S' 2>/dev/null || echo boot) [service] $1" >> "$LOG" 2>/dev/null
}
sha() { /system/bin/sha256sum "$1" 2>/dev/null | cut -d' ' -f1; }
sha_in_ns() { /system/bin/sha256sum "/proc/$1/root$2" 2>/dev/null | cut -d' ' -f1; }

fix_src_attrs() {
  # fix_src_attrs FILE CTX
  chown 1000:1000 "$1" 2>/dev/null || true
  chmod 0644 "$1" 2>/dev/null || true
  /system/bin/chcon "$2" "$1" 2>/dev/null || true
  log_msg "attrs $1: $(ls -lZ "$1" 2>/dev/null | awk '{print $1, $3 ":" $4, $5}')"
}

ZYGOTE_PID=""
refresh_zygote() {
  ZYGOTE_PID=""
  for _p in /proc/[0-9]*; do
    _pid="${_p#/proc/}"
    [ -r "$_p/cmdline" ] && [ -r "$_p/status" ] || continue
    _arg0="$(tr '\0' '\n' < "$_p/cmdline" 2>/dev/null | head -n 1)"
    [ "$_arg0" = "zygote64" ] || continue
    _uid="$(awk '/^Uid:/ {print $2; exit}' "$_p/status" 2>/dev/null)"
    if [ "$_uid" = "0" ]; then
      ZYGOTE_PID="$_pid"
      return 0
    fi
  done
  return 1
}

NSENTER=""
pick_nsenter() {
  _pid="$1"
  _ns="$(readlink "/proc/$_pid/ns/mnt" 2>/dev/null)"
  for _cand in "/system/bin/nsenter" "/data/adb/ksu/bin/busybox nsenter"; do
    _got="$($_cand -t "$_pid" -m -- readlink /proc/self/ns/mnt 2>/dev/null)"
    if [ -n "$_ns" ] && [ "$_got" = "$_ns" ]; then
      NSENTER="$_cand"
      log_msg "nsenter OK: '$_cand -t $_pid -m' enters ns $_ns"
      return 0
    fi
    log_msg "nsenter check: '$_cand -t $_pid -m' gave '$_got' (want $_ns)"
  done
  NSENTER=""
  return 1
}

# ensure_mount PID SRC DST NEWSHA LABEL
ensure_mount() {
  _pid="$1"; _src="$2"; _dst="$3"; _new="$4"; _label="$5"
  _cur="$(sha_in_ns "$_pid" "$_dst")"
  if [ "$_cur" = "$_new" ]; then
    log_msg "OK: $_label already patched in pid $_pid ns"
    return 0
  fi
  log_msg "INFO: $_label in pid $_pid ns is $_cur (want $_new); bind-mounting"
  [ -n "$NSENTER" ] || { log_msg "ERROR: $_label no working nsenter for pid $_pid"; return 1; }
  if $NSENTER -t "$_pid" -m -- /system/bin/mount --bind "$_src" "$_dst" 2>>"$LOG"; then
    $NSENTER -t "$_pid" -m -- /system/bin/mount -o remount,ro,bind "$_dst" 2>>"$LOG" || log_msg "INFO: $_label remount,ro not applied (kept as mounted)"
    _after="$(sha_in_ns "$_pid" "$_dst")"
    if [ "$_after" = "$_new" ]; then
      log_msg "OK: $_label bind-mount into pid $_pid ns verified"
      return 0
    fi
    log_msg "ERROR: $_label mount did not take effect in pid $_pid (sha=$_after)"
    return 1
  fi
  log_msg "ERROR: $_label nsenter mount --bind into pid $_pid failed"
  return 1
}

(
  log_msg "v0.7.6 service start (MODDIR=$MODDIR)"

  w=0
  while [ "$(getprop sys.boot_completed 2>/dev/null)" != "1" ] && [ "$w" -lt "$BOOT_WAIT_MAX" ]; do
    sleep 1
    w=$((w + 1))
  done
  if [ "$(getprop sys.boot_completed 2>/dev/null)" = "1" ]; then
    log_msg "boot_completed=1 after ${w}s"
  else
    log_msg "WARN: boot_completed not 1 after ${BOOT_WAIT_MAX}s; continuing anyway"
  fi
  sleep "$SETTLE_WAIT"

  fix_src_attrs "$JNI_SRC" u:object_r:system_lib_file:s0
  fix_src_attrs "$SCN_SRC" u:object_r:system_file:s0
  SCN_NEW="$(sha "$SCN_SRC")"
  log_msg "module files: jni=$(sha "$JNI_SRC") scenarios=$SCN_NEW"
  if [ "$(sha "$JNI_SRC")" != "$JNI_NEW" ] || [ -z "$SCN_NEW" ]; then
    log_msg "ERROR: module APEX source verification failed; exiting safely"
    exit 0
  fi

  refresh_zygote
  if [ -z "$ZYGOTE_PID" ] || [ ! -f "$JNI_DST" ] || [ ! -f "$SCN_DST" ]; then
    log_msg "ERROR: zygote64 or APEX targets missing (zygote64=$ZYGOTE_PID); exiting safely"
    exit 0
  fi
  log_msg "zygote64 pid=$ZYGOTE_PID ns=$(readlink "/proc/$ZYGOTE_PID/ns/mnt" 2>/dev/null) init_ns=$(readlink /proc/1/ns/mnt 2>/dev/null)"
  log_msg "before: zygote64 jni=$(sha_in_ns "$ZYGOTE_PID" "$JNI_DST") scn=$(sha_in_ns "$ZYGOTE_PID" "$SCN_DST") | pid1 jni=$(sha_in_ns 1 "$JNI_DST") scn=$(sha_in_ns 1 "$SCN_DST")"

  # PID 1 (init ns): keep global view consistent for processes not forked from zygote64
  if [ "$(sha_in_ns 1 "$JNI_DST")" != "$JNI_NEW" ] || [ "$(sha_in_ns 1 "$SCN_DST")" != "$SCN_NEW" ]; then
    if pick_nsenter 1; then
      ensure_mount 1 "$JNI_SRC" "$JNI_DST" "$JNI_NEW" "libbluetooth_jni.so"
      ensure_mount 1 "$SCN_SRC" "$SCN_DST" "$SCN_NEW" "audio_set_scenarios.json"
    fi
  else
    log_msg "OK: pid 1 already sees patched APEX files"
  fi

  # zygote64 ns (may have been rebuilt after boot and lost post-fs-data mounts)
  refresh_zygote
  if [ "$(sha_in_ns "$ZYGOTE_PID" "$JNI_DST")" != "$JNI_NEW" ] || [ "$(sha_in_ns "$ZYGOTE_PID" "$SCN_DST")" != "$SCN_NEW" ]; then
    if pick_nsenter "$ZYGOTE_PID"; then
      ensure_mount "$ZYGOTE_PID" "$JNI_SRC" "$JNI_DST" "$JNI_NEW" "libbluetooth_jni.so"
      ensure_mount "$ZYGOTE_PID" "$SCN_SRC" "$SCN_DST" "$SCN_NEW" "audio_set_scenarios.json"
    fi
  else
    log_msg "OK: zygote64 already sees patched APEX files"
  fi

  Z_JNI="$(sha_in_ns "$ZYGOTE_PID" "$JNI_DST")"
  Z_SCN="$(sha_in_ns "$ZYGOTE_PID" "$SCN_DST")"
  log_msg "zygote64 now: jni=$Z_JNI scn=$Z_SCN"

  # Restart com.android.bluetooth once if it sees stock files and zygote64 is patched
  BT_KILLED=0
  for BTPID in $(pidof com.android.bluetooth 2>/dev/null); do
    B_JNI="$(sha_in_ns "$BTPID" "$JNI_DST")"
    B_SCN="$(sha_in_ns "$BTPID" "$SCN_DST")"
    if [ "$B_JNI" != "$JNI_NEW" ] || [ "$B_SCN" != "$SCN_NEW" ]; then
      if [ "$Z_JNI" = "$JNI_NEW" ] && [ "$Z_SCN" = "$SCN_NEW" ] && [ "$BT_KILLED" = "0" ]; then
        log_msg "INFO: com.android.bluetooth pid=$BTPID sees old files (jni=$B_JNI scn=$B_SCN); restarting once"
        kill "$BTPID" 2>/dev/null || true
        BT_KILLED=1
      else
        log_msg "WARN: com.android.bluetooth pid=$BTPID sees old files (jni=$B_JNI scn=$B_SCN); not restarting (zygote64 patched=$Z_JNI/$Z_SCN, killed=$BT_KILLED)"
      fi
    else
      log_msg "OK: com.android.bluetooth pid=$BTPID sees patched files"
    fi
  done
  [ -n "$(pidof com.android.bluetooth 2>/dev/null)" ] || log_msg "INFO: com.android.bluetooth not running at check time"

  if [ "$BT_KILLED" = "1" ]; then
    sleep 15
  else
    sleep 3
  fi

  refresh_zygote
  log_msg "VERIFY zygote64=$ZYGOTE_PID jni=$(sha_in_ns "$ZYGOTE_PID" "$JNI_DST") scn=$(sha_in_ns "$ZYGOTE_PID" "$SCN_DST")"
  log_msg "VERIFY zygote64 mountinfo: $(grep btservices "/proc/$ZYGOTE_PID/mountinfo" 2>/dev/null | grep -E 'libbluetooth_jni|audio_set_scenarios' | awk '{print $4 " -> " $5}' | tr '\n' ';')"
  log_msg "VERIFY pid1 jni=$(sha_in_ns 1 "$JNI_DST") scn=$(sha_in_ns 1 "$SCN_DST")"
  for BTPID in $(pidof com.android.bluetooth 2>/dev/null); do
    log_msg "VERIFY bt pid=$BTPID jni=$(sha_in_ns "$BTPID" "$JNI_DST") scn=$(sha_in_ns "$BTPID" "$SCN_DST")"
    log_msg "VERIFY bt jni map: $(grep 'libbluetooth_jni.so' "/proc/$BTPID/maps" 2>/dev/null | head -n 1)"
  done
  log_msg "VERIFY hci service: $(getprop init.svc.vendor.bluetooth-1-0-qti 2>/dev/null) pid=$(pidof android.hardware.bluetooth@1.0-service-qti 2>/dev/null)"
  log_msg "v0.7.6 service done"
) &

exit 0
