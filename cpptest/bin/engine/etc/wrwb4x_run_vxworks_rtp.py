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
import windriver.utils.utils as wrutils


class EndProcessListener:

    def __init__(self, expectedProcessId):
        self.expectedProcessId = expectedProcessId
        self.processId = 0
        self.exitCode = None
        self.isFinished = False

    def exited(self, processId, exitCode):
        if (not self.processId) or (self.processId == processId):
            self.isFinished = True
            self.exitCode = exitCode


def execute(targetId, rtp, args):
    temporaryKernelEmptyFile = tempfile.NamedTemporaryFile()

    connected = gdb.execute('target connect vxworks7:' + targetId
                            + ' -kernel ' + temporaryKernelEmptyFile.name
                            + ' -timeout 10', False, True)
    match = re.search('Connected to ', connected)
    if match is None:
        print("[ERROR] Cannot connect to " + targetId, file=sys.stderr)
        sys.exit(1)

    gdb.execute('attach Kernel')
    created = gdb.execute('rtp create ' + rtp + args, False, True)
    match = re.search('RTP created: id = (?P<rtpId>[^,]+),', created)

    tcfId = None
    if match is not None:
        rtpId = match.group('rtpId')
        tcfId = wrdbgutils.targetIDToTcfID(rtpId)
        if tcfId == rtpId:
            tcfId = None
    else:
        print("[ERROR] Cannot create RTP process", file=sys.stderr)
        sys.exit(1)

    prcsvc = wrtcfutils.getService('Processes')
    if not prcsvc:
        print("[ERROR] Cannot obtain Processes service", file=sys.stderr)
        sys.exit(1)

    listener = EndProcessListener(tcfId)
    prcsvc.addListener(listener)

    gdb.execute('detach')

    while not listener.isFinished:
        time.sleep(1)


def main():
    parser = argparse.ArgumentParser(description='RTP runner')
    parser.add_argument('--target', required=True, help='Target address.')
    parser.add_argument('rtp', help='RTP to run.')
    parser.add_argument(
        'rtpargs',
        nargs=argparse.REMAINDER,
        help='Arguments for the RTP (if any).')

    args = parser.parse_args()

    target = args.target
    rtp = wrutils.fullpath(args.rtp)

    rtpargs = ''
    for rtparg in args.rtpargs:
        if ' ' in rtparg:
            rtpargs += ' "' + rtparg + '"'
        else:
            rtpargs += ' ' + rtparg

    execute(target, rtp, rtpargs)


try:
    main()
finally:
    gdb.execute('target disconnect')
