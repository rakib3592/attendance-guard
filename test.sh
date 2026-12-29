#!/bin/sh
fail=0
check() {
    got=$(./attendance $1 2>&1 | tail -n 1)
    [ "$got" = "$2" ] || { echo "FAIL [$1]: $got"; fail=1; }
}
check "30 40"     "You can miss the next 0 class(es)."
check "40 40"     "You can miss the next 13 class(es)."
check "20 40"     "Attend the next 40 class(es) in a row."
check "39 40 100" "100% can no longer be reached."
check "5 4"       "usage: ./attendance ATTENDED TOTAL [TARGET%]"
check "abc 10"    "usage: ./attendance ATTENDED TOTAL [TARGET%]"
[ $fail = 0 ] && echo "All tests passed"
exit $fail
