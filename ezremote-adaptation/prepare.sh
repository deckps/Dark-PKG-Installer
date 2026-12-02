#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
DEST="${1:-$ROOT/ezremote-build}"
git clone --no-checkout https://github.com/cy33hc/ps4-ezremote-client.git "$DEST"
git -C "$DEST" checkout 6e1b447ada495939c1e32891cfacb45ede65b802
git -C "$DEST" config submodule.ps4-ezremote-server.url https://github.com/cy33hc/ps4-ezremote-server.git
git -C "$DEST" submodule update --init --recursive
cp "$ROOT/ezremote-adaptation/source/gui.cpp" "$DEST/source/gui.cpp"
cp "$ROOT/icon0.png" "$DEST/data/sce_sys/icon0.png"
# Keep the upstream title ID and internal paths for daemon compatibility.
# This experimental package replaces ezRemote Client, not TurboDL.
sed -i 's/"RMTC00001" "ezRemote Client"/"RMTC00001" "Dark PKG Installer"/' "$DEST/CMakeLists.txt"
# Keep native UI enabled so the minimal screen is visible.
sed -i 's/headless_mode = headless_enabled;/headless_mode = false; \/\/ Dark adaptation 2026-12-02/' "$DEST/source/main.cpp"
echo "Source integration ready. Build with upstream build_pkg.sh after installing SDK and dependencies."
