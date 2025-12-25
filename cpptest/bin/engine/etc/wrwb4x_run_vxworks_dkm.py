#!/usr/bin/env python

from __future__ import print_function

import argparse
import gdb
import time
import re
import sys
import tempfile

import windriver.shells.wrdbg.utils.utils as wrdbgutils
import windriver.tcf.utils.utils as wrtcfutils
import windriver.tcf.apis.processes as prcapis
import windriver.utils.utils as wrutils

def findTaskId(parentId, taskId):  # NOQA: C901

    try:
        if parentId:
            targetOSID = wrdbgutils.getTargetID(parentId)
            if taskId == targetOSID:
                return True

        childIDs = list(prcapis.list(parentId))
        for childId in childIDs:
            if findTaskId(childId, taskId):
                return True
    except Exception:
        return False

    return False


def execute(targetid, dkm, entry, args):
    temporaryKernelEmptyFile = tempfile.NamedTemporaryFile()

    connected = gdb.execute('target connect vxworks7:' + targetid
                            + ' -kernel ' + temporaryKernelEmptyFile.name
                            + ' -timeout 10', False, True)
    match = re.search('Connected to ', connected)
    if match is None:
        print("[ERROR] Cannot connect to " + targetid, file=sys.stderr)
        sys.exit(1)

    gdb.execute('attach Kernel')
    loaded = gdb.execute('module load ' + dkm, False, True)
    match = re.search('Module id = ', loaded)
    if match is None:
        print("[ERROR] Cannot load module " + dkm, file=sys.stderr)
        sys.exit(1)

    created = gdb.execute('task create ' + entry + args, False, True)
    match = re.search('Kernel task created: id = (?P<taskId>\\S+),', created)

    taskId = None
    if match is not None:
        taskId = match.group('taskId')
    else:
        print("[ERROR] Cannot create task", file=sys.stderr)
        sys.exit(1)

    gdb.execute('detach')

    while findTaskId(None, taskId):
        time.sleep(1)

    gdb.execute('module unload ' + dkm, False, True)


def main():
    parser = argparse.ArgumentParser(description='DKM entry runner')
    parser.add_argument('--target', required=True, help='Target address.')
    parser.add_argument('--dkm', required=True, help='DKM to load.')
    parser.add_argument('entry', help='Entry point.')
    parser.add_argument(
        'entryargs',
        nargs=argparse.REMAINDER,
        help='Arguments for the entry (if any).')

    args = parser.parse_args()

    target = args.target
    dkm = wrutils.fullpath(args.dkm)
    entry = args.entry

    entryargs = ''
    for entryarg in args.entryargs:
        if ' ' in entryarg:
            entryargs += ' "' + entryarg + '"'
        else:
            entryargs += ' ' + entryarg

    execute(target, dkm, entry, entryargs)


try:
    main()
finally:
    gdb.execute('target disconnect')
