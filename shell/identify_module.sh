#!/bin/bash
# Scan Gerrit patch with automatic module detection
# Usage: ./scan_patch.sh <change-number> <patchset>

set -e

# Load configuration
SCRIPT_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" && pwd )"
CONFIG_FILE="${SCRIPT_DIR}/config.env"

if [ ! -f "$CONFIG_FILE" ]; then
    echo "ERROR: Config file not found: $CONFIG_FILE"
    exit 1
fi

source "$CONFIG_FILE"

# Parse arguments
if [ $# -lt 2 ]; then
    echo "Usage: $0 <change-number> <patchset>"
    exit 1
fi

CHANGE_NUMBER=$1
PATCHSET=$2

echo "Scanning patch ${CHANGE_NUMBER}/${PATCHSET}" >&2

# Determine which Gerrit to use based on GERRIT_PROJECT
GERRIT_HOST_USE=""
GERRIT_PORT_USE=""
GERRIT_PROJECT_USE=""

if [[ "${GERRIT_PROJECT}" =~ yocto/src/hypervisor/grt ]]; then
    # 78 platform (Port 29420)
    GERRIT_HOST_USE="${GERRIT_HOST_GRT}"
    GERRIT_PORT_USE="${GERRIT_PORT_GRT}"
    GERRIT_PROJECT_USE="${GERRIT_PROJECT_GRT}"
    echo "Using 78 platform Gerrit: ${GERRIT_HOST_USE}:${GERRIT_PORT_USE}" >&2
elif [[ "${GERRIT_PROJECT}" =~ ^grt$ ]] || [[ "${GERRIT_PROJECT}" =~ vmm ]] || [[ "${GERRIT_PROJECT}" =~ thyp ]]; then
    # 76 platform (Port 29419)
    GERRIT_HOST_USE="${GERRIT_HOST_VMM}"
    GERRIT_PORT_USE="${GERRIT_PORT_VMM}"
    GERRIT_PROJECT_USE="${GERRIT_PROJECT_VMM}"
    echo "Using 76 platform Gerrit: ${GERRIT_HOST_USE}:${GERRIT_PORT_USE}" >&2
elif [[ "${GERRIT_PROJECT}" =~ zircon ]] || [[ "${GERRIT_PROJECT}" =~ nebula ]]; then
    # Nebula platform
    GERRIT_HOST_USE="${GERRIT_HOST}"
    GERRIT_PORT_USE="${GERRIT_PORT}"
    GERRIT_PROJECT_USE="${GERRIT_PROJECT_ZIRCON}"
    echo "Using Nebula Gerrit: ${GERRIT_HOST_USE}:${GERRIT_PORT_USE}" >&2
else
    # Default to Nebula
    GERRIT_HOST_USE="${GERRIT_HOST}"
    GERRIT_PORT_USE="${GERRIT_PORT}"
    GERRIT_PROJECT_USE="${GERRIT_PROJECT_ZIRCON}"
    echo "WARNING: Unknown project '${GERRIT_PROJECT}', using Nebula Gerrit" >&2
fi

# Get changed files from Gerrit
CHANGED_FILES=$(ssh -p ${GERRIT_PORT_USE} ${GERRIT_USER}@${GERRIT_HOST_USE} \
    gerrit query --format=JSON --files \
    change:${CHANGE_NUMBER} \
    --current-patch-set | \
    jq -r '.currentPatchSet.files[]? | select(.file != "/COMMIT_MSG") | .file')

if [ -z "$CHANGED_FILES" ]; then
    echo "ERROR: No changed files found" >&2
    exit 1
fi

echo "Changed files:" >&2
echo "$CHANGED_FILES" | sed 's/^/  /' >&2

# Module detection
SCAN_HEE=0
SCAN_TEE=0
SCAN_VMM=0

while IFS= read -r file; do
    [ -z "$file" ] && continue

    # VMM project
    if [[ "$file" =~ ^vmm/ ]] || [[ "$file" =~ thyp-sdk/vmm/ ]]; then
        SCAN_VMM=1
        continue
    fi

    # HEE exclusive
    if [[ "$file" =~ kernel/project/venus-hee\.mk ]] || \
       [[ "$file" =~ kernel/project/virtual/venus/hee\.mk ]] || \
       [[ "$file" =~ /cpufreq/ ]] || \
       [[ "$file" =~ /watchdog/ ]] || \
       [[ "$file" =~ /virtgpu/ ]] || \
       [[ "$file" =~ /thyper/ ]]; then
        SCAN_HEE=1
        continue
    fi

    # TEE exclusive
    if [[ "$file" =~ kernel/project/venus-tee\.mk ]] || \
       [[ "$file" =~ kernel/project/virtual/venus/tee\.mk ]] || \
       [[ "$file" =~ /bus/platform/ ]] || \
       [[ "$file" =~ /optee/ ]]; then
        SCAN_TEE=1
        continue
    fi

    # Shared paths (scan HEE only, based on testing)
    if [[ "$file" =~ ^zircon/trusty/ ]] || \
       [[ "$file" =~ ^zircon/kernel/lib/ ]] || \
       [[ "$file" =~ ^zircon/kernel/object/ ]] || \
       [[ "$file" =~ ^zircon/kernel/syscalls/ ]] || \
       [[ "$file" =~ ^zircon/system/core/ ]] || \
       [[ "$file" =~ ^zircon/system/ulib/ ]] || \
       [[ "$file" =~ ^zircon/system/uapp/ ]] || \
       [[ "$file" =~ ^zircon/third_party/ulib/ ]] || \
       [[ "$file" =~ ^zircon/kernel/arch/ ]] || \
       [[ "$file" =~ ^zircon/kernel/dev/ ]] || \
       [[ "$file" =~ ^zircon/kernel/vm/ ]] || \
       [[ "$file" =~ ^zircon/kernel/top/ ]] || \
       [[ "$file" =~ ^zircon/kernel/platform/ ]] || \
       [[ "$file" =~ ^zircon/kernel/target/ ]]; then
        SCAN_HEE=1
        continue
    fi

    # Default: other zircon paths scan HEE only
    if [[ "$file" =~ ^zircon/ ]]; then
        SCAN_HEE=1
    fi

done <<< "$CHANGED_FILES"

# Build module list
MODULES=""
[ $SCAN_HEE -eq 1 ] && MODULES="$MODULES hee"
[ $SCAN_TEE -eq 1 ] && MODULES="$MODULES tee"
[ $SCAN_VMM -eq 1 ] && MODULES="$MODULES vmm"

# Default to HEE if no modules detected (only for Nebula projects)
if [ -z "$MODULES" ]; then
    if [[ "${GERRIT_PROJECT}" =~ zircon ]] || [[ "${GERRIT_PROJECT}" =~ nebula ]] || [ -z "${GERRIT_PROJECT}" ]; then
        MODULES="hee"
    fi
fi

# Output modules for Jenkins to use
echo "$MODULES"
