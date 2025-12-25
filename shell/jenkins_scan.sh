#!/bin/bash
# Jenkins script for Parasoft patch scanning
# Triggered by Gerrit Trigger plugin
# Required environment variables: GERRIT_CHANGE_NUMBER, GERRIT_PATCHSET_NUMBER

set -e

PARASOFT_SHELL_DIR="/home/nebula/Parasoft/shell"

# Validate required parameters
if [ -z "${GERRIT_CHANGE_NUMBER}" ] || [ -z "${GERRIT_PATCHSET_NUMBER}" ]; then
    echo "ERROR: Missing required environment variables"
    echo "  GERRIT_CHANGE_NUMBER: ${GERRIT_CHANGE_NUMBER}"
    echo "  GERRIT_PATCHSET_NUMBER: ${GERRIT_PATCHSET_NUMBER}"
    exit 1
fi

echo "Scanning patch ${GERRIT_CHANGE_NUMBER}/${GERRIT_PATCHSET_NUMBER}"
echo ""

# Load config
source ${PARASOFT_SHELL_DIR}/config.env

# Get patch branch and project from Gerrit
TARGET_BRANCH="${GERRIT_BRANCH:-release-spm.mt8676_2OS}"
GERRIT_PROJECT="${GERRIT_PROJECT:-}"

echo "Target branch: ${TARGET_BRANCH}"
echo "Gerrit project: ${GERRIT_PROJECT}"

# Prepare repository - checkout target branch for the affected project
echo "Preparing repository..."

# Determine repository path based on Gerrit project
REPO_PATH=""
REPO_NAME=""
GIT_REMOTE=""

case "${GERRIT_PROJECT}" in
    *zircon*|*nebula*)
        REPO_PATH="${NEBULA_ROOT}/zircon"
        REPO_NAME="Nebula"
        GIT_REMOTE="origin"
        ;;
    *vmm*|*thyp*|*grt*)
        REPO_PATH="${VMM_ROOT}"
        REPO_NAME="VMM"
        GIT_REMOTE="grt-mt8676"
        ;;
    *)
        echo "WARNING: Unknown project '${GERRIT_PROJECT}', using Nebula by default"
        REPO_PATH="${NEBULA_ROOT}/zircon"
        REPO_NAME="Nebula"
        GIT_REMOTE="origin"
        ;;
esac

# Switch repository to target branch
if [ -d "${REPO_PATH}" ]; then
    cd "${REPO_PATH}"
    echo "Switching ${REPO_NAME} to branch: ${TARGET_BRANCH}"

    # Clean up any ongoing git operations
    git cherry-pick --abort 2>/dev/null || true
    git merge --abort 2>/dev/null || true
    git rebase --abort 2>/dev/null || true
    git reset --hard 2>/dev/null || true
    git clean -fd

    git fetch ${GIT_REMOTE}
    git checkout "${TARGET_BRANCH}" 2>/dev/null || git checkout -b "${TARGET_BRANCH}" "${GIT_REMOTE}/${TARGET_BRANCH}"
    git reset --hard "${GIT_REMOTE}/${TARGET_BRANCH}"
    git clean -fd
    echo "${REPO_NAME} repository ready at: ${REPO_PATH}"
else
    echo "ERROR: Repository not found: ${REPO_PATH}"
    exit 1
fi

echo ""

# Identify modules to scan
MODULES=$(${PARASOFT_SHELL_DIR}/identify_module.sh \
    ${GERRIT_CHANGE_NUMBER} \
    ${GERRIT_PATCHSET_NUMBER})

if [ -z "${MODULES}" ]; then
    echo "No modules identified - changes are not in scan scope"
    exit 0
fi

echo "Modules to scan: ${MODULES}"
echo ""

# Scan each module
SCAN_FAILED=0

for MODULE in ${MODULES}; do
    echo "Scanning module: ${MODULE}"

    if ${PARASOFT_SHELL_DIR}/scan_patch.sh \
        ${GERRIT_CHANGE_NUMBER} \
        ${GERRIT_PATCHSET_NUMBER} \
        ${MODULE}; then
        echo "SUCCESS: ${MODULE} scan completed"
    else
        echo "FAILED: ${MODULE} scan failed"
        SCAN_FAILED=1
    fi
    echo ""
done

REPORT_BASE_DIR="${PARASOFT_REPORT_DIR}/patch_${GERRIT_CHANGE_NUMBER}_${GERRIT_PATCHSET_NUMBER}"

# # Copy reports to Jenkins workspace
# if [ -d "${REPORT_BASE_DIR}" ]; then
#     mkdir -p "${WORKSPACE}/parasoft-reports"
#     cp ${REPORT_BASE_DIR}/*.html "${WORKSPACE}/parasoft-reports/" 2>/dev/null || true
#     echo "Reports copied to: ${WORKSPACE}/parasoft-reports"
# fi

# Analyze violations
TOTAL_NEW_VIOLATIONS=0

for MODULE in ${MODULES}; do
    echo "Analyzing module: ${MODULE}"

    ANALYSIS_OUTPUT=$(${PARASOFT_SHELL_DIR}/analyze_patch_violations.sh \
        ${GERRIT_CHANGE_NUMBER} \
        ${GERRIT_PATCHSET_NUMBER} \
        ${MODULE} 2>&1)

    echo "${ANALYSIS_OUTPUT}"

    VIOLATIONS=$(echo "${ANALYSIS_OUTPUT}" | tail -1)
    TOTAL_NEW_VIOLATIONS=$((TOTAL_NEW_VIOLATIONS + VIOLATIONS))
    echo ""
done

echo "Total new violations: ${TOTAL_NEW_VIOLATIONS}"

if [ ${SCAN_FAILED} -eq 1 ]; then
    echo "ERROR: Scan execution failed"
    exit 1
fi
