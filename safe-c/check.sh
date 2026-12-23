#!/bin/sh
# Builds each example with Safe C against an installed libsodium and checks the
# result named on its first line.
#   SAFECC=safecc PREFIX=/usr/local safe-c/check.sh
cd "$(dirname "$0")" || exit 1
CC=${SAFECC:-safecc}
PREFIX=${PREFIX:-$(pkg-config --variable=prefix libsodium)}
OUT=$(mktemp -d)
bad=0
for f in examples/*.c; do
  want=$(sed -n '1s,^// \([a-z]*\): .*,\1,p' "$f")
  text=$(sed -n '1s,^// [a-z]*: ,,p' "$f")
  "$CC" -I include -isystem "$PREFIX/include" "$f" -L"$PREFIX/lib" -lsodium \
    -o "$OUT/a" >"$OUT/build" 2>&1
  built=$?
  ran=0
  [ $built = 0 ] && { "$OUT/a" >"$OUT/run" 2>&1; ran=$?; }
  case $want in
    error) [ $built != 0 ] && grep -qF "$text" "$OUT/build" ;;
    stops) [ $built = 0 ] && [ $ran != 0 ] && grep -qF "$text" "$OUT/run" ;;
    *) [ $built = 0 ] && [ $ran = 0 ] ;;
  esac && echo "ok    $f" || { echo "FAIL  $f"; bad=1; }
done
rm -rf "$OUT"
exit $bad
