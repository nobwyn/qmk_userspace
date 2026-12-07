# QMK build environment: official QMK CLI image (ARM, AVR and RISC-V toolchains included,
# amd64 + arm64, so it also runs natively on Apple Silicon).
FROM ghcr.io/qmk/qmk_cli:latest

ARG USERNAME=qmk
ARG USER_UID=1000
ARG USER_GID=1000

ENV DEBIAN_FRONTEND=noninteractive

# Small quality-of-life tools; clangd gives accurate IntelliSense once a
# compile_commands.json has been generated (see CLAUDE.md in the repo root).
# The base image ships a GitHub CLI apt source with a baked-in signing key. When that key
# is stale, *every* `apt-get update` fails (ours and the dev container features' too).
# gh is already installed, so drop the source. Retries cover flaky VM networking.
RUN grep -rl 'cli.github.com' /etc/apt/sources.list /etc/apt/sources.list.d/ 2>/dev/null | xargs -r rm -f \
    && echo 'Acquire::Retries "5";' > /etc/apt/apt.conf.d/80-retries \
    && apt-get update \
    && apt-get install -y --no-install-recommends \
        sudo git ca-certificates curl less nano vim bash-completion jq ripgrep clangd \
    && rm -rf /var/lib/apt/lists/*

# Non-root user. Claude Code refuses --dangerously-skip-permissions as root, and files you
# create in the bind-mounted workspace end up owned by your host user (uid 1000) instead of root.
RUN if ! getent group "${USER_GID}" >/dev/null; then groupadd --gid "${USER_GID}" "${USERNAME}"; fi \
    && useradd --uid "${USER_UID}" --gid "${USER_GID}" --create-home --shell /bin/bash "${USERNAME}" \
    && echo "${USERNAME} ALL=(root) NOPASSWD:ALL" > "/etc/sudoers.d/${USERNAME}" \
    && chmod 0440 "/etc/sudoers.d/${USERNAME}" \
    # Pre-create the volume mount points so fresh Docker volumes inherit this ownership.
    && mkdir -p "/home/${USERNAME}/.claude" "/home/${USERNAME}/qmk_firmware" \
    && chown -R "${USER_UID}:${USER_GID}" "/home/${USERNAME}"

ENV DEBIAN_FRONTEND=dialog