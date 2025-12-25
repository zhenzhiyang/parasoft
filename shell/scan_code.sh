#!/bin/bash
# Scan specific path in Nebula project
# Usage: ./scan_nebula.sh <path> <module>
# Example: ./scan_nebula.sh kernel/vm hee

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
if [ $# -lt 1 ]; then
    echo "Usage: $0 <module> [path]"
    echo "Example: $0 hee kernel/vm    # Scan specific path"
    echo "Example: $0 hee              # Scan entire zircon"
    echo "Example: $0 vmm              # Scan entire vmm"
    exit 1
fi

MODULE=$1
SCAN_PATH=${2:-""}

# Validate module
if [ "$MODULE" != "hee" ] && [ "$MODULE" != "tee" ] && [ "$MODULE" != "vmm" ]; then
    echo "ERROR: module must be 'hee', 'tee', or 'vmm'"
    exit 1
fi

# Get module configuration
if [ "${MODULE}" = "hee" ]; then
    BDF="${NEBULA_HEE_BDF}"
    SETTINGS="${NEBULA_HEE_SETTINGS}"
    CONFIG="${DEFAULT_CONFIG}"
    PROJECT_NAME="nebula_hee"
    if [ -z "${SCAN_PATH}" ]; then
        RESOURCE="/${PROJECT_NAME}/zircon"
    else
        RESOURCE="/${PROJECT_NAME}/zircon/${SCAN_PATH}"
    fi
elif [ "${MODULE}" = "tee" ]; then
    BDF="${NEBULA_TEE_BDF}"
    SETTINGS="${NEBULA_TEE_SETTINGS}"
    CONFIG="${DEFAULT_CONFIG}"
    PROJECT_NAME="nebula_tee"
    if [ -z "${SCAN_PATH}" ]; then
        RESOURCE="/${PROJECT_NAME}/zircon"
    else
        RESOURCE="/${PROJECT_NAME}/zircon/${SCAN_PATH}"
    fi
else
    BDF="${VMM_BDF}"
    SETTINGS="${VMM_SETTINGS}"
    CONFIG="${VMM_CONFIG}"
    PROJECT_NAME="vmm"
    if [ -z "${SCAN_PATH}" ]; then
        RESOURCE="/${PROJECT_NAME}"
    else
        RESOURCE="/${PROJECT_NAME}/${SCAN_PATH}"
    fi
fi

# Setup report
TIMESTAMP=$(date '+%Y%m%d_%H%M%S')
REPORT_FILE="${PARASOFT_REPORT_DIR}/scan_${MODULE}_$(echo ${SCAN_PATH} | tr '/' '_')_${TIMESTAMP}.html"

# Verify BDF exists
if [ ! -f "${BDF}" ]; then
    echo "ERROR: BDF not found: ${BDF}"
    exit 1
fi

echo "Scanning: ${SCAN_PATH} (${MODULE})"
echo "Resource: ${RESOURCE}"
echo "BDF: ${BDF}"
echo "Report: ${REPORT_FILE}"
echo ""

# Run scan
${CPPTEST_HOME}/cpptestcli \
  -data "${PARASOFT_WORKSPACE}" \
  -resource "${RESOURCE}" \
  -settings "${SETTINGS}" \
  -bdf "${BDF}" \
  -config "${CONFIG}" \
  -report "${REPORT_FILE}"

SCAN_RESULT=$?

echo ""
if [ $SCAN_RESULT -eq 0 ]; then
    echo "Scan completed successfully!"
else
    echo "Scan completed with errors (exit code: $SCAN_RESULT)"
fi
echo "Report: ${REPORT_FILE}"

exit $SCAN_RESULT
