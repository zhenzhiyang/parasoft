load("@rules_cc//cc:action_names.bzl",
     "CPP_COMPILE_ACTION_NAME", 
     "C_COMPILE_ACTION_NAME",
     "CPP_LINK_EXECUTABLE_ACTION_NAME",
     "CPP_LINK_STATIC_LIBRARY_ACTION_NAME",
)

load("@cpptest//:integration/bazel/cpptest_bazel_utils.bzl",
     "print_ctx_obj",
     "create_compiler_call",
     "make_list_for_compliation",
     "generate_eclipse_project_files",
     "CollecScriptHeader",
     "CompilerConfigurationProvider",
     "ProjectNameProvider",
     "Source_attr",
     "CoverageTypeProvider",
     "ExistenceOptionProvider",
     "RepeatableListOptionProvider",
     "WorkspaceLocationProvider",
     "on_cpptest_coverage",
     "on_cpptest_standard",
     "on_cpptest_professional",
     "cpptest_find_cpp_toolchain",
)


cpptestcc_provider = provider(
    doc = "Compiler Toolchain commands pulled from aspect", 
    fields = [
        "objects",
        "resources",
        "link_files",
    ])

def _collect_attrs(ctx, attr, compile_contexts, linking_contexts, cc_infos, depset_objs, deps_res, deps_link_files):
    if hasattr(ctx.rule.attr, attr):
        for dep in getattr(ctx.rule.attr, attr):
            if CcInfo in dep:
                linking_contexts.insert(0, dep[CcInfo].linking_context)
                compile_contexts.append(dep[CcInfo].compilation_context)
                cc_infos.append(dep[CcInfo])
        depset_objs.extend([dep[cpptestcc_provider].objects for dep in ctx.rule.attr.deps])
        deps_res.extend([dep[cpptestcc_provider].resources for dep in ctx.rule.attr.deps])
        deps_link_files.extend([dep[cpptestcc_provider].link_files for dep in ctx.rule.attr.deps])

def _cpptestcc_aspect_impl(target, ctx):
    # print_ctx_obj(ctx, target)

    if ctx.attr._compiler_config[CompilerConfigurationProvider].empty:
        fail("No compiler config provided, use --@cpptest//:compiler-config= to specify one on the command line")

    intermediate_cpptestcc_opts = [
        "-compiler", ctx.attr._compiler_config[CompilerConfigurationProvider].type, 
        ctx.attr._line_coverage[CoverageTypeProvider].type,
        ctx.attr._mcdc_coverage[CoverageTypeProvider].type,
        ctx.attr._optimized_line_coverage[CoverageTypeProvider].type,
        ctx.attr._function_coverage[CoverageTypeProvider].type,
        ctx.attr._optimized_function_coverage[CoverageTypeProvider].type,
        ctx.attr._statement_coverage[CoverageTypeProvider].type,
        ctx.attr._optimized_statement_coverage[CoverageTypeProvider].type,
        ctx.attr._block_coverage[CoverageTypeProvider].type,
        ctx.attr._optimized_block_coverage[CoverageTypeProvider].type,
        ctx.attr._simple_condition_coverage[CoverageTypeProvider].type,
        ctx.attr._optimized_simple_condition_coverage[CoverageTypeProvider].type,
        ctx.attr._path_coverage[CoverageTypeProvider].type,
        ctx.attr._decision_coverage[CoverageTypeProvider].type,
        ctx.attr._optimized_decision_coverage[CoverageTypeProvider].type,
        ctx.attr._call_coverage[CoverageTypeProvider].type,
        ctx.attr._optimized_call_coverage[CoverageTypeProvider].type,
        ctx.attr._template_coverage[CoverageTypeProvider].type,

        ctx.attr._verbose_logging[ExistenceOptionProvider].type,
        ctx.attr._coverage_data_variants[ExistenceOptionProvider].type,
    ] + ctx.attr._excludes[RepeatableListOptionProvider].entries + ctx.attr._includes[RepeatableListOptionProvider].entries
    cpptestcc_opts = [x for x in intermediate_cpptestcc_opts if x != ""]

    linking_contexts = []
    compile_contexts = []
    cc_infos = []
    depset_objs = []
    deps_res = []
    deps_link_files = []

    attrs = ['deps', 'dynamic_deps', 'roots']
    for attr in attrs:
        _collect_attrs(ctx, attr, compile_contexts, linking_contexts, cc_infos, depset_objs, deps_res, deps_link_files)

    ccinfo = None
    if CcInfo in target:
        ccinfo =  cc_common.merge_cc_infos(direct_cc_infos = [target[CcInfo]], cc_infos = cc_infos)
    else:
        ccinfo =  cc_common.merge_cc_infos(cc_infos = cc_infos)

    cc_toolchain = cpptest_find_cpp_toolchain(ctx)
    out_files = []
    map_files = []
    count = 0
    env_additions = {"HOME": ""}

    for src, out_file in make_list_for_compliation(ctx, target, True):

        compiler_call = create_compiler_call(target, ctx, src, out_file, ccinfo.compilation_context)
        if compiler_call:
            env_additions.update(compiler_call.env)
            cpptestcc_dir = ctx.actions.declare_directory("cpptestcc_{}_{}".format(count, src.basename), sibling=out_file)
            extra = ["-workspace", cpptestcc_dir.path, "--",]
            command = cpptestcc_opts + extra + compiler_call.command
            if ctx.attr._quiet[ExistenceOptionProvider].type != "":
                command += [">","/dev/null","2>&1"]
            ctx.actions.run(
                mnemonic = "CPPTestInstrumentedCompile",
                executable = ctx.executable._cpptestcc_exe,
                arguments = command,
                env = env_additions,
                inputs = depset(
                    [src],
                    transitive = [
                        ccinfo.compilation_context.headers,
                        cc_toolchain.all_files,
                    ],
                ),
                tools = ctx.files._cpptest_all,
                outputs = [out_file, cpptestcc_dir,]
            )
            out_files.append(out_file)
            map_files.append(cpptestcc_dir)
            count += 1

    link_files = []

    link_types = ['cc_binary', 'cc_test',]
    if ctx.rule.kind in link_types:
        user_link_flags = ctx.fragments.cpp.linkopts
        if ctx.rule.attr.linkopts:
            user_link_flags += ctx.rule.attr.linkopts
        feature_configuration = cc_common.configure_features(
            ctx = ctx,
            cc_toolchain = cc_toolchain,
            requested_features = ctx.features,
            unsupported_features = ctx.disabled_features,
        )

        name = ctx.rule.attr.name
        # output_type = "dynamic_library"
        # if not hasattr(ctx.rule.attr, 'linkshared') or not ctx.rule.attr.linkshared:
        #     output_type = "executable"
        #     name += ".elf"
        output_type = "executable"
        name += ".elf"
        outs = depset(out_files, transitive = depset_objs)
        compiled_file_objects = cc_common.create_compilation_outputs(
            objects = outs,  # objects
            pic_objects = outs,  # pic_objects
        )

        linking_outputs = cc_common.link(
            name = name,
            actions = ctx.actions,
            feature_configuration = feature_configuration,
            cc_toolchain = cc_toolchain,
            language = "c++",
            compilation_outputs = compiled_file_objects,
            linking_contexts = linking_contexts + [ctx.attr._cpptestcc_runtime[CcInfo].linking_context],
            user_link_flags = user_link_flags,
            link_deps_statically = True,
            # link_deps_statically = ctx.rule.attr.linkstatic,
            # stamp = ctx.attr.stamp,
            additional_inputs = ctx.rule.attr.additional_linker_inputs,
            output_type = output_type,
        )
    #     if linking_outputs.executable:
    #         # print(linking_outputs.executable)
    #         link_files.append(linking_outputs.executable)
    #     if linking_outputs.library_to_link:
    #         # print(linking_outputs.library_to_link.resolved_symlink_dynamic_library)
    #         # print(linking_outputs.library_to_link.dynamic_library)
    #         link_files.append(linking_outputs.library_to_link.dynamic_library)
    #         link_files.append(linking_outputs.library_to_link.resolved_symlink_dynamic_library)
        link_files.append(linking_outputs.executable)

        return[
            cpptestcc_provider(
                            objects = depset(out_files, transitive = depset_objs),
                            resources = depset(map_files, transitive = deps_res),
                            link_files = depset(link_files, transitive = deps_link_files),
                            ),
        ]

    if ctx.rule.kind == 'cc_shared_library':
        return[
            cpptestcc_provider(
                            objects = depset(out_files, transitive = depset_objs),
                            resources = depset(map_files, transitive = deps_res),
                            link_files = depset(link_files, transitive = deps_link_files),
                            ),
            ccinfo,
        ]

    return[
        cpptestcc_provider(
                        objects = depset([], transitive = depset_objs),
                        resources = depset(map_files, transitive = deps_res),
                        link_files = depset(link_files, transitive = deps_link_files),
                        )
    ]

cpptestcc_aspect = aspect(
    implementation = _cpptestcc_aspect_impl,
    # 'deps' is not enough to catch things like protobuf
    # attr_aspects = Source_attr,
    attr_aspects = ['*'],
    attrs = {
        "_cc_toolchain": attr.label(
            default = Label("@bazel_tools//tools/cpp:current_cc_toolchain"),
        ),
        "_cpptestcc_exe": attr.label(
            default = Label("@cpptest//:cpptestcc_exe"),
            allow_single_file = True,
            executable = True,
            cfg = "exec",
        ),
        "_cpptest_all": attr.label(
            default = Label("@cpptest//:cpptest_all"),
            allow_files = True,
        ),
        "_cpptestcc_workspace_dir": attr.label(default = Label("@cpptest//:cpptestcc-workspace")),
        "_cpptestcc_runtime": attr.label(
            default = Label("@cpptest//:cpptest_static_runtime"),
            # default = Label("@cpptest//:cpptestcc_runtime_64_so"),
            # allow_single_file = True,
        ),
        '_compiler_config': attr.label(
            default = Label('@cpptest//:compiler-config'),
        ),
        '_verbose_logging': attr.label( default = Label('@cpptest//:verbose-logging')),
        '_quiet': attr.label( default = Label('@cpptest//:quiet')),
        "_coverage_data_variants": attr.label(default = Label("@cpptest//:coverage-data-variants")),
        '_excludes': attr.label( default = Label('@cpptest//:exclude')),
        '_includes': attr.label( default = Label('@cpptest//:include')),
        '_line_coverage': attr.label( default = Label('@cpptest//:line-coverage')),
        '_mcdc_coverage': attr.label( default = Label('@cpptest//:mcdc-coverage')),
        "_optimized_line_coverage": attr.label(default = Label('@cpptest//:optimized-line-coverage')),
        "_function_coverage": attr.label(default = Label('@cpptest//:function-coverage')),
        "_optimized_function_coverage": attr.label(default = Label('@cpptest//:optimized-function-coverage')),
        "_statement_coverage": attr.label(default = Label('@cpptest//:statement-coverage')),
        "_optimized_statement_coverage": attr.label(default = Label('@cpptest//:optimized-statement-coverage')),
        "_block_coverage": attr.label(default = Label('@cpptest//:block-coverage')),
        "_optimized_block_coverage": attr.label(default = Label('@cpptest//:optimized-block-coverage')),
        "_simple_condition_coverage": attr.label(default = Label('@cpptest//:simple-condition-coverage')),
        "_optimized_simple_condition_coverage": attr.label(default = Label('@cpptest//:optimized-simple-condition-coverage')),
        "_path_coverage": attr.label(default = Label('@cpptest//:path-coverage')),
        "_decision_coverage": attr.label(default = Label('@cpptest//:decision-coverage')),
        "_optimized_decision_coverage": attr.label(default = Label('@cpptest//:optimized-decision-coverage')),
        "_call_coverage": attr.label(default = Label('@cpptest//:call-coverage')),
        "_optimized_call_coverage": attr.label(default = Label('@cpptest//:optimized-call-coverage')),
        "_template_coverage": attr.label(default = Label('@cpptest//:template-coverage')),

    },
    toolchains = ["@bazel_tools//tools/cpp:toolchain_type"],
    fragments = ["cpp"],
    incompatible_use_toolchain_transition = True,
    provides = [cpptestcc_provider],
    apply_to_generating_rules=True,
) 

def _add_message_cpptest_pro_report(ctx, loc):
    body = "echo\necho Invoke to generate reports with C/C++test Professional:\necho "
    body += "\"$BLDDIR\"/{}/cpptestcli -import . -data {}/\"$PRJNAME\" -config \\\"builtin://Load Application Coverage\\\"\n".format(
        ctx.files._cpptest_root[0].dirname, 
        ctx.attr.cpptestcli_workspace_dir[WorkspaceLocationProvider].loc
    ) 
    return body

def _add_message_cpptest_coveng_report(ctx, loc):
    body = "echo\necho Invoke to generate reports with C/C++test Coverage:\necho "
    body += "\"$BLDDIR\"/{}/bin/cpptestcov compute -map .cpptest -clog cpptest_results.clog -out .coverage\n".format(
        ctx.files._cpptest_root[0].dirname
    )
    return body

def _add_message_cpptest_standard_report(ctx, loc):
    body = "echo\necho Invoke to generate reports with C/C++test Standard:\necho "
    body += "\"$BLDDIR\"/{}/cpptestcli -config builtin://Coverage -input cpptest_results.clog -compiler {}\n".format(
        ctx.files._cpptest_root[0].dirname,
        ctx.attr._compiler_config[CompilerConfigurationProvider].type
    )
    return body

def cpptestcc_impl(ctx):
    resources = [dep[cpptestcc_provider].resources for dep in ctx.attr.deps]

    copy_cov_map_list_files = ""
    if resources:
        for deps in resources:
            for thing in  deps.to_list():
                copy_cov_map_list_files += " \\\n\t{}/.cpptest".format(thing.path)

    source_location_in_container_map_file = ".cpptest/cpptestcc/cov_map.lst"
    cp_script_body = CollecScriptHeader
    cp_script_body += '''
cp --no-preserve=mode -r -f -t . {0}

[ -f "{1}" ] && rm {1}
for i in $(find .cpptest/cpptestcc -iname .cwd)
do
    TARGETDIR=$(dirname "$i");
    CWDFILE=$(find "$i" -name .cwd);
    if [ -f "$CWDFILE" ];then
        sed -e "s!.*!&=$PRJROOT/$BLDDIR/!g" "$CWDFILE" > "$TARGETDIR"/.pathmap
        sed -e "s!.*!&=$PRJROOT/$BLDDIR/!g" "$CWDFILE" >> {1}
    fi
done
'''.format(copy_cov_map_list_files, source_location_in_container_map_file)
    if on_cpptest_professional():
        cp_script_body += generate_eclipse_project_files(ctx, ctx.attr._project_name[ProjectNameProvider].title)
    executable_deps = [dep[cpptestcc_provider].link_files for dep in ctx.attr.deps]
    for execs in executable_deps:
        for exec in execs.to_list():
            # cp_script_body += "echo\necho Invoke to produce a .clog:\necho "
            # this line will attempt native execution, deactivated because it doesn't make sense
            if ctx.attr.perform_execution:
                cp_script_body += "./{}\n".format(exec.path)
            if on_cpptest_professional():
                cp_script_body += _add_message_cpptest_pro_report(ctx, source_location_in_container_map_file)
            if on_cpptest_coverage():
                cp_script_body += _add_message_cpptest_coveng_report(ctx, source_location_in_container_map_file)
            if on_cpptest_standard():
                cp_script_body += _add_message_cpptest_standard_report(ctx, source_location_in_container_map_file)


    the_script_name = ctx.actions.declare_file(ctx.attr.collect_results_script_name)
    ctx.actions.write(the_script_name, cp_script_body, is_executable=True)
    resources.extend(executable_deps)
    return [
        DefaultInfo(
            files = depset([the_script_name], transitive = resources),
            executable = the_script_name,
            runfiles = ctx.runfiles(files = [the_script_name])
        ),
    ]
