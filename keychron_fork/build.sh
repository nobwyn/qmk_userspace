#!/usr/bin/env bash
# Builds the Keychron V1 8K ISO (knob) firmware.
#
# This keyboard (AT32F405) is only supported by Keychron's QMK fork, and the fork has no ISO variant.
# The fork is not part of this repo: it is downloaded to $KEYCHRON_QMK_HOME, separate from $QMK_HOME,
# and the ISO definition from keychron_fork/keyboards/ is copied into it. The .bin ends up in the root
# of this repo.
#
# Usage: keychron_fork/build.sh [keymap]     build (default keymap: nw2)
#        keychron_fork/build.sh --setup      only download the fork (run by .devcontainer/post-create.sh)
#
# To update the fork: set `commit` below to a newer commit of the 2025q3 branch and build again.
set -euo pipefail

commit=57e682caa0a821e6de1b589e6f983f266151ab02 # branch 2025q3, 2026-10-30
url=https://github.com/Keychron/qmk_firmware.git
keyboard=keychron/v1_8k/iso_encoder

repo="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
fork="${KEYCHRON_QMK_HOME:-$HOME/keychron_qmk}"

setup() {
    if [ ! -d "$fork/.git" ]; then
        echo "==> Downloading Keychron's QMK fork into $fork"
        git init -q "$fork"
        git -C "$fork" remote add origin "$url"
    fi
    if [ "$(git -C "$fork" rev-parse -q --verify HEAD || true)" != "$commit" ]; then
        # Remove our copied definition first, in case the new commit brings its own.
        rm -rf "${fork:?}/keyboards/$keyboard"
        git -C "$fork" fetch --depth 1 origin "$commit"
        git -C "$fork" checkout -q --detach "$commit"
    fi
    git -C "$fork" submodule update --init --depth 1 \
        lib/chibios lib/chibios-contrib lib/lufa lib/printf lib/vusb
}

setup
if [ "${1:-}" = "--setup" ]; then
    exit 0
fi
keymap="${1:-nw2}"

if git -C "$fork" cat-file -e "$commit:keyboards/$keyboard" 2>/dev/null; then
    echo "!!  Keychron's fork now has its own $keyboard. Remove the copy in keychron_fork/keyboards/" >&2
    echo "!!  and the lines in this script that install it, then build again." >&2
    exit 1
fi
mkdir -p "$fork/keyboards/$keyboard"
cp "$repo/keychron_fork/keyboards/$keyboard"/* "$fork/keyboards/$keyboard/"

QMK_HOME="$fork" QMK_USERSPACE="$repo" make -C "$fork" -j"$(nproc)" "$keyboard:$keymap" SKIP_GIT=yes
