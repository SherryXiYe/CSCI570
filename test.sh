#!/usr/bin/env bash
set -euo pipefail

cd -- "$(dirname -- "${BASH_SOURCE[0]}")"

# Refuse to overwrite or remove an existing directory.
if ! mkdir tmp; then
  echo "Error: tmp already exists or could not be created." >&2
  exit 1
fi
trap 'rm -rf -- tmp' EXIT
trap 'exit 130' INT
trap 'exit 143' TERM

g++ basic.cpp -o tmp/basic.out
g++ efficient.cpp -o tmp/efficient.out

shopt -s nullglob
inputs=(materials/Datapoints/*.txt)
if (( ${#inputs[@]} == 0 )); then
  echo "Error: no input files found in materials/Datapoints." >&2
  exit 1
fi

mkdir tmp/basic tmp/efficient
status=0
for input in "${inputs[@]}"; do
  name=${input##*/}
  if ! tmp/basic.out "$input" "tmp/basic/$name" ||
     ! tmp/efficient.out "$input" "tmp/efficient/$name"; then
    echo "FAIL $name: program execution failed" >&2
    status=1
    continue
  fi

  # Compare alignment scores (output line 1), not timings.
  mapfile -t basic_lines < "tmp/basic/$name"
  mapfile -t efficient_lines < "tmp/efficient/$name"
  if (( ${#basic_lines[@]} != 5 || ${#efficient_lines[@]} != 5 )); then
    echo "FAIL $name: expected five output lines" >&2
    status=1
    continue
  fi

  basic_score=${basic_lines[0]}
  efficient_score=${efficient_lines[0]}
  if [[ "$basic_score" == "$efficient_score" ]]; then
    echo "PASS $name: score $basic_score"
  else
    echo "FAIL $name: basic score $basic_score; efficient score $efficient_score"
    status=1
  fi
done

exit "$status"
