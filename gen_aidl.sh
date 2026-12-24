#!/usr/bin/env bash
# Regenerate the AIDL NDK C++ bindings in gen/ from the .aidl sources in src/aidl/.
# gen/ is committed, so this step is only needed if the .aidl files change.
#
# Requires the Android SDK build-tools "aidl" compiler (Android 15 / build-tools 35).
#   AIDL=/path/to/aidl ./gen_aidl.sh
set -euo pipefail
ROOT="${ROOT:-$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)}"
AIDL="${AIDL:-$ROOT/toolchain/build-tools/android-15/aidl}"
SRC="$ROOT/src/aidl"
GEN="$ROOT/gen"

if [ ! -x "$AIDL" ]; then
  echo "ERROR: aidl compiler not found at $AIDL (set AIDL=/path/to/aidl)" >&2
  exit 1
fi

hash_of() { sed -n "${2:-1}p" "$SRC/$1/.hash" | tr -d '\n'; }

rm -rf "$GEN"
mkdir -p "$GEN/include" "$GEN/src"

gen_pkg() {
  # gen_pkg <package dir> <version> <hash> [extra -I dirs...]
  local pkg="$1" ver="$2" hash="$3"; shift 3
  local incs=()
  local d
  for d in "$@"; do incs+=(-I "$SRC/$d"); done
  mapfile -t files < <(find "$SRC/$pkg" -name '*.aidl' | sort)
  "$AIDL" --lang=ndk --structured --stability=vintf --min_sdk_version=31 \
    --version="$ver" --hash="$hash" "${incs[@]}" \
    -h "$GEN/include" -o "$GEN/src" "${files[@]}"
}

# Imported interfaces first, then android.hardware.bluetooth.audio V4.
gen_pkg common_v2             2 "$(hash_of common_v2)"             common_v2
gen_pkg fmq_v1                1 "$(hash_of fmq_v1 1)"              fmq_v1 common_v2
gen_pkg audio_common_v3       3 "$(hash_of audio_common_v3)"       audio_common_v3 media_audio_common_v3 common_v2
gen_pkg media_audio_common_v3 3 "$(hash_of media_audio_common_v3)" media_audio_common_v3 common_v2
gen_pkg bt_audio_v4           4 "$(hash_of bt_audio_v4)"           bt_audio_v4 audio_common_v3 media_audio_common_v3 common_v2 fmq_v1

echo "Generated $(find "$GEN/src" -name '*.cpp' | wc -l) .cpp and $(find "$GEN" -name '*.h' | wc -l) .h files"

# Normalize paths recorded in the "Using:" comment of generated files so the
# committed gen/ tree does not depend on the checkout location or on where the
# aidl compiler lives. The compiler records real (symlink-resolved) paths.
python3 - "$ROOT" "$AIDL" "$GEN" <<'PY'
import os, re, sys
root, aidl, gen = sys.argv[1:4]
prefixes = set()
for p in (root, os.path.realpath(root), os.path.dirname(aidl), os.path.realpath(os.path.dirname(aidl))):
    prefixes.add(p.rstrip("/") + "/")
prefixes = sorted(prefixes, key=len, reverse=True)
left = 0
for d, _, files in os.walk(gen):
    for fn in files:
        path = os.path.join(d, fn)
        with open(path, encoding="utf-8") as f:
            text = f.read()
        new = text
        for pre in prefixes:
            new = new.replace(pre, "")
        if new != text:
            with open(path, "w", encoding="utf-8") as f:
                f.write(new)
        if re.search(r"(^| )/\S*/(src/aidl|gen|toolchain)/", new, re.M):
            left += 1
if left:
    print(f"WARN: absolute paths remain in {left} generated files", file=sys.stderr)
PY
