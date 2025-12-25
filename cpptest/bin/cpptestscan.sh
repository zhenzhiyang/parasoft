#!/bin/sh
#
# Parasoft C/C++test - cpptestscan.sh 10.6.3.20240229B3924 -- Copyright (C) 2024 Parasoft Corporation
#
# C++test utility to scan project information from the build process.
# 

# Default settings
OUTPUT_FILE=${CPPTEST_SCAN_OUTPUT_FILE:="cpptestscan.bdf"}
PROJECT_NAME=${CPPTEST_SCAN_PROJECT_NAME:="NewProject"}
RUN_ORIG_CMD=${CPPTEST_SCAN_RUN_ORIG_CMD:="1"}
CMD_LINE_PREFIX=${CPPTEST_SCAN_CMD_LINE_PREFIX:=}

# Read command line options
# No support for command line options in .sh script.

# Print build info into output file
>> $OUTPUT_FILE echo "------- cpptestscan v.10.6.3.20240229B3924 -------"
>> $OUTPUT_FILE echo "working_dir=`pwd`"
>> $OUTPUT_FILE echo "project_name=$PROJECT_NAME"
for arg in "$@" ; do
>> $OUTPUT_FILE echo "arg=$arg"
done

# Run original command
if [ "1" = "$RUN_ORIG_CMD" ] || [ "on" = "$RUN_ORIG_CMD" ] || [ "yes" = "$RUN_ORIG_CMD" ] ; then
    if [ ".$CMD_LINE_PREFIX" = "." ] ; then
        exec "$@"
    else
        exec "$CMD_LINE_PREFIX" "$@"
    fi
else
    exit 0
fi

