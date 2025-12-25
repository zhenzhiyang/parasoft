from __future__ import print_function
from workspace import WorkspaceFileKinds, Summary

import os
import sys
import zipfile


workspace_dir = sys.argv[1]
verbose = (len(sys.argv) >= 3 and sys.argv[2] == "-v")

INCLUDE_FILES_EXT = (
    WorkspaceFileKinds.OWNER,
    WorkspaceFileKinds.COMMAND,
    WorkspaceFileKinds.PSRC,
    WorkspaceFileKinds.INSTRUMENTED,
    WorkspaceFileKinds.PREPROCESSED,
    WorkspaceFileKinds.LOG,
    WorkspaceFileKinds.STATUS
)

OUTPUT_FILE = "TechnicalSupport_{}.zip"


def find_output_file_name():
    idx = 0
    fname = OUTPUT_FILE.format(idx)
    while os.path.isfile(fname):
        idx += 1
        fname = OUTPUT_FILE.format(idx)
    return fname


def file_iter(dir_):
    for root, _dirs, files in os.walk(dir_):
        for f in [
            ff for ff in files if ff.endswith(INCLUDE_FILES_EXT)
        ]:
            yield root, f


def print_owner(root, file_):
    with open(os.path.join(root, file_)) as input_:
        lines = input_.readlines()
        if len(lines) > 0:
            print(
                "Collecting data for '{}'... done.".format(lines[0])
            )


def zipdir(path, base_dir, zipf):
    # zipf is zipfile handle
    for root, file_ in file_iter(base_dir):
        if file_ == ".owner":
            print_owner(root, file_)
        file_path = os.path.join(root, file_)
        zipf.write(file_path, os.path.relpath(file_path, path))


def main():
    print("Creating technical support archive - collecting workspace data...")
    summary = Summary(workspace_dir)
    summary.check_workspace_dirs()
    output_file_name = find_output_file_name()
    with zipfile.ZipFile(output_file_name, "w", zipfile.ZIP_DEFLATED) as zipf:
        zipdir(workspace_dir, summary.baseDir, zipf)
    print("Workspace data collected.")
    print()
    print("Scanning workspace directory '{}'... ".format(summary.baseDir), end='')
    summary.scan()
    print("done.")
    print()
    summary.emit(verbose)
    print()
    print("Technical support archive created: '{}'.".format(output_file_name))


if __name__ == "__main__":
    main()
