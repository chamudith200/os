#!/usr/bin/env zsh
set -euo pipefail

repo_root="${0:A:h}"
cd "$repo_root"

files=(
  "src/kernel/kernel.c"
  "include/types.h"
)

exec vi "${files[@]}"
