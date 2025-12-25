load("@rules_cc//cc:action_names.bzl", "CPP_COMPILE_ACTION_NAME", "C_COMPILE_ACTION_NAME")
load("@rules_cc//cc:find_cc_toolchain.bzl", "find_cc_toolchain")
load("@cpptest//:integration/bazel/cpptest-distribution.bzl", "installation_kind")
def print_ctx_obj(ctx, target):
    the_thing = "\ncxt.label: {}\n".format(ctx.label)
    for thing in dir(ctx):
        if (
                thing != 'actions'
				# and thing != 'aspect_ids'
				#and thing != 'attr'
				#and thing != 'bin_dir'
				#and thing != 'build_file_path'
                and thing != 'build_setting_value'
				#and thing != 'check_placeholders'
				#and thing != 'configuration'
				#and thing != 'coverage_instrumented'
				#and thing != 'created_actions'
				#and thing != 'default_provider'
				#and thing != 'disabled_features'
				#and thing != 'exec_groups'
				#and thing != 'executable'
				#and thing != 'expand'
				#and thing != 'expand_location'
				#and thing != 'expand_make_variables'
				#and thing != 'features'
				#and thing != 'file'
                # files is too long when adding cpptestcc deps
                and thing != 'files'
                #and thing != 'fragments'
				#and thing != 'genfiles_dir'
				#and thing != 'host_configuration'
				#and thing != 'host_fragments'
				#and thing != 'info_file'
				#and thing != 'label'
				#and thing != 'new_file'
                and thing != 'outputs'
				#and thing != 'resolve_command'
				#and thing != 'resolve_tools'
                #and thing != 'rule'
				#and thing != 'runfiles'
                and thing != 'split_attr'
				#and thing != 'target_platform_has_constraint'
				#and thing != 'tokenize'
				#and thing != 'toolchains'
				#and thing != 'var'
                #and thing != 'version_file'
                #and thing != 'workspace_name'
        ):
            the_thing += "ctx.{}\n".format(thing)
            # the_thing += "ctx.{}: {}\n".format(thing, getattr(ctx, thing)).replace(',', ",\n\t")
    rus = [attr for attr in dir(ctx.rule)]
    for ru in rus:
        the_thing += "ctx.rule.{}: {}\n".format(ru, getattr(ctx.rule, ru)).replace(',', ",\n\t")
    # if hasattr(ctx.attr, 'deps'):
    #     the_thing += "ctx.attr.deps: {}\n".format(ctx.attr.deps).replace(',', ",\n\t")
    # if hasattr(ctx.rule.attr, 'deps'):
    #     the_thing += "ctx.rule.attr.deps: {}\n".format(ctx.rule.attr.deps).replace(',', ",\n\t")
    tcs = [attr for attr in dir(ctx.toolchains)]
    for tc in tcs:
        the_thing += "ctx.toolchains.{}: {}\n".format(tc, getattr(ctx.rule, tc)).replace(',', ",\n\t")
    frs = [a for a in dir(ctx.fragments.cpp)]
    for fr in frs:
        the_thing += "ctx.fragments.cpp: {}\n".format(fr).replace(',', ",\n\t")
        # the_thing += "ctx.fragments[{}]:\n\t{}\n".format(fr, getattr(ctx.fragments, fr)).replace(',', ",\n\t")
    the_thing += "Target type: " + type(target) + "\n"
    tgs = [attr for attr in dir(target)]
    for tg in tgs:
        the_thing += "target[{}]: \n\t{}\n".format(tg, getattr(target, tg)).replace(',', ",\n\t")
    # if OutputGroupInfo in target:
    #     the_thing += "target[OutputGroupInfo]: \n\t{}\n".format(target[OutputGroupInfo]).replace(',', ",\n\t")
    if CcInfo in target:
        the_thing += "target[CcInfo]: \n\t{}\n".format(target[CcInfo]).replace(',', ",\n\t")
    if Actions in target:
        the_thing += "target[Actions]: \n\t{}\n".format(target[Actions]).replace(',', ",\n\t")
    # the_thing += target.actions
    print(the_thing)

#add 'resources' ? if so _accumulate_transitive_config_files needs to check for dep in deps if ConfigFiles in dep
Source_attr = ['tars', 'deps', 'runtime_deps', 'exports',]
_c_sources_ext = ['c', 'i']
_assembly_types = ['S', 's']
_cpp_sources_ext = ['cc', 'cp', 'cxx', 'cpp', 'CPP', 'c++', 'C', 'ii', 'hpp']
_link_ext = ['.o', '.pic.o']
instrumentable_source_ext = _c_sources_ext + _cpp_sources_ext
_source_ext = _c_sources_ext + _cpp_sources_ext + _assembly_types
Compile_rules_list = [
    "cc_library",
    "cc_binary",
    "cc_test",
    "cc_inc_library",
    "cc_proto_library",
]

CollecScriptHeader='''#!/bin/sh
[ -z "$BUILD_WORKSPACE_DIRECTORY" ] && PRJROOT=$1 || PRJROOT=$BUILD_WORKSPACE_DIRECTORY
if [ -z "$PRJROOT" ]; then echo 'Error:\tProject root dir not found\n\tPlease add path as first argument or set BUILD_WORKSPACE_DIRECTORY'; exit 1; fi
cd "$PRJROOT" || exit
PRJNAME=$(basename -- "$PRJROOT")
BLDDIR=bazel-$PRJNAME
if [ -d "$BLDDIR" ]; then echo Found project root: "$BLDDIR"; fi;
'''

def _collect_source_files(ctx):
    sources = []
    if hasattr(ctx.rule.files, 'srcs'):
        for fi in ctx.rule.files.srcs:
            if fi.extension in _source_ext:
                sources.append(fi)
    if hasattr(ctx.rule.files, 'hdrs'):
        for fi in ctx.rule.files.hdrs:
            if fi.extension in _source_ext:
                sources.append(fi)
    return sources
    
def _collect_output_files(target):
    if OutputGroupInfo in target and hasattr(target[OutputGroupInfo], 'compilation_outputs'):
        return target[OutputGroupInfo].compilation_outputs.to_list()
    return []

def _find_matching_source_file(source_files, output_file):
    for temp in source_files:
        if (
            (temp.basename.startswith(output_file.basename[0:output_file.basename.find('.pic.o')])
            or temp.basename.startswith(output_file.basename[0:output_file.basename.find('.o')]))
           and output_file.basename[0:output_file.basename.find('.')] == temp.basename[0:temp.basename.find('.')]
           or output_file.basename.endswith('.a')
            # or (output_file.basename.endswith('.a')
            #     and temp.basename[3:].startswith(output_file.basename[0:output_file.basename.find('.o')]))
            ):
            # print("\nsource: {}\noutput: {}".format(temp, output_file))
            return temp
    # print("\nsource: None\noutput: {}".format(output_file))
    return None
    
def _find_compilation_fragments_for_cc_proto_library(target):
    srcs = [f for f in target.files.to_list() if f.extension in _source_ext]
    objs = [f for f in target.files.to_list() if f.extension in ["a"]]
    return srcs, objs

def make_list_for_compliation(ctx, target, declare_file = False):
    out_files = _collect_output_files(target)
    src_files = _collect_source_files(ctx)
    if not src_files and (ctx.rule.kind == "cc_grpc_library" or ctx.rule.kind == "cc_proto_library"):
        src_files, out_files = _find_compilation_fragments_for_cc_proto_library(target)

    tuple_list = []
    if src_files and out_files:
        for out_file in out_files:
            src_file = _find_matching_source_file(src_files, out_file)
            if src_file:
                if declare_file:
                    tuple_list.append((src_file, ctx.actions.declare_file(out_file.path)))
                else:
                    tuple_list.append((src_file, out_file))
                src_files.remove(src_file)

    # if ctx.rule.kind  == 'cc_test':
    #     tuple_list.append((ctx.rule.files.srcs[0],
    #                 ctx.actions.declare_file(ctx.rule.files.srcs[0].path + ".o")))

    return tuple_list
    
def create_compiler_call(target, ctx, src, out, compilation_context):
    # print_ctx_obj(ctx, target)
    cc_toolchain = find_cc_toolchain(ctx)
    feature_configuration = cc_common.configure_features(
        ctx = ctx,
        cc_toolchain = cc_toolchain,
        requested_features = ctx.features,
        unsupported_features = ctx.disabled_features,
    )

    user_compile_flags = ctx.fragments.cpp.copts
    action_name = None
    # should we care about host_[copt|cxxopt|conlyopt]?
    if src.extension in _c_sources_ext:
        action_name = C_COMPILE_ACTION_NAME
        user_compile_flags += ctx.fragments.cpp.conlyopts
    elif src.extension in _cpp_sources_ext or src.extension  in _assembly_types:
        action_name = CPP_COMPILE_ACTION_NAME
        user_compile_flags += ctx.fragments.cpp.cxxopts
    else:
        return None

    user_compile_flags.extend(ctx.rule.attr.copts if "copts" in dir(ctx.rule.attr) else [])
    
    preprocessed_flags = []
    for arg in user_compile_flags:
        arg = arg.replace('\\\"', '\"')
        for key, val in ctx.var.items():
            mkey = "$(" + key + ")"
            if mkey in arg:
                arg = arg.replace(mkey, val)
        preprocessed_flags.append(arg)

    compiler_path = cc_common.get_tool_for_action(
        feature_configuration = feature_configuration,
        action_name = action_name,
    )

    compile_variables = cc_common.create_compile_variables(
        cc_toolchain = cc_toolchain,
        feature_configuration = feature_configuration,
        user_compile_flags = preprocessed_flags,
        # user_compile_flags = preprocessed_flags + ['-H'],
        include_directories = compilation_context.includes,
        quote_include_directories = compilation_context.quote_includes,
        system_include_directories = compilation_context.system_includes,
        framework_include_directories = compilation_context.framework_includes,
        preprocessor_defines = depset(compilation_context.defines.to_list() + compilation_context.local_defines.to_list()),
        thinlto_index = None,
        thinlto_input_bitcode_file = None,
        thinlto_output_object_file = None,
        use_pic = ctx.rule.attr.linkstatic if "linkstatic" in dir(ctx.rule.attr) else False,
        # add_legacy_cxx_options = True,
        source_file = src.path,
        output_file = out.path,
    )
    command_line = cc_common.get_memory_inefficient_command_line(
        feature_configuration = feature_configuration,
        action_name = action_name,
        variables = compile_variables,
    )
    env = cc_common.get_environment_variables(
        feature_configuration = feature_configuration,
        action_name = action_name,
        variables = compile_variables,
    )
    return struct(
            driver_path = compiler_path,
            command = [compiler_path] + command_line,
            input = src,
            output = out,
            env = env,
        )

CompilerConfigurationProvider = provider(fields = ['type', 'empty'])
CoverageTypeProvider = provider(fields = ['type'])
ExistenceOptionProvider = provider(fields = ["type"])
KeyValuePairOptionProvider = provider(fields = ["type", "value"])
RepeatableListOptionProvider = provider(fields = ["entries"])

def _impl_compiler(ctx):
    raw_target = ctx.build_setting_value
    # do not be picky about the target name, the example does a check but I do not care about such things
    return CompilerConfigurationProvider(type = raw_target, empty = (raw_target == ""))


compiler = rule(
    implementation = _impl_compiler,

    # turn this rule into a build setting instead of a regular target by using the build_setting attribute
    # this includes, if one wants to expose it on the command line or not
    # specify that it is a flag by setting flag to True as seen below
    build_setting = config.string(flag = True)
)

def _impl_coverage(ctx):
    raw_target = ctx.build_setting_value
    raw_name = ctx.attr.name
    if raw_target:
        return CoverageTypeProvider(type = "-" + raw_name)
    return CoverageTypeProvider(type = "")

coverage = rule(
    implementation = _impl_coverage,
    build_setting = config.bool(flag = True)
)


def _get_option_builder_name(ctx):
    if ctx.attr.emit_name == "":
        return ctx.attr.name
    else:
        return ctx.attr.emit_name

def _impl_existence_option(ctx):
    """
    An option which is enabled or disabled by its existence on a command line
    """

    if ctx.build_setting_value:
        return ExistenceOptionProvider(type = ctx.attr.prefix + _get_option_builder_name(ctx))
    else:
        return ExistenceOptionProvider(type = "")

existence_option = rule (
    implementation = _impl_existence_option,
    build_setting = config.bool(flag = True),
    attrs = {
        "prefix": attr.string(default="-"),
        "emit_name": attr.string(default = ""),
    },
)

def _impl_string_value_option(ctx):
    """
    Adds support for things like -workspace /path/to/workspace
    """
    return KeyValuePairOptionProvider(type = ctx.attr.prefix + _get_option_builder_name(ctx), value = ctx.build_setting_value)

string_value_option = rule (
    implementation = _impl_string_value_option,
    build_setting = config.string(flag = True),
    attrs = {
        "prefix": attr.string(default="-"),
        "emit_name": attr.string(default = ""),
    },
)

def _impl_repeatable_string_list_option(ctx):
    """
    Adds support for options like -exclude ?a ... -exclude ?b
    """
    the_name = _get_option_builder_name(ctx)
    the_option = ctx.attr.prefix + the_name
    the_list = []
    for value in ctx.build_setting_value:
        the_list += [ the_option, value ]
    return RepeatableListOptionProvider(entries = the_list)

repeatable_string_list_option = rule(
    implementation = _impl_repeatable_string_list_option,
    build_setting = config.string_list(flag = True),
    attrs = {
        "prefix": attr.string(default="-"),
        "emit_name": attr.string(default = ""),
    },
)

WorkspaceLocationProvider = provider(fields=["loc"])

def _impl_workspace_location(ctx):
    return WorkspaceLocationProvider(loc = ctx.build_setting_value)

workspace_option = rule(
    implementation = _impl_workspace_location,
    build_setting = config.string(flag = True),
)

ProjectNameProvider = provider(fields=["title"])

def _impl_project_name(ctx):
    return ProjectNameProvider(title = ctx.build_setting_value)

project_name = rule(
    implementation = _impl_project_name,
    build_setting = config.string(flag = True),
)


def on_cpptest_standard():
    return installation_kind == ":cpptest_standard_installation"

def on_cpptest_professional():
    return installation_kind == ":cpptest_professional_installation"

def on_cpptest_coverage():
    return installation_kind == ":cpptest_coverage_installation"
def generate_eclipse_project_files(ctx, project_name):
   return '''
if [ ! -e "$PRJROOT"/.project ]; then
    sed -e "s!@CPPTEST_PROJECT_NAME@!{6}!g" \\
        "$PRJROOT"/"$BLDDIR"/{0}/integration/bazel/eclipse_project.template > "$PRJROOT"/.project
fi
if [ ! -e "$PRJROOT"/.parasoft ]; then
    sed -e "s!@CPPTEST_PROJECT_NAME@!{6}!g" \\
        -e "s!@CPPTEST_BDF_FILE@!{2}!g" \\
        -e "s!@CPPTEST_C_COMPILER@!{3}!g" \\
        -e "s!@CPPTEST_CPP_COMPILER@!{4}!g" \\
        -e "s!@CPPTEST_LINKER@!{5}!g" \\
        -e "s!@CPPTEST_COMPILER_ID@!{1}!g" \\
        "$BLDDIR"/{0}/integration/bazel/eclipse_parasoft.template > "$PRJROOT"/.parasoft
fi
'''.format(ctx.files._cpptest_root[0].dirname,
        ctx.attr._compiler_config[CompilerConfigurationProvider].type,
        project_name + ".bdf",
        ctx.attr.c_compiler_location,
        ctx.attr.cc_compiler_location,
        ctx.attr.linker_location,
        project_name)

# The following code contains code snippets from bazel/tools/cpp/toolchain_utils.bzl
# (https://github.com/bazelbuild/bazel)
#
# Copyright 2016 The Bazel Authors. All rights reserved.
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#    http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

CPP_TOOLCHAIN_TYPE = "@bazel_tools//tools/cpp:toolchain_type"

def cpptest_find_cpp_toolchain(ctx):
    if hasattr(cc_common, "is_cc_toolchain_resolution_enabled_do_not_use") and cc_common.is_cc_toolchain_resolution_enabled_do_not_use(ctx = ctx):
        if not CPP_TOOLCHAIN_TYPE in ctx.toolchains:
            fail("In order to use cpptest_find_cpp_toolchain, you must include the '%s' in the toolchains argument to your rule." % CPP_TOOLCHAIN_TYPE)
        toolchain_info = ctx.toolchains[CPP_TOOLCHAIN_TYPE]
        if toolchain_info == None:
            # no cpp toolchain was found, so report an error
            fail("unable to find a CC toolchain using toolchain resolution. Target: %s, Platform: %s, Exec platform: %s" % 
                 (ctx.label, ctx.fragments.platform.platform, ctx.fragments.platform.host_platform))
        if hasattr(toolchain_info, "cc_provider_in_toolchain") and hasattr(toolchain_info, "cc"):
            return toolchain_info.cc
        return toolchain_info

    # Fall back to the legacy implicit attribute lookup.
    if hasattr(ctx.attr, "_cc_toolchain"):
        return ctx.attr._cc_toolchain[cc_common.CcToolchainInfo]

    # We didn't find anything.
    fail("In order to use cpptest_find_cpp_toolchain, you must define the '_cc_toolchain' attribute on your rule or aspect.")
