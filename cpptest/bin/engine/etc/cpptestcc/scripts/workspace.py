from __future__ import print_function
from collections import defaultdict

import os
import sys
import os.path


class WorkspaceFileKinds:
    OWNER = ".owner"
    COMMAND = ".cmd"
    PSRC = ".psrc"
    INSTRUMENTED = ".instr"
    PREPROCESSED = ".prep"
    LOG = ".log"
    STATUS = ".status"
    STDOUTERR = ".err"
    MAP = ".map"


class StatusPhases:
    XHARNESS = "xharness"
    COMPILER_FIRST = "compiler"
    COMPILER_FALLBACK = "compiler.fallback"
    PREPROCESS = "preprocess"


def get_owner(d):
    owner = None
    with open(os.path.join(d, WorkspaceFileKinds.OWNER)) as owner_file:
        lines = owner_file.readlines()
        if len(lines) > 0:
            owner = lines[0]
    return owner


def get_status(f):
    ret = {}
    with open(f) as status_file:
        for line in status_file:
            key, val = line.partition("=")[::2]
            if key != line:
                ret[key.strip()] = val.strip()
    return ret


class Summary:
    CPPTEST_WORKSPACE_DIR_NAME = ".cpptest"
    CPPTESTCC_WORKSPACE_DIR_NAME = "cpptestcc"

    def __init__(self, workspace_dir):
        self.workspaceDir = workspace_dir
        self.baseDir = os.path.normpath(
            os.path.join(self.workspaceDir,
                         self.CPPTEST_WORKSPACE_DIR_NAME,
                         self.CPPTESTCC_WORKSPACE_DIR_NAME))
        self.workspaceState = None

    class FileData:
        def __init__(self, d, s):
            self.dir = d
            self.status = s

        def phase_successful(self, ph):
            return ph in self.status and self.status[ph] == "0"

        def phase_failed(self, ph):
            return ph in self.status and self.status[ph] != "0"

        def phase_absent_or_failed(self, ph):
            return ph not in self.status or self.status[ph] != "0"

        def phase_present(self, ph):
            return ph in self.status

        def phase_absent(self, ph):
            return ph not in self.status

        def xharness_recovered(self):
            return (self.phase_failed(StatusPhases.XHARNESS) and
                    self.phase_successful(StatusPhases.COMPILER_FIRST))

        def xharness_not_recovered(self):
            return (self.phase_failed(StatusPhases.XHARNESS) and
                    self.phase_absent(StatusPhases.COMPILER_FIRST))

        def compiler_recovered(self):
            return (self.phase_successful(StatusPhases.XHARNESS) and
                    self.phase_successful(StatusPhases.COMPILER_FALLBACK))

        def compiler_not_recovered(self):
            return (self.phase_failed(StatusPhases.COMPILER_FIRST) and
                    self.phase_absent_or_failed(StatusPhases.COMPILER_FALLBACK))

    def check_workspace_dirs(self, newline=False):
        if not os.path.isdir(self.baseDir):
            if newline:
                print()
            print("Coverage data directory '{}' does not exist!".format(self.baseDir))
            sys.exit()

    def scan(self):
        self.workspaceState = defaultdict(list)

        for root, dirs, files in os.walk(self.baseDir):
            if WorkspaceFileKinds.OWNER in files:
                owner = get_owner(root)

                if not owner:
                    continue

                status_files = [f for f in files if f.endswith(WorkspaceFileKinds.STATUS)]

                if not status_files:
                    continue

                status = get_status(os.path.join(root, status_files[0]))

                file_data = self.FileData(root, status)

                self.workspaceState[owner].append(file_data)

    def srcs_with_data(self):
        return self.workspaceState

    def srcs_with_multiple_data(self):
        return {f: v for f, v in self.workspaceState.items() if len(v) > 1}

    def problems_for_files(self, predicate):
        f_and_problems = ((f, filter(predicate, v))
                          for f, v in self.workspaceState.items())

        return {f: problems for f, problems in f_and_problems
                if problems}

    def problems(self, problems_for_files):
        return [fd for vp in problems_for_files.values() for fd in vp]

    def emit_file_list(self, data_for_files, header=None):
        if data_for_files:
            if header:
                print("  {}".format(header))
            for f, vp in data_for_files.items():
                if vp:
                    print("  {}".format(f), end='')
                    number_of_variants_with_problems = len(vp)
                    if number_of_variants_with_problems > 1:
                        print(" ({})".format(number_of_variants_with_problems))
                    else:
                        print()
            print()

    def emit(self, verbose=False):
        print("Workspace data summary:")
        print()

        srcs_with_data = self.srcs_with_data()

        print("Total source files: {}".format(len(srcs_with_data.keys())))

        if verbose:
            self.emit_file_list(srcs_with_data)

        xharness_problems_not_recovered = self.problems_for_files(self.FileData.xharness_not_recovered)
        compiler_problems_not_recovered = self.problems_for_files(self.FileData.compiler_not_recovered)

        number_of_problems_not_recovered = (len(self.problems(xharness_problems_not_recovered)) +
                                            len(self.problems(compiler_problems_not_recovered)))

        print("Errors: {}".format(number_of_problems_not_recovered))

        if verbose:
            self.emit_file_list(xharness_problems_not_recovered,
                                "Instrumentation error:")
            self.emit_file_list(compiler_problems_not_recovered,
                                "Compilation error:")
            if number_of_problems_not_recovered == 0:
                print()

        xharness_problems_recovered = self.problems_for_files(self.FileData.xharness_recovered)
        compiler_problems_recovered = self.problems_for_files(self.FileData.compiler_recovered)
        srcs_with_multiple_data = self.srcs_with_multiple_data()

        number_of_problems_recovered = (len(srcs_with_multiple_data.keys()) +
                                        len(self.problems(xharness_problems_recovered)) +
                                        len(self.problems(compiler_problems_recovered)))

        print("Warnings: {}".format(number_of_problems_recovered))

        if verbose:
            self.emit_file_list(xharness_problems_recovered,
                                "Coverage disabled due to instrumentation error:")
            self.emit_file_list(compiler_problems_recovered,
                                "Coverage disabled due to compilation error:")
            if srcs_with_multiple_data.keys():
                print("  Source files with multiple variants:")
                for f, v in srcs_with_multiple_data.items():
                    print("  {}".format(f))
                    for fd in v:
                        print("    {}".format(fd.dir))

        if not verbose:
            print()
            print("Use '-status-verbose' to display more detailed information.")
