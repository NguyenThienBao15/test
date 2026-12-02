#!/bin/sh
# Bien dich tung test va chuong trinh chinh voi AddressSanitizer + UBSan (gom ca LeakSanitizer), chay roi ghi log.
# Chay tu thu muc goc project:  sh scripts/asan.sh   (hoac: make asan)
CXX=${CXX:-g++}
FLAGS="-std=c++17 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined -fno-omit-frame-pointer -I src"
SRC=$(ls src/*.cpp | grep -v 'src/main.cpp')
LOG=docs/kiem-tra-ro-ri.txt
TMP=${TMPDIR:-/tmp}/library_asan
mkdir -p "$TMP" docs
{
  echo "Kiem tra ro ri bo nho: $CXX $FLAGS"
  echo "Ngay: $(date '+%d/%m/%Y')"
  echo
} > "$LOG"
fail=0
run() {   # run <ten> <lenh...>
  name=$1; shift
  if "$@" > "$TMP/out.txt" 2> "$TMP/err.txt"; then
    echo "[PASS] $name" >> "$LOG"
  else
    echo "[FAIL] $name" >> "$LOG"; cat "$TMP/err.txt" >> "$LOG"; fail=1
  fi
  if grep -q "Sanitizer\|runtime error" "$TMP/err.txt"; then echo "  (co canh bao sanitizer)" >> "$LOG"; cat "$TMP/err.txt" >> "$LOG"; fail=1; fi
}
for f in tests/test_*.cpp tests/optional/test_*.cpp; do
  n=$(basename "$f" .cpp)
  if $CXX $FLAGS $SRC "$f" -o "$TMP/$n" 2> "$TMP/build.txt"; then
    if [ -s "$TMP/build.txt" ]; then echo "[WARN build] $n" >> "$LOG"; cat "$TMP/build.txt" >> "$LOG"; fail=1; fi
    run "$n" "$TMP/$n"
  else
    echo "[FAIL build] $n" >> "$LOG"; cat "$TMP/build.txt" >> "$LOG"; fail=1
  fi
done
if $CXX $FLAGS $SRC src/main.cpp -o "$TMP/library_demo" 2> "$TMP/build.txt"; then
  run "library_demo data < demo/kich-ban-demo.txt" sh -c "\"$TMP/library_demo\" data < demo/kich-ban-demo.txt"
  run "library_demo data_corrupt (du lieu hong)" sh -c "printf '28/11/2026\n0\n' | \"$TMP/library_demo\" data_corrupt"
else
  echo "[FAIL build] library_demo" >> "$LOG"; cat "$TMP/build.txt" >> "$LOG"; fail=1
fi
echo >> "$LOG"
if [ $fail -eq 0 ]; then echo "KET QUA: khong phat hien ro ri bo nho hay hanh vi khong xac dinh." >> "$LOG"; else echo "KET QUA: CO LOI, xem chi tiet o tren." >> "$LOG"; fi
cat "$LOG"
exit $fail
