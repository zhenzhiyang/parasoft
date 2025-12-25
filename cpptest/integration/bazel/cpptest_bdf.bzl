load("@cpptest//:integration/bazel/cpptest_bazel_utils.bzl",
     "print_ctx_obj",
     "create_compiler_call",
     "make_list_for_compliation",
     "CollecScriptHeader",
     "ProjectNameProvider",
     "on_cpptest_professional",
     "generate_eclipse_project_files",
)

load("@cpptest//:integration/bazel/cpptest-distribution.bzl",
     "cpptest_version"
)

cpptestbdf_provider = provider(
    fields = ["bdf"]
 )

def _cpptestbdf_aspect_impl(target, ctx):
    bdf_files = []
    lines = []
    for src, out in make_list_for_compliation(ctx, target):
        line = create_compiler_call(target, ctx, src, out, target[CcInfo].compilation_context)
        if line:
            lines.append(line)
    if lines:
        bdf_files.append(_write_to_bdf(ctx, lines))

    deps = []
    if hasattr(ctx.rule.attr, "srcs"):
        deps.extend(ctx.rule.attr.srcs)
    if hasattr(ctx.rule.attr, "deps"):
        deps.extend(ctx.rule.attr.deps)

    deps_bdfs = []
    for dep in deps:
        if cpptestbdf_provider in dep:
            deps_bdfs.append(dep[cpptestbdf_provider].bdf)

    return [
        cpptestbdf_provider(bdf = depset(bdf_files, transitive = deps_bdfs)),
    ]

missing_bazel_dirs = ["external"]

cpptestbdf_aspect = aspect(
    implementation = _cpptestbdf_aspect_impl,
    attr_aspects = ['*'],
    attrs = {
        "_cc_toolchain": attr.label(
            default = Label("@bazel_tools//tools/cpp:current_cc_toolchain")
        ),
        "_continer_root": attr.string(
            default = "%BAZEL_CONTAINER_ROOT%/",
        ),
        "_project_name": attr.string(
            default = "%BAZEL_PROJECT_NAME%",
        ),
        "_project_root": attr.string(
            default = "%BAZEL_PROJECT_ROOT%/",
        ),
        "_bazel_missing_bld_dirs": attr.string_list(
            default = missing_bazel_dirs
        ),

    },
    toolchains = ["@bazel_tools//tools/cpp:toolchain_type"],
    fragments = ["cpp"],
    provides = [cpptestbdf_provider],
    apply_to_generating_rules = True,
)

def _write_to_bdf(ctx, lines):
    bdf_body = ""
    for line in lines:
        bdf_body += "------- cpptestscan v.{} (cpptesttrace) -------\n".format(cpptest_version)
        bdf_body += "# ctx.label.name: {}\n# ctx.label.package: {}\n# ctx.rule.kind: {}\n".format(ctx.label.name, ctx.label.package, ctx.rule.kind)
        bdf_body += "working_dir={}\nproject_name={}\n".format(ctx.attr._project_root, ctx.attr._project_name)
        for arg in line.command:
            if [s for s in ctx.attr._bazel_missing_bld_dirs if arg.startswith(s)]:
                bdf_body +=  "arg={}\n".format(ctx.attr._continer_root + arg)
            else:
                bdf_body += "arg={}\n".format(arg)
        for k, v in line.env:
            if type(k) == str and type(v) == str:
                bdf_body += "env=\"{}={}\"\n".format(k, v)
            else:
                print("ENV entry for {} not of type string\n\tkey: {}\n\tvalue: {}".format(ctx.lable, type(k), type(v)))
    compdb_file = ctx.actions.declare_file(ctx.label.name + "." + lines[0].command[0].replace("/", "_") + ".compile_commands.bdf")
    ctx.actions.write(
        content = bdf_body,
        output = compdb_file,
    )
    return compdb_file

def cpptestbdf_impl(ctx):
    ignore_members = ["to_json", "to_proto"]
    script_body = CollecScriptHeader
    project_name = ctx.attr._project_name[ProjectNameProvider].title
    project_bdf = project_name + ".bdf"
    for dep in ctx.attr.deps:
        for member_name in dir((dep[cpptestbdf_provider])):
            if member_name not in ignore_members:
                script_body +='''
if [ -f {0} ]; then rm {0}; fi;
echo Creating .bdf file: "$PRJROOT"/{0}

for f in'''.format(project_bdf)

                for fd in getattr(dep[cpptestbdf_provider], member_name).to_list():
                    script_body += " \\\n\t{}".format(fd.path)
                script_body += '''
do
sed -e \"s!%BAZEL_CONTAINER_ROOT%!$BLDDIR!g\" \\
    -e \"s!%BAZEL_PROJECT_ROOT%!$PRJROOT!g\" \\
    -e \"s/%BAZEL_PROJECT_NAME%/{0}/g\" $f >> "$PRJROOT"/{1}
done

'''.format(project_name, project_bdf)

    if on_cpptest_professional():
        script_body += generate_eclipse_project_files(ctx, project_name)

    the_script_name = ctx.actions.declare_file(ctx.attr.collect_results_script_name)
    ctx.actions.write(the_script_name, script_body, is_executable=True)
    deps_bdfs = [dep[cpptestbdf_provider].bdf for dep in ctx.attr.deps]
    return [
        DefaultInfo(
            files = depset([the_script_name], transitive = deps_bdfs),
            executable = the_script_name,
            runfiles = ctx.runfiles(files = [the_script_name])
        ),
    ]
