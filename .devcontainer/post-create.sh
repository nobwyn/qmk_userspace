#!/usr/bin/env bash
# Runs once after the container is created. Safe to re-run.
set -euo pipefail

WS="${QMK_USERSPACE:-$PWD}"
: "${QMK_HOME:?QMK_HOME must be set}"
REPO="${QMK_FIRMWARE_REPO:-https://github.com/qmk/qmk_firmware.git}"
BRANCH="${QMK_FIRMWARE_BRANCH:-master}"

echo "==> QMK_HOME=$QMK_HOME"
echo "==> QMK_USERSPACE=$WS"

# Volumes can come up root-owned on some Docker setups; make sure we own the mount points.
for d in "$QMK_HOME" "${KEYCHRON_QMK_HOME:-$HOME/keychron_qmk}" "${CLAUDE_CONFIG_DIR:-$HOME/.claude}"; do
  [ -d "$d" ] || mkdir -p "$d"
  if [ "$(stat -c %u "$d")" != "$(id -u)" ]; then
    sudo chown "$(id -u):$(id -g)" "$d"
  fi
done

# Bind mounts can be owned by a different uid than ours; tell git that's fine.
git config --global --get-all safe.directory | grep -qx '\*' \
  || git config --global --add safe.directory '*'

# Get qmk_firmware (skipped when the workspace itself is a qmk_firmware fork).
if [ ! -f "$QMK_HOME/quantum/quantum.h" ]; then
  echo "==> Cloning $REPO ($BRANCH) into $QMK_HOME"
  git clone --branch "$BRANCH" --depth 1 "$REPO" "$QMK_HOME"
else
  echo "==> qmk_firmware already present, skipping clone"
fi

echo "==> Updating submodules (ChibiOS, LUFA, ...)"
( cd "$QMK_HOME" && qmk git-submodule )

# Keychron's QMK fork, needed only for the V1 8K. The rest works without it, so don't fail here.
if [ -f "$WS/keychron_fork/build.sh" ]; then
  echo "==> Keychron QMK fork"
  bash "$WS/keychron_fork/build.sh" --setup \
    || echo "!!  Could not download Keychron's fork. keychron_fork/build.sh will try again."
fi

# Mirror the env vars into qmk's own config, so plain `qmk` works even in shells
# that didn't get the container env (e.g. `docker exec`).
qmk config user.qmk_home="$QMK_HOME" >/dev/null
if [ "$WS" != "$QMK_HOME" ]; then
  qmk config user.overlay_dir="$WS" >/dev/null
  if [ ! -f "$WS/qmk.json" ]; then
    echo "!!  No qmk.json in $WS. This doesn't look like a QMK userspace."
    echo "!!  Fork https://github.com/qmk/qmk_userspace and copy .devcontainer/ into it,"
    echo "!!  or see the note at the top of devcontainer.json for a qmk_firmware fork."
  fi
fi

echo "==> qmk doctor"
qmk doctor -n || true   # udev warnings are expected inside a container

cat <<'EOF'

QMK dev container ready.
  Build:        qmk compile -kb <keyboard> -km <keymap>
  Build all:    qmk userspace-compile
  Keychron V1:  keychron_fork/build.sh
  Claude Code:  run `claude` in this terminal (first run asks you to sign in)
EOF
