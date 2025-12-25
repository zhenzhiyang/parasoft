from __future__ import print_function
from workspace import Summary

import sys

workspace_dir = sys.argv[1]
verbose = (len(sys.argv) >= 3 and sys.argv[2] == "-v")


def main():
    summary = Summary(workspace_dir)
    print("Scanning workspace directory '{}'... ".format(summary.baseDir), end='')
    summary.check_workspace_dirs(newline=True)
    summary.scan()
    print("done.")
    print()
    summary.emit(verbose)


if __name__ == "__main__":
    main()
