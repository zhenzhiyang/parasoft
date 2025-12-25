#!/bin/bash
# Apply patch and scan modified files
# Usage: ./scan_patch.sh <change-number> <patchset> <module>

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
if [ $# -lt 3 ]; then
    echo "Usage: $0 <change-number> <patchset> <module>"
    exit 1
fi

CHANGE_NUMBER=$1
PATCHSET=$2
MODULE=$3

# Validate module
if [ "$MODULE" != "hee" ] && [ "$MODULE" != "tee" ] && [ "$MODULE" != "vmm" ]; then
    echo "ERROR: module must be 'hee', 'tee', or 'vmm'"
    exit 1
fi

# Get BDF path from config
if [ "${MODULE}" = "hee" ]; then
    BASELINE_BDF="${NEBULA_HEE_BDF}"
    SETTINGS="${NEBULA_HEE_SETTINGS}"
    CONFIG="${DEFAULT_CONFIG}"
    PROJECT_ROOT="${NEBULA_ROOT}/zircon"
    GERRIT_PROJECT="${GERRIT_PROJECT_ZIRCON}"
    GERRIT_HOST_USE="${GERRIT_HOST}"
    GERRIT_PORT_USE="${GERRIT_PORT}"
    GIT_REMOTE="origin"
    BASE_BRANCH="master"
    RESOURCE_PREFIX="/nebula_hee/zircon"
elif [ "${MODULE}" = "tee" ]; then
    BASELINE_BDF="${NEBULA_TEE_BDF}"
    SETTINGS="${NEBULA_TEE_SETTINGS}"
    CONFIG="${DEFAULT_CONFIG}"
    PROJECT_ROOT="${NEBULA_ROOT}/zircon"
    GERRIT_PROJECT="${GERRIT_PROJECT_ZIRCON}"
    GERRIT_HOST_USE="${GERRIT_HOST}"
    GERRIT_PORT_USE="${GERRIT_PORT}"
    GIT_REMOTE="origin"
    BASE_BRANCH="master"
    RESOURCE_PREFIX="/nebula_tee/zircon"
else
    BASELINE_BDF="${VMM_BDF}"
    SETTINGS="${VMM_SETTINGS}"
    CONFIG="${VMM_CONFIG}"
    PROJECT_ROOT="${VMM_ROOT}"
    GERRIT_PROJECT="${GERRIT_PROJECT_VMM}"
    GERRIT_HOST_USE="${GERRIT_HOST_VMM}"
    GERRIT_PORT_USE="${GERRIT_PORT_VMM}"
    GIT_REMOTE="grt-mt8676"
    BASE_BRANCH="master"
    RESOURCE_PREFIX="${VMM_RESOURCE}"
fi

# Verify BDF exists
if [ ! -f "${BASELINE_BDF}" ]; then
    echo "ERROR: BDF not found: ${BASELINE_BDF}"
    exit 1
fi

# Setup report directory
REPORT_DIR="${PARASOFT_REPORT_DIR}/patch_${CHANGE_NUMBER}_${PATCHSET}"
mkdir -p "${REPORT_DIR}"
REPORT_HTML="${REPORT_DIR}/scan_report_${MODULE}.html"

echo "Scanning patch ${CHANGE_NUMBER}/${PATCHSET} (${MODULE})"

# Apply patch
cd "${PROJECT_ROOT}"

# Get current branch
CURRENT_BRANCH=$(git rev-parse --abbrev-ref HEAD 2>/dev/null)
if [ "${CURRENT_BRANCH}" = "HEAD" ]; then
    echo "ERROR: Not on a branch (detached HEAD). Please checkout a branch first."
    exit 1
fi

echo "Current branch: ${CURRENT_BRANCH}"

# Fetch patch info
GERRIT_REF="refs/changes/${CHANGE_NUMBER:(-2)}/${CHANGE_NUMBER}/${PATCHSET}"
echo "Fetching patch ${CHANGE_NUMBER}/${PATCHSET}..."
git fetch ssh://${GERRIT_USER}@${GERRIT_HOST_USE}:${GERRIT_PORT_USE}/${GERRIT_PROJECT} "${GERRIT_REF}"

# Save patch commit ID
PATCH_COMMIT=$(git rev-parse FETCH_HEAD)
echo "Patch commit: ${PATCH_COMMIT}"

# Sync with remote current branch and clean
echo "Syncing with ${GIT_REMOTE}/${CURRENT_BRANCH}..."
git fetch ${GIT_REMOTE}
git reset --hard ${GIT_REMOTE}/${CURRENT_BRANCH}
git clean -fd

# Apply patch
echo "Applying patch..."
git cherry-pick ${PATCH_COMMIT}

if [ $? -ne 0 ]; then
    echo "ERROR: Failed to apply patch"
    git cherry-pick --abort
    git reset --hard ${GIT_REMOTE}/${CURRENT_BRANCH}
    git clean -fd
    exit 1
fi

# Get modified files
if [ "${MODULE}" = "vmm" ]; then
    # For VMM, git root is /home/nebula/grt, need to strip thyp-sdk/vmm/ prefix
    MODIFIED_FILES=$(git diff --name-only HEAD^..HEAD | grep -E '\.(c|cpp|cc|cxx|h|hpp)$' | sed 's|^thyp-sdk/vmm/||' || true)
else
    MODIFIED_FILES=$(git diff --name-only HEAD^..HEAD | grep -E '\.(c|cpp|cc|cxx|h|hpp)$' || true)
fi

if [ -z "${MODIFIED_FILES}" ]; then
    echo "ERROR: No C/C++ files modified"
    git reset --hard ${GIT_REMOTE}/${CURRENT_BRANCH}
    git clean -fd
    exit 1
fi

echo "Modified files:"
echo "${MODIFIED_FILES}" | sed 's/^/  /'

# Build resource parameters
RESOURCE_PARAMS=""
for file in ${MODIFIED_FILES}; do
    RESOURCE_PARAMS="${RESOURCE_PARAMS} -resource \"${RESOURCE_PREFIX}/${file}\""
done

# Run scan
echo "Running Parasoft scan..."
eval ${CPPTEST_HOME}/cpptestcli \
  -data \"${PARASOFT_WORKSPACE}\" \
  -bdf \"${BASELINE_BDF}\" \
  ${RESOURCE_PARAMS} \
  -settings \"${SETTINGS}\" \
  -config \"${CONFIG}\" \
  -report \"${REPORT_HTML}\"

SCAN_RESULT=$?

# Clean up - restore to remote branch
cd "${PROJECT_ROOT}"
git reset --hard ${GIT_REMOTE}/${CURRENT_BRANCH}
git clean -fd

# Output result
if [ $SCAN_RESULT -eq 0 ]; then
    echo "PASS: Scan completed successfully"
    RESULT_TEXT="PASS"
else
    echo "FAIL: Scan found issues"
    RESULT_TEXT="FAIL"
fi

echo "Report: ${REPORT_HTML}"

# Save result
cat > "${REPORT_DIR}/scan_result.txt" <<EOF
CHANGE_NUMBER=${CHANGE_NUMBER}
PATCHSET=${PATCHSET}
MODULE=${MODULE}
RESULT=${RESULT_TEXT}
EXIT_CODE=${SCAN_RESULT}
REPORT=${REPORT_HTML}
SCAN_TIME=$(date '+%Y-%m-%d %H:%M:%S')
EOF

exit $SCAN_RESULT
