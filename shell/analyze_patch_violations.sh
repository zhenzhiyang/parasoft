#!/bin/bash
# Analyze patch violations - filter violations on modified lines only
# Usage: ./analyze_patch_violations.sh <change-number> <patchset> <module>

# Load configuration
SCRIPT_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" && pwd )"
CONFIG_FILE="${SCRIPT_DIR}/config.env"

if [ ! -f "$CONFIG_FILE" ]; then
    echo "ERROR: Config file not found: $CONFIG_FILE" >&2
    exit 1
fi

source "$CONFIG_FILE"

# Parse arguments
if [ $# -lt 3 ]; then
    echo "Usage: $0 <change-number> <patchset> <module>" >&2
    exit 1
fi

CHANGE_NUMBER=$1
PATCHSET=$2
MODULE=$3

# Validate module
if [ "$MODULE" != "hee" ] && [ "$MODULE" != "tee" ] && [ "$MODULE" != "vmm" ]; then
    echo "ERROR: module must be 'hee', 'tee', or 'vmm'" >&2
    exit 1
fi

# Determine project configuration based on module
if [ "${MODULE}" = "hee" ] || [ "${MODULE}" = "tee" ]; then
    PROJECT_ROOT="${NEBULA_ROOT}/zircon"
    GERRIT_PROJECT_USE="${GERRIT_PROJECT_ZIRCON}"
    GERRIT_HOST_USE="${GERRIT_HOST}"
    GERRIT_PORT_USE="${GERRIT_PORT}"
    PROJECT_NAME="nebula_${MODULE}"
    PATH_PREFIX="zircon"
else
    # VMM - determine platform based on GERRIT_PROJECT
    PROJECT_ROOT="${VMM_ROOT}"
    if [[ "${GERRIT_PROJECT}" =~ yocto/src/hypervisor/grt ]]; then
        # 78 platform
        GERRIT_HOST_USE="${GERRIT_HOST_GRT}"
        GERRIT_PORT_USE="${GERRIT_PORT_GRT}"
        GERRIT_PROJECT_USE="${GERRIT_PROJECT_GRT}"
    else
        # 76 platform (default)
        GERRIT_HOST_USE="${GERRIT_HOST_VMM}"
        GERRIT_PORT_USE="${GERRIT_PORT_VMM}"
        GERRIT_PROJECT_USE="${GERRIT_PROJECT_VMM}"
    fi
    PROJECT_NAME="vmm"
    PATH_PREFIX="grt/thyp-sdk/vmm"
fi

# Report paths
REPORT_DIR="${PARASOFT_REPORT_DIR}/patch_${CHANGE_NUMBER}_${PATCHSET}"
REPORT_XML="${REPORT_DIR}/scan_report_${MODULE}.xml"

if [ ! -f "${REPORT_XML}" ]; then
    echo "ERROR: XML report not found: ${REPORT_XML}" >&2
    exit 1
fi

echo "Analyzing violations for patch ${CHANGE_NUMBER}/${PATCHSET} (${MODULE})" >&2

# Step 1: Get modified lines from git diff
cd "${PROJECT_ROOT}"

# Fetch patch from Gerrit
GERRIT_REF="refs/changes/${CHANGE_NUMBER:(-2)}/${CHANGE_NUMBER}/${PATCHSET}"
git fetch ssh://${GERRIT_USER}@${GERRIT_HOST_USE}:${GERRIT_PORT_USE}/${GERRIT_PROJECT_USE} "${GERRIT_REF}" 2>/dev/null

# Get diff without applying
DIFF_OUTPUT=$(git diff HEAD FETCH_HEAD)

# Parse diff to extract modified lines
# Format: file_path:line_number
declare -A MODIFIED_LINES

while IFS= read -r line; do
    if [[ "$line" =~ ^\+\+\+\ b/(.+)$ ]]; then
        # New file path
        CURRENT_FILE="${BASH_REMATCH[1]}"

        # For VMM, strip thyp-sdk/vmm/ prefix to match XML paths
        if [ "${MODULE}" = "vmm" ]; then
            CURRENT_FILE="${CURRENT_FILE#thyp-sdk/vmm/}"
        fi
    elif [[ "$line" =~ ^@@\ -[0-9]+(,[0-9]+)?\ \+([0-9]+)(,[0-9]+)?\ @@.*$ ]]; then
        # Diff hunk header: @@ -old_start,old_count +new_start,new_count @@
        NEW_START="${BASH_REMATCH[2]}"
        NEW_COUNT="${BASH_REMATCH[3]}"
        NEW_COUNT="${NEW_COUNT#,}"  # Remove leading comma
        [ -z "$NEW_COUNT" ] && NEW_COUNT=1
        CURRENT_LINE=$NEW_START
    elif [[ "$line" =~ ^\+(.*)$ ]] && [[ ! "$line" =~ ^\+\+\+  ]]; then
        # This is an added line (starts with +, but not +++)
        if [ -n "$CURRENT_FILE" ]; then
            MODIFIED_LINES["${CURRENT_FILE}:${CURRENT_LINE}"]=1
        fi
        ((CURRENT_LINE++))
    elif [[ "$line" =~ ^\ (.*)$ ]]; then
        # Context line (unchanged)
        ((CURRENT_LINE++))
    fi
done <<< "$DIFF_OUTPUT"

echo "Modified lines extracted: ${#MODIFIED_LINES[@]}" >&2

# Step 2: Parse XML report and filter violations
NEW_VIOLATIONS=0
VIOLATION_DETAILS=""

# Extract violations from XML
VIOLATIONS=$(grep "<StdViol" "${REPORT_XML}" || true)

while IFS= read -r violation; do
    [ -z "$violation" ] && continue
    # Extract line number
    if [[ "$violation" =~ ln=\"([0-9]+)\" ]]; then
        LINE_NUM="${BASH_REMATCH[1]}"
    else
        continue
    fi

    # Extract file path (convert from project path to relative path)
    if [ "${MODULE}" = "vmm" ]; then
        # VMM path pattern: locFile="/vmm/grt/thyp-sdk/vmm/..."
        if [[ "$violation" =~ locFile=\"/${PROJECT_NAME}/${PATH_PREFIX}/([^\"]+)\" ]]; then
            FILE_PATH="${BASH_REMATCH[1]}"
        else
            continue
        fi
    else
        # Nebula path pattern: locFile="/nebula_hee/zircon/..." or "/nebula_tee/zircon/..."
        if [[ "$violation" =~ locFile=\"/${PROJECT_NAME}/${PATH_PREFIX}/([^\"]+)\" ]]; then
            FILE_PATH="${BASH_REMATCH[1]}"
        else
            continue
        fi
    fi

    # Check if this line was modified
    KEY="${FILE_PATH}:${LINE_NUM}"
    if [ "${MODIFIED_LINES[$KEY]}" = "1" ]; then
        # This is a new violation on a modified line
        ((NEW_VIOLATIONS++))

        # Extract rule and message
        if [[ "$violation" =~ rule=\"([^\"]+)\" ]]; then
            RULE="${BASH_REMATCH[1]}"
        fi
        if [[ "$violation" =~ msg=\"([^\"]+)\" ]]; then
            MSG="${BASH_REMATCH[1]}"
        fi

        VIOLATION_DETAILS="${VIOLATION_DETAILS}  Line ${LINE_NUM}: [${RULE}] ${MSG}\n"
    fi
done <<< "$VIOLATIONS"

# Step 3: Output results
echo "" >&2
echo "========================================" >&2
echo "Violation Analysis Results" >&2
echo "========================================" >&2
echo "Patch: ${CHANGE_NUMBER}/${PATCHSET}" >&2
echo "Module: ${MODULE}" >&2
echo "Modified lines: ${#MODIFIED_LINES[@]}" >&2
echo "New violations: ${NEW_VIOLATIONS}" >&2

if [ ${NEW_VIOLATIONS} -gt 0 ]; then
    echo "" >&2
    echo "Violation details:" >&2
    echo -e "${VIOLATION_DETAILS}" >&2
fi

# Output violation count to stdout (for Jenkins to capture)
echo ${NEW_VIOLATIONS}
