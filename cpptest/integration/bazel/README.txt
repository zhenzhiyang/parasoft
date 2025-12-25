Introduction
=============
This document provides basic information how to integrate C/C++test with a Bazel build.
For more details see "Integrating with Bazel" chapter in the C/C++test User Guide.
See also <INSTALL_DIR>/examples/Timer for a pre-configured project.


Installation
=============
1. Install C/C++test into <INSTALL_DIR>
2. Move <INSTALL_DIR>/integration/bazel/WORKSPACE.bazel into <INSTALL_DIR>
   Move <INSTALL_DIR>/integration/bazel/BUILD.bazel into <INSTALL_DIR>
3. Register C/C++test installation as a Bazel local repository in your WORKSPACE file
    ...
    local_repository(name = "cpptest", path = "/opt/parasoft/cpptest")
    ...


Generating .BDF file and Eclipse project files
===============================================
1. Include C/C++test integration code into your BUILD file
    ...
    load("@cpptest//:integration/bazel/cpptest.bzl", "cpptest_generate_bdf")
    ...
2. Define targets that should be included in the .BDF file
    ...
    cc_binary(
        name = "hello-world",
        srcs = ["hello-world.cc"],
        deps = [
            ":hello-greet",
        ],
    )
    targets = [ "hello-world" ]
    ...
3. Register BDF generation rule
    ...
    cpptest_generate_bdf (
        name = "cpptest_bdf",
        deps = targets,
    )
    ...
4. Run "cpptest_bdf" rule to generate .BDF file and Eclipse project files
    > bazel run //:cpptest_bdf --@cpptest//:compiler-config=gcc_10-64 --@cpptest//:project-name=HelloWorld
5. Import project into Eclipse workspace and run analysis
   > cpptestcli -data /path/to/workspace -import . -config "builtin://Recommended Rules"


Generating test binary with code coverage instrumentation
==========================================================
1. Include C/C++test integration code into your BUILD file
    ...
    load("@cpptest//:integration/bazel/cpptest.bzl", "cpptest_code_coverage_executable")
    ...
2. Define targets that should be included in the instrumented binary
    ...
    cc_binary(
        name = "hello-world",
        srcs = ["hello-world.cc"],
        deps = [
            ":hello-greet",
        ],
    )
    targets = [ "hello-world" ]
    ...
3. Register coverage instrumentation rule
    ...
    cpptest_code_coverage_executable(
        name = "cpptest_coverage",
        deps = targets,
    )
    ...
4. Run "cpptest_coverage" rule to generate instrumented binary
    > bazel run //:cpptest_coverage --@cpptest//:compiler-config=gcc_10-64 --@cpptest//:line-coverage
5. Execute instrumented binary to produce a .clog file
    > bazel-bin/hello-world.elf
6. Import project into an Eclipse Workspace and generate coverage report
    > cpptestcli -data /path/to/workspace -import . -config "builtin://Load Application Coverage"
