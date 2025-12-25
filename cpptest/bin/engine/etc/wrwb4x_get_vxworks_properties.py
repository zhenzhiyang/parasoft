#!/usr/bin/env python

from __future__ import print_function

import argparse
import gdb
import os.path
import platform
import re
import sys
import tempfile

import windriver.tcf.apis.filesystem as wr_fsapi
import windriver.tcf.apis.processes as prcapis
import windriver.tcf.apis.runcontrol as rcapis
import windriver.tcf.apis.utils.exceptions as wrapiexc
import windriver.tcf.apis.wr_hostfs as wr_hostfsapi
import windriver.tcf.apis.wr_module as wrmapi
import windriver.tcf.services.wr_hostfs as wr_hostfssvc
import windriver.shells.wrdbg.utils.runcontrol as rcutils

gTargetId = None
gConnected = False

def normalizePath(path):
    return os.path.normcase(os.path.abspath(path))

def connectToTarget(targetid):
    temporaryKernelEmptyFile = tempfile.NamedTemporaryFile()
    connected = gdb.execute('target connect vxworks7:' + targetid
                            + ' -kernel ' + temporaryKernelEmptyFile.name
                            + ' -timeout 10', False, True)
    match = re.search('Connected to ', connected)
    if match is None:
        print("[ERROR] Cannot connect to %s" % targetid, file=sys.stderr)
        sys.exit(1)

def disconnectFromTarget():
    gdb.execute('target disconnect')

def connectWithTargetIfNotYetConnected():
    global gConnected, gTargetId

    if not gConnected:
        connectToTarget(gTargetId)
        gConnected = True

def disconnectFromTargetIfConnected():
    global gConnected

    if gConnected:
        disconnectFromTarget()
        gConnected = False

def collectPassFSMounts(mounts):
    connectWithTargetIfNotYetConnected()
    try:
        fileAttrs = wr_fsapi.stat("host:")
        if fileAttrs.isDirectory():
            mounts.append(("host:", ""))
    except Exception:
        pass
    
    try:
        fileAttrs = wr_fsapi.stat("%s:" % platform.node())
        if fileAttrs.isDirectory():
            mounts.append(("%s:" % platform.node(), ""))
    except Exception:
        pass

def collectHostFSMounts(mounts):
    connectWithTargetIfNotYetConnected()
    devicesList = wr_hostfsapi.list()
    if devicesList is not None and (len(devicesList) > 0):
        for device in devicesList:
            devProp = wr_hostfsapi.properties(device)
            mntPointList = wr_hostfsapi.list(device)
            if mntPointList is not None and (len(mntPointList) > 0):
                for mnt in mntPointList:
                    mntProp = wr_hostfsapi.properties(mnt)
                    if mntProp[wr_hostfssvc.PROP_MNT_RD_ONLY] == False:
                        targetPath = mntProp[wr_hostfssvc.PROP_TARGET_PATH]
                        hostPath = mntProp[wr_hostfssvc.PROP_ROOT_PATH]
                        mounts.append((targetPath, hostPath))


def collectMounts(mounts, customMounts):
    if customMounts is not None and customMounts != "":
        mountArray = customMounts.split(";")
        for mount in mountArray:
            mountPaths = mount.split("=", 1)
            if (len(mountPaths) != 2):
                print("[ERROR] Invalid mount %s" % mount, file=sys.stderr)
                print("[ERROR] Mounts syntax: <target-path>=<host-path>", file=sys.stderr)
            else:
                mounts.append((mountPaths[0], mountPaths[1]))
    else:
        collectPassFSMounts(mounts)
        collectHostFSMounts(mounts)

def mapDirectory(mounts, pathToMap):
    pathToMap = normalizePath(pathToMap)
    for targetPath, hostPath in mounts:
        if hostPath != "":
            hostPath = normalizePath(hostPath)
        if pathToMap.startswith(hostPath):
            return (pathToMap.replace(hostPath, targetPath, 1), targetPath, hostPath)
    return (None, None, None)



def findKernelImageFile(ctxId):
    connectWithTargetIfNotYetConnected()
    try:
        contextIds = prcapis.list(ctxId)
    except wrapiexc.ServiceUnavailableError:
        contextIds = rcapis.list(ctxId)
    except Exception:
        return None

    for contextId in contextIds:
        try:
            modules = wrmapi.list(contextId)
            props = wrmapi.properties(modules)
            for prop in props:
                if prop.isKernelImage():
                    return prop.getModuleFile()
        except Exception:
            # probably not a process context
            pass
        
        kernelImageFile = findKernelImageFile(contextId)
        if kernelImageFile is not None:
            return kernelImageFile

    return None




def main():
    global gTargetId

    parser = argparse.ArgumentParser(description='VxWorks utility')
    parser.add_argument('--target', help='Target address.')
    parser.add_argument('--mounts', help='Additional mounts.')
    parser.add_argument('--host_logs_dir', help='Path on host.')
    parser.add_argument('--target_logs_dir', help='Path on target.')
    parser.add_argument('--kernel_image', help='Path to a VxWorks image.')
    parser.add_argument('--out', help='Output file.')

    args = parser.parse_args()

    gTargetId = args.target
    customMounts = args.mounts
    hostLogsDir = args.host_logs_dir
    targetLogsDir = args.target_logs_dir
    kernelImage = args.kernel_image
    outFileName = args.out
    targetMountPath = None
    hostMountPath = None

    if kernelImage == "":
        kernelImage = findKernelImageFile(None)
        if kernelImage is None:
            print("")
            print("[WARNING] Cannot detect path to VxWorks image")
            print("[WARNING] Please review your test configuration.")

    if (kernelImage is not None) and (not os.path.isfile(kernelImage)):
        print("")
        print("[WARNING] Invalid path to VxWorks image: %s" % kernelImage)
        print("[WARNING] Please review your test configuration.")
        kernelImage = ""

    if (targetLogsDir == "") and hostLogsDir is not None:
        mounts = []
        collectMounts(mounts, customMounts)
        (targetLogsDir, targetMountPath, hostMountPath) = mapDirectory(mounts, hostLogsDir);
        if targetLogsDir is None:
            print("[ERROR] Cannot map host path %s" % hostLogsDir, file=sys.stderr)
            print("[ERROR] Available target-host path mappings:", file=sys.stderr)
            for targetPath, hostPath in mounts:
                print("[ERROR]     %s=%s" % (targetPath, hostPath), file=sys.stderr)
            print("[ERROR] Please review your test configuration.", file=sys.stderr)
            sys.exit(1)
        else:
            targetLogsDir = targetLogsDir.replace("\\", "/")

    if outFileName is not None:
        try:
            with open(outFileName, "w") as outFile:
                if targetLogsDir is not None:
                    print("target_logs_directory=%s" % targetLogsDir, file=outFile)
                if kernelImage is not None:
                    print("kernel_image=%s" % kernelImage, file=outFile)

        except IOError:
            print("Error: Cannot write to %s" % outFileName, file=sys.stderr)
            sys.exit(1)

    print("")
    print("")
    print("Target properites:")
    if targetLogsDir is not None:
        print("Test execution logs directory (on target): %s" % targetLogsDir)
    if (targetMountPath is not None) and (hostMountPath is not None):
        print("Target-host path mapping: %s=%s" % (targetMountPath, hostMountPath))
    if kernelImage is not None:
        print("Path to VxWorks image: %s" % kernelImage)
    print("")

try:
    main()
finally:
    disconnectFromTargetIfConnected()

