set breakpoint pending on
thbreak Excep_BRK
commands
    quit
end
break cpptestInternalFlushBuffer
commands
    silent
    if stream.bytesStored > 0
        if stream.fileType == 'c'
            append binary memory cpptest_results.clog stream.buff stream.buff + stream.bytesStored
        end
        if stream.fileType == 't'
            append binary memory cpptest_results.tlog stream.buff stream.buff + stream.bytesStored
        end
    end
    # Disable all break points (including test cases) and enable the first two we added
    disable
    enable 1
    enable 2
    continue
end
