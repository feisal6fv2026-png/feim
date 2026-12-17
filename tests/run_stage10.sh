#!/usr/bin/env bash
set -u

CXX=${CXX:-g++}
STD="-std=c++17"
WARN="-Wall -Wextra -pedantic"
SRC="src/algorithms.cpp src/linked_list.cpp src/utils.cpp src/stack.cpp src/io.cpp"
TESTS="test_linked_list test_algorithms test_m1 test_m2 test_dataset test_formula test_stack_filehandling test_integration"
LOG="/tmp/k04_stage10_run.log"
: > "$LOG"

fail=0
step() {
  printf '%s\n' "$1" | tee -a "$LOG"
}
run() {
  "$@" >>"$LOG" 2>&1
  code=$?
  printf 'EXIT:%s\n' "$code" | tee -a "$LOG"
  if [ "$code" -ne 0 ]; then fail=1; fi
  return "$code"
}

step "== CLEAN BUILD C++17 -Wall -Wextra -pedantic =="
rm -f /tmp/k04_t10_* 2>/dev/null || true
run $CXX $STD $WARN tools/generate_data.cpp -o /tmp/k04_t10_generate
run $CXX $STD $WARN -I. src/main.cpp $SRC -o /tmp/k04_t10_app
for t in $TESTS; do
  run $CXX $STD $WARN -I. "tests/${t}.cpp" $SRC -o "/tmp/k04_t10_${t}"
done

step "== SOURCE API CHECK =="
if grep -REn --include='*.cpp' --include='*.h' 'std::(sort|find|list|stack)' src tests tools; then
  step "FORBIDDEN_API FOUND"
  fail=1
else
  step "EXIT:0 (tidak ada std::sort/std::find/std::list/std::stack)"
fi

step "== DATASET REPRODUCIBILITY =="
before=$(sha256sum data/dataset_synthetic.csv | cut -d' ' -f1)
run /tmp/k04_t10_generate
after=$(sha256sum data/dataset_synthetic.csv | cut -d' ' -f1)
if [ "$before" = "$after" ]; then
  step "EXIT:0 (sha256 sebelum=sesudah $after)"
else
  step "EXIT:1 (sha256 berubah: $before -> $after)"
  fail=1
fi

step "== FUNCTIONAL + REGRESSION TESTS =="
for t in $TESTS; do
  step "-- $t --"
  run "/tmp/k04_t10_${t}"
done

step "== SANITIZER BUILD ASan+UBSan =="
SAN="-fsanitize=address,undefined -fno-omit-frame-pointer -g"
run $CXX $STD $WARN $SAN -I. src/main.cpp $SRC -o /tmp/k04_t10_app_san
for t in $TESTS; do
  run $CXX $STD $WARN $SAN -I. "tests/${t}.cpp" $SRC -o "/tmp/k04_t10_${t}_san"
done

step "== SANITIZER RUN ASan+UBSan =="
export ASAN_OPTIONS=detect_leaks=1:halt_on_error=1
export UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1
for t in $TESTS; do
  step "-- san:$t --"
  run "/tmp/k04_t10_${t}_san"
done

step "== APP E2E NON-SANITIZED =="
printf '1\n\n6\n7\n8\n1\nK04-01\n9\n1\n9\n2\n10\n/tmp/k04_t10_saved.csv\n11\n/tmp/k04_t10_report.csv\n0\n' | run /tmp/k04_t10_app
if [ -s /tmp/k04_t10_saved.csv ] && [ -s /tmp/k04_t10_report.csv ]; then
  step "EXIT:0 (saved=$(wc -c < /tmp/k04_t10_saved.csv) bytes, report=$(wc -c < /tmp/k04_t10_report.csv) bytes)"
else
  step "EXIT:1 (file CSV/laporan kosong atau tidak ada)"
  fail=1
fi

step "== APP E2E SANITIZED =="
printf '1\n\n2\n3\nX9\nNama\n100\n80\n12\n200\n2\n6\n9\n1\n9\n2\n0\n' | run /tmp/k04_t10_app_san

step "== MENU INVALID/EOF =="
printf 'abc\n\n99\n2\n' | run /tmp/k04_t10_app
printf '1\n' | run /tmp/k04_t10_app

if [ "$fail" -eq 0 ]; then
  step "ALL STAGE 10 CHECKS PASSED"
  exit 0
fi
step "SOME STAGE 10 CHECKS FAILED"
exit 1
