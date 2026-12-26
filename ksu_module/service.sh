#!/system/bin/sh
# v0.7.7: mount the patched APEX files (libbluetooth_jni.so, audio_set_scenarios.json,
# audio_set_configurations.json) into zygote64 (strictly argv[0]==zygote64 && Uid==0)
# and PID 1 as early as possible, BEFORE com.android.bluetooth first starts.
#
# Why: zygote64 starts with its own mount namespace and loses the global bind-mounts
# made by post-fs-data.sh. v0.7.6 waited for sys.boot_completed=1 + 5 s, so the first
# com.android.bluetooth started with stock files (LE Audio handshake drops / reconnect
# loop) and was then killed once. v0.7.7 adds an early phase that polls every 0.5 s for
# zygote64 + the btservices APEX and patches immediately, then re-verifies after boot.
# com.android.bluetooth is restarted only as a last-resort fallback if it still sees
# old files after boot.
# Runs in background; never blocks boot.

MODDIR="${0%/*}"
LOG="/data/adb/mondrian_le_audio_v07.log"

JNI_SRC="$MODDIR/files/libbluetooth_jni.so"
JNI_DST="/apex/com.android.btservices/lib64/libbluetooth_jni.so"
JNI_NEW="09cd7f199987e9d831c713f3464cc78e1b1c4d2cc7014cccd51eb5e788b7b3bd"

SCN_SRC="$MODDIR/files/audio_set_scenarios.json"
SCN_DST="/apex/com.android.btservices/etc/bluetooth/le_audio/audio_set_scenarios.json"
SCN_NEW=""

CFG_SRC="$MODDIR/files/audio_set_configurations.json"
CFG_DST="/apex/com.android.btservices/etc/bluetooth/le_audio/audio_set_configurations.json"
CFG_NEW=""

EARLY_WAIT_MAX=60   # seconds to wait for zygote64 + btservices APEX (polled every 0.5 s)
BOOT_WAIT_MAX=120   # seconds to wait for sys.boot_completed=1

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

# apex_ready_in_zygote: zygote64 exists and apexd has mounted com.android.btservices inside it
apex_ready_in_zygote() {
  refresh_zygote || return 1
  [ -n "$ZYGOTE_PID" ] || return 1
  [ -r "/proc/$ZYGOTE_PID/root$JNI_DST" ] || return 1
  [ -r "/proc/$ZYGOTE_PID/root$SCN_DST" ] || return 1
  if [ -n "$CFG_NEW" ]; then [ -r "/proc/$ZYGOTE_PID/root$CFG_DST" ] || return 1; fi
  return 0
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

# ns_patched PID : true if PID's mount namespace sees all patched files
ns_patched() {
  [ "$(sha_in_ns "$1" "$JNI_DST")" = "$JNI_NEW" ] || return 1
  [ "$(sha_in_ns "$1" "$SCN_DST")" = "$SCN_NEW" ] || return 1
  if [ -n "$CFG_NEW" ]; then [ "$(sha_in_ns "$1" "$CFG_DST")" = "$CFG_NEW" ] || return 1; fi
  return 0
}

# patch_ns PID TAG : bind-mount all 3 files into PID's namespace if needed
patch_ns() {
  _tpid="$1"; _tag="$2"
  if ns_patched "$_tpid"; then
    log_msg "OK: $_tag (pid $_tpid) already sees patched APEX files"
    return 0
  fi
  if pick_nsenter "$_tpid"; then
    ensure_mount "$_tpid" "$JNI_SRC" "$JNI_DST" "$JNI_NEW" "libbluetooth_jni.so"
    ensure_mount "$_tpid" "$SCN_SRC" "$SCN_DST" "$SCN_NEW" "audio_set_scenarios.json"
    [ -n "$CFG_NEW" ] && ensure_mount "$_tpid" "$CFG_SRC" "$CFG_DST" "$CFG_NEW" "audio_set_configurations.json"
  fi
  ns_patched "$_tpid"
}

bt_state() {
  # prints "pid=.. jni=.. scn=.. cfg=.." for each running com.android.bluetooth
  for _b in $(pidof com.android.bluetooth 2>/dev/null); do
    echo "pid=$_b jni=$(sha_in_ns "$_b" "$JNI_DST") scn=$(sha_in_ns "$_b" "$SCN_DST") cfg=$(sha_in_ns "$_b" "$CFG_DST")"
  done
}

(
  log_msg "v0.7.7 service start (MODDIR=$MODDIR)"

  # (a) Fix SELinux attrs / ownership immediately and compute source SHA-256s
  fix_src_attrs "$JNI_SRC" u:object_r:system_lib_file:s0
  fix_src_attrs "$SCN_SRC" u:object_r:system_file:s0
  SCN_NEW="$(sha "$SCN_SRC")"
  if [ -f "$CFG_SRC" ]; then
    CFG_NEW="$(sha "$CFG_SRC")"
    fix_src_attrs "$CFG_SRC" u:object_r:system_file:s0
  fi
  log_msg "module files: jni=$(sha "$JNI_SRC") scenarios=$SCN_NEW configurations=$CFG_NEW"
  if [ "$(sha "$JNI_SRC")" != "$JNI_NEW" ] || [ -z "$SCN_NEW" ]; then
    log_msg "ERROR: module APEX source verification failed; exiting safely"
    exit 0
  fi
  [ -n "$CFG_NEW" ] || log_msg "WARN: $CFG_SRC missing; configurations will not be mounted"

  # (b) Phase 1: early mount, racing ahead of com.android.bluetooth
  n=0
  EARLY_MAX_TICKS=$((EARLY_WAIT_MAX * 2))
  until apex_ready_in_zygote; do
    if [ "$n" -ge "$EARLY_MAX_TICKS" ]; then break; fi
    sleep 0.5
    n=$((n + 1))
  done
  if apex_ready_in_zygote; then
    log_msg "phase1: zygote64 pid=$ZYGOTE_PID with btservices APEX ready after ~$((n / 2)).$(( (n % 2) * 5 ))s; ns=$(readlink "/proc/$ZYGOTE_PID/ns/mnt" 2>/dev/null) init_ns=$(readlink /proc/1/ns/mnt 2>/dev/null)"
    log_msg "phase1 before: zygote64 jni=$(sha_in_ns "$ZYGOTE_PID" "$JNI_DST") scn=$(sha_in_ns "$ZYGOTE_PID" "$SCN_DST") cfg=$(sha_in_ns "$ZYGOTE_PID" "$CFG_DST") | pid1 jni=$(sha_in_ns 1 "$JNI_DST") scn=$(sha_in_ns 1 "$SCN_DST") cfg=$(sha_in_ns 1 "$CFG_DST")"
    log_msg "phase1 bt at mount time: $(bt_state | tr '\n' ';')"
    patch_ns 1 "phase1 pid 1"
    refresh_zygote
    if [ -n "$ZYGOTE_PID" ]; then
      if patch_ns "$ZYGOTE_PID" "phase1 zygote64"; then
        log_msg "phase1: zygote64 pid=$ZYGOTE_PID patched"
      else
        log_msg "WARN: phase1: zygote64 pid=$ZYGOTE_PID not fully patched; will retry after boot"
      fi
    fi
    log_msg "phase1 after: zygote64 jni=$(sha_in_ns "$ZYGOTE_PID" "$JNI_DST") scn=$(sha_in_ns "$ZYGOTE_PID" "$SCN_DST") cfg=$(sha_in_ns "$ZYGOTE_PID" "$CFG_DST")"
    log_msg "phase1 bt after mount: $(bt_state | tr '\n' ';')"
  else
    log_msg "WARN: phase1: zygote64 + btservices APEX not ready after ${EARLY_WAIT_MAX}s; continuing to post-boot check"
  fi

  # (c) Phase 2: post-boot verify & fallback
  w=0
  while [ "$(getprop sys.boot_completed 2>/dev/null)" != "1" ] && [ "$w" -lt "$BOOT_WAIT_MAX" ]; do
    sleep 1
    w=$((w + 1))
  done
  if [ "$(getprop sys.boot_completed 2>/dev/null)" = "1" ]; then
    log_msg "boot_completed=1 after ${w}s (counted from end of phase1)"
  else
    log_msg "WARN: boot_completed not 1 after ${BOOT_WAIT_MAX}s; continuing anyway"
  fi

  # PID 1 (init ns): keep global view consistent for processes not forked from zygote64
  patch_ns 1 "phase2 pid 1"

  # zygote64 ns (may have restarted or been rebuilt during boot and lost the mounts)
  if ! apex_ready_in_zygote; then
    sleep 2
    apex_ready_in_zygote
  fi
  if [ -z "$ZYGOTE_PID" ]; then
    log_msg "ERROR: zygote64 not found after boot; skipping zygote64 patch"
  else
    log_msg "phase2: zygote64 pid=$ZYGOTE_PID ns=$(readlink "/proc/$ZYGOTE_PID/ns/mnt" 2>/dev/null)"
    patch_ns "$ZYGOTE_PID" "phase2 zygote64"
  fi

  Z_JNI="$(sha_in_ns "$ZYGOTE_PID" "$JNI_DST")"
  Z_SCN="$(sha_in_ns "$ZYGOTE_PID" "$SCN_DST")"
  Z_CFG="$(sha_in_ns "$ZYGOTE_PID" "$CFG_DST")"
  log_msg "zygote64 now: jni=$Z_JNI scn=$Z_SCN cfg=$Z_CFG"

  # Restart com.android.bluetooth once ONLY if it still sees old files and zygote64 is verified patched
  BT_KILLED=0
  for BTPID in $(pidof com.android.bluetooth 2>/dev/null); do
    B_JNI="$(sha_in_ns "$BTPID" "$JNI_DST")"
    B_SCN="$(sha_in_ns "$BTPID" "$SCN_DST")"
    B_CFG="$(sha_in_ns "$BTPID" "$CFG_DST")"
    if [ "$B_JNI" != "$JNI_NEW" ] || [ "$B_SCN" != "$SCN_NEW" ] || { [ -n "$CFG_NEW" ] && [ "$B_CFG" != "$CFG_NEW" ]; }; then
      if [ "$Z_JNI" = "$JNI_NEW" ] && [ "$Z_SCN" = "$SCN_NEW" ] && { [ -z "$CFG_NEW" ] || [ "$Z_CFG" = "$CFG_NEW" ]; } && [ "$BT_KILLED" = "0" ]; then
        log_msg "INFO: com.android.bluetooth pid=$BTPID sees old files (jni=$B_JNI scn=$B_SCN cfg=$B_CFG); restarting once (fallback)"
        kill "$BTPID" 2>/dev/null || true
        BT_KILLED=1
      else
        log_msg "WARN: com.android.bluetooth pid=$BTPID sees old files (jni=$B_JNI scn=$B_SCN cfg=$B_CFG); not restarting (zygote64 patched=$Z_JNI/$Z_SCN/$Z_CFG, killed=$BT_KILLED)"
      fi
    else
      log_msg "OK: com.android.bluetooth pid=$BTPID sees patched files (no restart needed!)"
    fi
  done
  [ -n "$(pidof com.android.bluetooth 2>/dev/null)" ] || log_msg "INFO: com.android.bluetooth not running at check time"

  if [ "$BT_KILLED" = "1" ]; then
    sleep 15
  else
    sleep 3
  fi

  # (d) VERIFY all 3 files in zygote64, pid 1 and com.android.bluetooth
  refresh_zygote
  log_msg "VERIFY zygote64=$ZYGOTE_PID jni=$(sha_in_ns "$ZYGOTE_PID" "$JNI_DST") scn=$(sha_in_ns "$ZYGOTE_PID" "$SCN_DST") cfg=$(sha_in_ns "$ZYGOTE_PID" "$CFG_DST")"
  log_msg "VERIFY zygote64 mountinfo: $(grep btservices "/proc/$ZYGOTE_PID/mountinfo" 2>/dev/null | grep -E 'libbluetooth_jni|audio_set_scenarios|audio_set_configurations' | awk '{print $4 " -> " $5}' | tr '\n' ';')"
  log_msg "VERIFY pid1 jni=$(sha_in_ns 1 "$JNI_DST") scn=$(sha_in_ns 1 "$SCN_DST") cfg=$(sha_in_ns 1 "$CFG_DST")"
  for BTPID in $(pidof com.android.bluetooth 2>/dev/null); do
    log_msg "VERIFY bt pid=$BTPID jni=$(sha_in_ns "$BTPID" "$JNI_DST") scn=$(sha_in_ns "$BTPID" "$SCN_DST") cfg=$(sha_in_ns "$BTPID" "$CFG_DST")"
    log_msg "VERIFY bt jni map: $(grep 'libbluetooth_jni.so' "/proc/$BTPID/maps" 2>/dev/null | head -n 1)"
  done
  log_msg "VERIFY hci service: $(getprop init.svc.vendor.bluetooth-1-0-qti 2>/dev/null) pid=$(pidof android.hardware.bluetooth@1.0-service-qti 2>/dev/null)"
  log_msg "v0.7.7 service done"
) &

exit 0
