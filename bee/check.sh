#!/bin/sh
# The project's quick check of ONE unit, for who writes it: the judge's own scripts and drivers, on cases drawn now.
#   sh bee/check.sh <unit>          INSIDE THE SANDBOX ONLY (bee/README.md says how): this builds and runs project code
# It builds the reference, then the unit's driver three times (three nonces); for each build it draws the manifest's
# count of cases anew and compares the unit's answers with the original's, file against file.
# What the judge does that this does not: it draws its own cases when it judges; it runs each build twice, on the
# cases in two orders of its own; it bounds each build and each run in time and memory (bee/reference/project.json);
# it builds with rustc 1.75, edition 2021 (use nothing newer: this check says which rustc it used).
set -eu
unit="${1:?usage: sh bee/check.sh <unit>   (validate, decode, decode_all)}"
[ -f "port/src/$unit.rs" ] || { echo "check: no unit port/src/$unit.rs" >&2; exit 2; }
for tool in cc rustc ld.lld; do
    command -v "$tool" >/dev/null || { echo "check: no $tool inside this sandbox: use the sandbox's image (bee/README.md)" >&2; exit 3; }
done
count=$(awk -v unit="\"$unit\":" '$1 == unit { found = 1 } found && $1 == "\"cases\":" { gsub(/[^0-9]/, "", $2); print $2; exit }' bee/reference/project.json)
[ -n "$count" ] || { echo "check: the manifest names no unit $unit" >&2; exit 2; }
work=$(mktemp -d)
mkdir "$work/reference"
BEE_SRC="$PWD" BEE_OUT="$work/reference" sh bee/reference/build-reference
for build in 1 2 3; do
    seed=$(od -An -N32 -tx1 /dev/urandom | tr -d ' \n')
    printf '%s\n' "$seed" | "$work/reference/generate" "$unit" "$count" "$work/cases$build"
    "$work/reference/reference" "$unit" "$work/cases$build" "$work/expected$build"
    mkdir "$work/unit$build"
    od -An -N32 -tx1 /dev/urandom | tr -d ' \n' | BEE_SRC="$PWD" BEE_OUT="$work/unit$build" sh bee/reference/build-unit "$unit"
    "$work/unit$build/driver" "$work/cases$build" "$work/answers$build" || { echo "check: the driver of $unit failed (build $build, seed $seed)" >&2; exit 1; }
    cmp "$work/expected$build" "$work/answers$build" || { echo "check: $unit does not answer as the original (build $build, seed $seed)" >&2; exit 1; }
done
echo "check: $unit answers as the original on $count cases, drawn anew for each of three builds ($(rustc --version | cut -d' ' -f1-2); the judge: rustc 1.75)"
