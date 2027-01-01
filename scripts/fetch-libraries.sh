#!/bin/sh
# Checks out the shared MetaBuilder libraries at the revisions in
# libraries.lock, as ./libraries/<name> (npm workspaces, see package.json).
set -eu
cd "$(dirname "$0")/.."
while read -r name revision; do
  dir="libraries/$name"
  rm -rf "$dir"
  git init --quiet "$dir"
  git -C "$dir" fetch --quiet --depth 1 "https://github.com/johndoe6345789/$name.git" "$revision"
  git -C "$dir" -c advice.detachedHead=false checkout --quiet FETCH_HEAD
done < libraries.lock
