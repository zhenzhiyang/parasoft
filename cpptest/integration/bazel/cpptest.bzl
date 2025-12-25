load("@cpptest//:integration/bazel/cpptest_cc.bzl",
     "cpptestcc_impl",
     "cpptestcc_aspect",
)

load("@cpptest//:integration/bazel/cpptest_bdf.bzl",
    "cpptestbdf_impl",
    "cpptestbdf_aspect",
)

default_c_compiler_location = "/usr/bin/gcc"
default_cc_compiler_location = "/usr/bin/g++"
default_linker_location = "/usr/bin/g++"

cpptest_generate_bdf = rule(
    implementation = cpptestbdf_impl,
    attrs = {
        "c_compiler_location" : attr.string(default = default_c_compiler_location),
        "cc_compiler_location" : attr.string(default = default_cc_compiler_location),
        "linker_location" : attr.string(default = default_linker_location),
        "deps" : attr.label_list(aspects = [cpptestbdf_aspect]),
        "collect_results_script_name": attr.string(default = "cpptest-generate-bdf.sh"),
        "_compiler_config" : attr.label(default = Label("@cpptest//:compiler-config")),
        "_cpptest_root": attr.label(default = Label("@cpptest//:cpptest-root"), allow_single_file = True),
        "_project_name": attr.label(default = Label("@cpptest//:project-name")),
    },
    provides = [
        DefaultInfo,
    ],
    executable = True,
)

cpptest_generate_bdf_test = rule(
    implementation = cpptestbdf_impl,
    attrs = {
        "c_compiler_location" : attr.string(default = default_c_compiler_location),
        "cc_compiler_location" : attr.string(default = default_cc_compiler_location),
        "linker_location" : attr.string(default = default_linker_location),
        "deps" : attr.label_list(aspects = [cpptestbdf_aspect]),
        "collect_results_script_name": attr.string(default = "cpptest-generate-bdf.sh"),
        "_compiler_config" : attr.label(default = Label("@cpptest//:compiler-config")),
        "_cpptest_root": attr.label(default = Label("@cpptest//:cpptest-root"), allow_single_file = True),
        "_project_name": attr.label(default = Label("@cpptest//:project-name")),
    },
    provides = [
        DefaultInfo,
    ],
    test = True,
    executable = True,
)

cpptest_code_coverage_executable = rule(
    implementation = cpptestcc_impl,
    attrs = {
        "c_compiler_location" : attr.string(default = default_c_compiler_location),
        "cc_compiler_location" : attr.string(default = default_cc_compiler_location),
        "linker_location" : attr.string(default = default_linker_location),
        "deps" : attr.label_list(aspects = [cpptestcc_aspect]),
        "collect_results_script_name": attr.string(default = "cpptest-collect-cov-maps.sh"),
        "cpptestcli_workspace_dir": attr.label(default = Label("@cpptest//:project-workspace")),
        "_compiler_config" : attr.label(default = Label("@cpptest//:compiler-config")),
        "_cpptest_root": attr.label(default = Label("@cpptest//:cpptest-root"), allow_single_file = True),
        "_project_name": attr.label(default = Label("@cpptest//:project-name")),
        "perform_execution": attr.bool(default = False),
    },
    provides = [
        DefaultInfo,
    ],
    executable = True,
)

cpptest_code_coverage_test = rule(
    implementation = cpptestcc_impl,
    attrs = {
        "c_compiler_location" : attr.string(default = default_c_compiler_location),
        "cc_compiler_location" : attr.string(default = default_cc_compiler_location),
        "linker_location" : attr.string(default = default_linker_location),
        "deps" : attr.label_list(aspects = [cpptestcc_aspect]),
        "collect_results_script_name": attr.string(default = "cpptest-collect-cov-maps.sh"),
        "cpptestcli_workspace_dir": attr.label(default = Label("@cpptest//:project-workspace")),
        "_compiler_config" : attr.label(default = Label("@cpptest//:compiler-config")),
        "_cpptest_root": attr.label(default = Label("@cpptest//:cpptest-root"), allow_single_file = True),
        "_project_name": attr.label(default = Label("@cpptest//:project-name")),
        "perform_execution": attr.bool(default = False),
    },
    provides = [
        DefaultInfo,
    ],
    test = True,
    executable = True,
)
