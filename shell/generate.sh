#!/bin/bash
# Generate BDF file for different modules
# Usage: ./generate.sh <module>
#   module: hee | tee | vmm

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
    echo "Usage: $0 <module>"
    echo "  module: hee | tee | vmm"
    exit 1
fi

MODULE=$1

# Module configuration
case "$MODULE" in
    hee)
        PROJECT_ROOT="$NEBULA_ROOT"
        BDF_FILE="$NEBULA_HEE_BDF"
        PROJECT_NAME="nebula_hee"
        BUILD_TYPE="nebula"
        VENUS_CONFIG="venus-hee"
        ;;
    tee)
        PROJECT_ROOT="$NEBULA_ROOT"
        BDF_FILE="$NEBULA_TEE_BDF"
        PROJECT_NAME="nebula_tee"
        BUILD_TYPE="nebula"
        VENUS_CONFIG="venus-tee"
        ;;
    vmm)
        PROJECT_ROOT="$VMM_ROOT"
        BDF_FILE="$VMM_BDF"
        PROJECT_NAME="vmm"
        BUILD_TYPE="vmm"
        ;;
    *)
        echo "ERROR: Invalid module: $MODULE"
        echo "Valid modules: hee, tee, vmm"
        exit 1
        ;;
esac

echo "Generating BDF for $MODULE"

# Check project directory
if [ ! -d "$PROJECT_ROOT" ]; then
    echo "ERROR: Project directory not found: $PROJECT_ROOT"
    exit 1
fi

cd "$PROJECT_ROOT"
echo "Working directory: $(pwd)"

# Generate BDF based on build type
if [ "$BUILD_TYPE" = "nebula" ]; then
    # Nebula project (HEE/TEE)
    export PATH=${CPPTEST_HOME}/bin:$PATH
    export PATH=.jiri_root/bin:$PATH
    export PATH=${JAVA_HOME}/bin:$PATH

    [ -f "./scripts/env.sh" ] && source ./scripts/env.sh
    [ -f "./scripts/fx-env.sh" ] && source ./scripts/fx-env.sh

    echo "Configuring $VENUS_CONFIG..."
    fx set-venus $VENUS_CONFIG

    echo "Generating BDF with cpptesttrace..."
    cpptesttrace \
        --cpptesttraceProjectName=$PROJECT_NAME \
        --cpptesttraceOutputFile="$BDF_FILE" \
        fx full-build

elif [ "$BUILD_TYPE" = "vmm" ]; then
    # VMM project - Setup if needed
    echo "Checking VMM Bazel integration setup..."

    WORKSPACE_FILE="${VMM_ROOT}/WORKSPACE"
    NBL_VMM_BUILD="${VMM_ROOT}/nbl_vmm/BUILD.bazel"

    # Check if setup is needed
    SETUP_NEEDED=0
    [ ! -f "$WORKSPACE_FILE" ] || ! grep -q 'name = "rules_cc"' "$WORKSPACE_FILE" && SETUP_NEEDED=1
    [ ! -f "$WORKSPACE_FILE" ] || ! grep -q 'name = "cpptest"' "$WORKSPACE_FILE" && SETUP_NEEDED=1
    [ ! -f "${VMM_ROOT}/BUILD.bazel" ] || ! grep -q 'rules_cc//cc:defs.bzl' "${VMM_ROOT}/BUILD.bazel" && SETUP_NEEDED=1
    [ ! -f "$NBL_VMM_BUILD" ] || ! grep -q 'cpptest_generate_bdf' "$NBL_VMM_BUILD" && SETUP_NEEDED=1

    if [ $SETUP_NEEDED -eq 1 ]; then
        echo "Running VMM setup..."

        # 1. Add rules_cc after the load statement
        if ! grep -q 'name = "rules_cc"' "$WORKSPACE_FILE" 2>/dev/null; then
            echo "Adding rules_cc to WORKSPACE..."
            sed -i '/^load("@bazel_tools\/\/tools\/build_defs\/repo:http.bzl", "http_archive")/a\\n\
http_archive(\n\
    name = "rules_cc",\n\
    urls = ["https://github.com/bazelbuild/rules_cc/releases/download/0.0.1/rules_cc-0.0.1.tar.gz"],\n\
    sha256 = "4dccbfd22c0def164c8f47458bd50e0c7148f3d92002cdb459c2a96a68498241",\n\
)' "$WORKSPACE_FILE"
        fi

        # 3. Add cpptest to WORKSPACE (end)
        if ! grep -q 'name = "cpptest"' "$WORKSPACE_FILE" 2>/dev/null; then
            echo "Adding cpptest to WORKSPACE..."
            cat >> "$WORKSPACE_FILE" <<EOF

local_repository(
    name = "cpptest",
    path = "${CPPTEST_HOME}"
)
EOF
        fi

        # 3. Add rules_cc load to vmm/BUILD.bazel (beginning)
        VMM_BUILD="${VMM_ROOT}/BUILD.bazel"
        if [ -f "$VMM_BUILD" ] && ! grep -q 'rules_cc//cc:defs.bzl' "$VMM_BUILD" 2>/dev/null; then
            echo "Adding rules_cc load to BUILD.bazel..."
            TEMP_FILE=$(mktemp)
            cat > "$TEMP_FILE" << 'EOF'
load("@rules_cc//cc:defs.bzl", "cc_library")

EOF
            cat "$VMM_BUILD" >> "$TEMP_FILE"
            mv "$TEMP_FILE" "$VMM_BUILD"
        fi

        # 4. Add cpptest_generate_bdf to nbl_vmm/BUILD.bazel (end)
        if ! grep -q 'cpptest_generate_bdf' "$NBL_VMM_BUILD" 2>/dev/null; then
            echo "Adding cpptest_generate_bdf to nbl_vmm/BUILD.bazel..."
            cat >> "$NBL_VMM_BUILD" << 'EOF'

load("@cpptest//:integration/bazel/cpptest.bzl", "cpptest_generate_bdf")

targets = ["nbl_vmm"]
cpptest_generate_bdf(
    name = "make_bdf",
    deps = targets,
)
EOF
        fi

        echo "Setup completed"
    else
        echo "VMM already configured"
    fi

    # Configure .bazelrc for Parasoft include paths
    echo "Configuring .bazelrc for Parasoft..."
    BAZELRC_FILE="${VMM_ROOT}/.bazelrc"
    BAZELRC_MARKER="# Include paths for Parasoft C++test analysis"

    if ! grep -q "$BAZELRC_MARKER" "$BAZELRC_FILE" 2>/dev/null; then
        echo "Adding Parasoft include paths to .bazelrc..."
        LINE_NUM=$(grep -n "build --define BUILD_ENV=dev" "$BAZELRC_FILE" | cut -d: -f1)

        if [ -n "$LINE_NUM" ]; then
            {
                head -n "$LINE_NUM" "$BAZELRC_FILE"
                echo ""
                echo "$BAZELRC_MARKER"
                for include_path in "${VMM_BAZEL_INCLUDES[@]}"; do
                    echo "build --cxxopt=-I${include_path}"
                done
                echo ""
                tail -n +$((LINE_NUM + 1)) "$BAZELRC_FILE"
            } > "${BAZELRC_FILE}.tmp"
            mv "${BAZELRC_FILE}.tmp" "$BAZELRC_FILE"
            echo "Include paths added"
        fi
    else
        echo ".bazelrc already configured"
    fi

    # Generate BDF
    export PATH=${VMM_BAZEL_PATH}:$PATH

    if ! command -v bazel &> /dev/null; then
        echo "ERROR: bazel command not found"
        exit 1
    fi

    echo "Bazel version: $(bazel --version)"
    echo "Generating BDF with bazel..."

    cd "${VMM_ROOT}/nbl_vmm"
    bazel run //nbl_vmm:make_bdf
    cd "$VMM_ROOT"

    # Move BDF to Parasoft bdf directory
    if [ -f "${VMM_ROOT}/vmm.bdf" ]; then
        mv "${VMM_ROOT}/vmm.bdf" "$BDF_FILE"
        echo "BDF moved to $BDF_FILE"
    fi
fi

# Verify BDF generation
if [ -f "$BDF_FILE" ]; then
    echo ""
    echo "SUCCESS: BDF generated"
    echo "File: $BDF_FILE"
    echo "Size: $(du -h "$BDF_FILE" | cut -f1)"
else
    echo "ERROR: BDF file not generated"
    exit 1
fi
