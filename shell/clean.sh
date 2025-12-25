#!/bin/bash
# Clean Parasoft-related files (BDF, workspace, cache)
# Usage: ./clean.sh <module> <type>
#   module: hee | tee | vmm | all
#   type: all | bdf | workspace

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
if [ $# -eq 0 ]; then
    cat << EOF
Usage: $0 <module> <type>
       $0 all

Arguments:
  module: hee, tee, vmm, all
  type:   all, bdf, workspace

Examples:
  $0 hee all        # Clean HEE: BDF + workspace + cache
  $0 hee bdf        # Clean HEE: BDF only
  $0 hee workspace  # Clean HEE: workspace + cache only
  $0 vmm all        # Clean VMM: BDF + workspace + cache
  $0 all            # Clean everything
EOF
    exit 0
fi

MODULE=$1
TYPE=${2:-all}

# Special case: clean.sh all
if [ "$MODULE" = "all" ] && [ $# -eq 1 ]; then
    TYPE="all"
fi

# Validate module
if [ "$MODULE" != "hee" ] && [ "$MODULE" != "tee" ] && [ "$MODULE" != "vmm" ] && [ "$MODULE" != "all" ]; then
    echo "ERROR: Invalid module: $MODULE"
    echo "Valid modules: hee, tee, vmm, all"
    exit 1
fi

# Validate type
if [ "$TYPE" != "all" ] && [ "$TYPE" != "bdf" ] && [ "$TYPE" != "workspace" ]; then
    echo "ERROR: Invalid type: $TYPE"
    echo "Valid types: all, bdf, workspace"
    exit 1
fi

# Clean BDF file
clean_bdf() {
    local module=$1
    local bdf_file=""

    case "$module" in
        hee)
            bdf_file="$NEBULA_HEE_BDF"
            ;;
        tee)
            bdf_file="$NEBULA_TEE_BDF"
            ;;
        vmm)
            bdf_file="$VMM_BDF"
            ;;
    esac

    if [ -f "$bdf_file" ]; then
        rm -f "$bdf_file"
        echo "Removed: $bdf_file"
    else
        echo "BDF not found: $bdf_file"
    fi
}

# Clean workspace for specific module
clean_workspace() {
    local module=$1
    local project_name=""

    case "$module" in
        hee)
            project_name="nebula_hee"
            ;;
        tee)
            project_name="nebula_tee"
            ;;
        vmm)
            project_name="vmm"
            ;;
    esac

    # Clean workspace directory
    if [ -d "${PARASOFT_WORKSPACE}/${project_name}" ]; then
        rm -rf "${PARASOFT_WORKSPACE}/${project_name}"
        echo "Removed workspace: ${PARASOFT_WORKSPACE}/${project_name}"
    fi

    # Clean Parasoft cache
    if [ -d "${PARASOFT_WORKSPACE}/.cpptest/${project_name}" ]; then
        rm -rf "${PARASOFT_WORKSPACE}/.cpptest/${project_name}"
        echo "Removed cache: ${PARASOFT_WORKSPACE}/.cpptest/${project_name}"
    fi

    # Clean metadata (shared by all projects)
    if [ -d "${PARASOFT_WORKSPACE}/.metadata" ]; then
        rm -rf "${PARASOFT_WORKSPACE}/.metadata"
        echo "Removed metadata: ${PARASOFT_WORKSPACE}/.metadata"
    fi
}

# Clean all workspaces
clean_all_workspaces() {
    echo "Cleaning Parasoft workspace..."
    rm -rf "${PARASOFT_WORKSPACE}/nebula_hee" 2>/dev/null || true
    rm -rf "${PARASOFT_WORKSPACE}/nebula_tee" 2>/dev/null || true
    rm -rf "${PARASOFT_WORKSPACE}/vmm" 2>/dev/null || true
    rm -rf "${PARASOFT_WORKSPACE}/.metadata" 2>/dev/null || true
    rm -rf "${PARASOFT_WORKSPACE}/.cpptest" 2>/dev/null || true
    echo "Parasoft workspace and cache cleaned"
}

# Main logic
if [ "$MODULE" = "all" ]; then
    echo "Cleaning all modules..."

    if [ "$TYPE" = "all" ] || [ "$TYPE" = "bdf" ]; then
        echo "Cleaning all BDF files..."
        clean_bdf "hee"
        clean_bdf "tee"
        clean_bdf "vmm"
    fi

    if [ "$TYPE" = "all" ] || [ "$TYPE" = "workspace" ]; then
        clean_all_workspaces
    fi

    echo ""
    echo "SUCCESS: All cleaned"
else
    echo "Cleaning $MODULE ($TYPE)..."

    if [ "$TYPE" = "all" ] || [ "$TYPE" = "bdf" ]; then
        clean_bdf "$MODULE"
    fi

    if [ "$TYPE" = "all" ] || [ "$TYPE" = "workspace" ]; then
        clean_workspace "$MODULE"
    fi

    echo ""
    echo "SUCCESS: $MODULE cleaned ($TYPE)"
fi
