#!/bin/bash
# Update VMM .parasoft file with compiler options
# Usage: ./update_vmm_parasoft.sh

set -e

# Load configuration
SCRIPT_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" && pwd )"
CONFIG_FILE="${SCRIPT_DIR}/config.env"

if [ ! -f "$CONFIG_FILE" ]; then
    echo "ERROR: Config file not found: $CONFIG_FILE"
    exit 1
fi

source "$CONFIG_FILE"

PARASOFT_FILE="${PARASOFT_WORKSPACE}/vmm/.parasoft"

if [ ! -f "$PARASOFT_FILE" ]; then
    echo "ERROR: .parasoft file not found: $PARASOFT_FILE"
    echo "Please run generate.sh vmm first to create the workspace"
    exit 1
fi

echo "Updating VMM .parasoft configuration..."
echo "File: ${PARASOFT_FILE}"

# Compiler options (single line)
COMPILER_OPTIONS='${cpptest\:original_options} -DPARASOFT_CPPTEST -I /home/nebula/grpower/workspace/yocto/src/hypervisor/grt_mt8676/thyp-sdk/vmm/libnbl_vhm/include -I/home/nebula/grpower/workspace/yocto/src/hypervisor/grt_mt8676/nebula-sdk/toolchains/clang/include/c++/v1 -I/home/nebula/grpower/workspace/yocto/src/hypervisor/grt_mt8676/thyp-sdk/vmm/libfuchsia -I/home/nebula/grpower/workspace/yocto/src/hypervisor/grt_mt8676/thyp-sdk/third_party/glmark2/src -I/home/nebula/Parasoft/cpptest/bin/engine/runtime/include -I/tmp/sdk_cache_8676/execroot/vmm/bazel-out/aarch64-dbg/bin/ -I/home/nebula/grpower/workspace/yocto/src/hypervisor/grt_mt8676/thyp-sdk/third_party/rapidjson/'

# Update .parasoft file
awk -v new_value="$COMPILER_OPTIONS" '
/^\/vmm\/\/com.parasoft.xtest.checkers.api.cpp.options.compiler.options.linux.x86=/ {
    print "/vmm//com.parasoft.xtest.checkers.api.cpp.options.compiler.options.linux.x86=" new_value
    next
}
{ print }
' "$PARASOFT_FILE" > "${PARASOFT_FILE}.tmp"

mv "${PARASOFT_FILE}.tmp" "$PARASOFT_FILE"

echo ""
echo "SUCCESS: Configuration updated!"
