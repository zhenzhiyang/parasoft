/**
 * @CCS4xConnector.js - This script mimics Texas Instruments' load6x stand-alone
 * simulator base functionality but will work with any TI target (HW or
 * Simulator) that is supported by Debug Server Scripting.
 *
 * This script contains code snippets from the TI Code Composer Studio
 * scripting examples.
 * 
 * Copyright (C) 1995-2019, Texas Instruments Incorporated
 */

var debugServer = null;
var isDebugServer = false;

// Run loadti.
testEnv = {};
CCSConnector();

/**
 * Load data from file(s) on host to target memory.
 *
 * @param {dssScriptEnv} DSS Scripting Environment object.
 * @param {debugSession} Debug Session object.
 * @param {loadRaw} Array of strings, where each string describes a raw file to
 * memory transfer.
 * @param {loadDat} Array of strings, where each string describes a text-based
 * file to memory transfer.
 */
function memLoad(dssScriptEnv, debugSession, loadRaw, loadDat)
{
    var errCode = 0;
    var xferNum = 0;

    if (loadRaw.length > 0) {
        for (xferNum = 0; xferNum < loadRaw.length; xferNum++) {
            errCode = loadRawData(dssScriptEnv, debugSession, loadRaw[xferNum]);
        }
    }

    if (loadDat.length > 0) {
        for (xferNum = 0; xferNum < loadDat.length; xferNum++) {
            errCode = loadDatData(dssScriptEnv, debugSession, loadDat[xferNum]);
        }
    }

    return errCode;
}

/**
 * Checks host OS and then configures the Debug Server accordingly for the
 * configuration specified.
 
 * @param {config} configuration file used to configure Debug Server.
 * @param {dssScriptEnv} DSS Scripting Environment object.
 */
function configureDebugServer(config, dssScriptEnv)
{
    errCode = 0;

    if (java.lang.System.getProperty("os.name").contains("Windows") || java.lang.System.getProperty("os.name").contains("Linux")) {
        debugServer = dssScriptEnv.getServer("DebugServer.1");
        isDebugServer = true;

        // Do DSS Linux XPCOM specific setup.
        try {
            debugServer.setConfig(config);
        }
        catch (ex) {
            errCode = getErrorCode(ex);
            dssScriptEnv.traceWrite("Error code #" + errCode + ", could not import configuration " + config +
                    "\nAborting!");
        }
    }
    else {
        dssScriptEnv.traceWrite("Unknown OS: " + System.getProperty("os.name"));
        errCode = 1;
    }

    return errCode;
}


/**
 * Send message to the console and log (if logging is enabled)
 * @param {String} The string to output to the console/log.
 */
function printTrace(string)
{
    if (!testEnv.quietMode) {
        dssScriptEnv.traceWrite(string);
    }
}

/**
 * Get error code from the given exception.
 * @param {exception} The exception from which to get the error code.
 */
function getErrorCode(exception)
{
    var ex2 = exception.javaException;

    if (ex2 instanceof Packages.com.ti.ccstudio.scripting.environment.ScriptingException) {
        return ex2.getErrorID();
    }
    return 0;
}

/**
 * This function is called to perform some clean up before exiting (or
 * aborting) the script. It assumes that the the scripting environment and
 * debug and profile servers have been created.
 */
function quit(retVal)
{

    if (isDebugSession) {
        // Close debug session.
        debugSession.terminate();
    }

    if (isDebugServer) {
        debugServer.stop();
    }

    date = new Date();
    printTrace("\nEND: " + date.toTimeString());

    if (testEnv.logFile != null) {
        // Close log.
        dssScriptEnv.traceEnd();
    }

    delete testEnv;

    // Terminate JVM and return main return value.
    java.lang.System.exit(retVal);
}

/**
 * Get arguments from command-line.
 */
function getArgs()
{
    var argCt = 0;
    var argvNum = 1;

    arguments = this.arguments;

    testEnv.timeoutValue = -1;   // set default script timeout to infinite

    testEnv.initBss = false;
    testEnv.initBssValue = 0;

    testEnv.onlyLoad = false;
    testEnv.quietMode = false;
    testEnv.resetTarget = false;
    testEnv.verboseMode = false;

    testEnv.cioFile = null;
    testEnv.dssPath = "";
    testEnv.loadtiPath = "";
    testEnv.loadDat = [];
    testEnv.loadRaw = [];
    testEnv.noProfile = false;
    testEnv.logFile = null;
    testEnv.outFiles = null;
    testEnv.stopAtSymbol = "";
    testEnv.saveDat = [];
    testEnv.saveRaw = [];
    testEnv.setupCfgFile = null;

    // pull all the ARGV arguments off command line
    testEnv.argvArgs = [];

    // If no arguments were passed to the script, then print help and exit.
    if (arguments.length == 0) {
        exitWithHelp();
    }

    // Split arguments containing '=' into multiple arguments. This is needed because on Windows the arguments array
    // is already broken up in this manner, but on Linux it is not.
    var args2 = [];
    for (var i = 0; i < arguments.length; ++i) {
        splitArgs = arguments[i].split("=");
        args2 = args2.concat(splitArgs);
    }
    arguments = args2;

    // If any option files have been provided, then parse and insert their contents into "arguments".
    for (var i = 0; i < arguments.length; ++i) {
        if (arguments[i] == "-@" || arguments[i] == "--options-file" || arguments[i] == "--options_file") {
            // Open the options file.
            var fr = new java.io.FileReader(arguments[i+1]);
            var reader = new java.io.BufferedReader(fr);

            // Remove the option file argument from "arguments"
            arguments.splice(i, 2);

            // Create and setup the parser.
            var st = new java.io.StreamTokenizer(reader);
            st.ordinaryChars(33, 33); // "!"
            st.wordChars(33, 33);
            st.ordinaryChars(35, 38); // "#" -> "&"
            st.wordChars(35, 38);
            st.ordinaryChars(40, 60); // "(" -> "<"
            st.wordChars(40, 60);
            st.ordinaryChars(62, 64); // ">" -> "@"
            st.wordChars(62, 64);
            st.ordinaryChars(91, 96); // "[" -> "`"
            st.wordChars(91, 96);
            st.ordinaryChars(123, 126); // "{" -> "~"
            st.wordChars(123, 126);

            // Parse and insert the option file's contents into "arguments".
            var ttype;
            var j = i;
            while ((ttype = st.nextToken()) != java.io.StreamTokenizer.TT_EOF) {
                if (ttype == java.io.StreamTokenizer.TT_WORD || ttype == 34 || ttype == 39) {
                    var s = st.sval;
                    arguments.splice(j++, 0, s);
                }
            }

            reader.close();
            --i;
        }
    }

    // Check if the deprecated --out-file option is being used.
    var usingOutfileOption = false;
    for (var i = 0; i < arguments.length; ++i) {
        if (arguments[i] == "-o" || arguments[i] == "--out-file" || arguments[i] == "--out_file"
                || arguments[i] == "--out-files" || arguments[i] == "--out_files") {
            usingOutfileOption = true;
            break;
        }
    }

    // Parse arguments passed to script.
    while (argCt < arguments.length) {
        // if an option, get the option
        if (arguments[argCt].match(/^-(.*)/)) {
            ++argCt;

            switch(RegExp.$1) {
                case "b":
                    case "-init-bss-section":
                    case "-init_bss_section":
                    testEnv.initBss = true;
                if (argCt != arguments.length) {
                    var n = parseInt(arguments[argCt]);
                    if (isFinite(n)) {
                        testEnv.initBssValue = n;
                        ++argCt;
                    }
                }
                break;
                case "c":
                    case "-cfg-file":
                    case "-cfg_file":
                    if (argCt == arguments.length || arguments[argCt].substr(0, 1) == "-") {
                        exitWithArgError("Invalid use of option `" + arguments[argCt-1] + "', argument expected");
                    }
                testEnv.setupCfgFile = arguments[argCt++];
                break;
                case "h":
                    case "-help":
                    exitWithHelp();
                break;
                case "l":
                    case "-load":
                    testEnv.onlyLoad = true;
                break;
                case "mlr":
                    case "-mem-load-raw":
                    case "-mem_load_raw":
                    if (argCt == arguments.length || arguments[argCt].substr(0, 1) == "-") {
                        exitWithArgError("Invalid use of option `" + arguments[argCt-1] + "', argument expected");
                    }
                testEnv.loadRaw[testEnv.loadRaw.length] = arguments[argCt++];
                break;
                case "mld":
                    case "-mem-load-dat":
                    case "-mem_load_dat":
                    if (argCt == arguments.length || arguments[argCt].substr(0, 1) == "-") {
                        exitWithArgError("Invalid use of option `" + arguments[argCt-1] + "', argument expected");
                    }
                testEnv.loadDat[testEnv.loadDat.length] = arguments[argCt++];
                break;
                case "msr":
                    case "-mem-save-raw":
                    case "-mem_save_raw":
                    if (argCt == arguments.length || arguments[argCt].substr(0, 1) == "-") {
                        exitWithArgError("Invalid use of option `" + arguments[argCt-1] + "', argument expected");
                    }
                testEnv.saveRaw[testEnv.saveRaw.length] = arguments[argCt++];
                break;
                case "msd":
                    case "-mem-save-dat":
                    case "-mem_save_dat":
                    if (argCt == arguments.length || arguments[argCt].substr(0, 1) == "-") {
                        exitWithArgError("Invalid use of option `" + arguments[argCt-1] + "', argument expected");
                    }
                testEnv.saveDat[testEnv.saveDat.length] = arguments[argCt++];
                break;
                case "n":
                    case "-no-profile":                     
                    case "-no_profile":                     
                    testEnv.noProfile = true;
                break;                                     
                case "o":
                    case "-out-file":
                    case "-out_file":
                    case "-out-files":
                    case "-out_files":
                    if (argCt == arguments.length || arguments[argCt].substr(0, 1) == "-") {
                        exitWithArgError("Invalid use of option `" + arguments[argCt-1] + "', argument expected");
                    }
                testEnv.outFiles = arguments[argCt++];
                break;
                case "p":
                    case "-stop-at-symbol":
                    if (argCt == arguments.length || arguments[argCt].substr(0, 1) == "-") {
                        exitWithArgError("Invalid use of option `" + arguments[argCt-1] + "', argument expected");
                    }
                testEnv.stopAtSymbol = arguments[argCt++];
                break;
                case "q":
                    case "-quiet":
                    testEnv.quietMode = true;
                break;
                case "r":
                    case "-reset":
                    testEnv.resetTarget = true;
                break;
                case "s":
                    case "-stdout-file":
                    case "-stdout_file":
                    if (argCt == arguments.length || arguments[argCt].substr(0, 1) == "-") {
                        exitWithArgError("Invalid use of option `" + arguments[argCt-1] + "', argument expected");
                    }
                testEnv.cioFile = arguments[argCt++];
                break;
                case "t":
                    case "-timeout":
                    if (argCt == arguments.length || arguments[argCt].substr(0, 1) == "-") {
                        exitWithArgError("Invalid use of option `" + arguments[argCt-1] + "', argument expected");
                    }
                testEnv.timeoutValue = parseInt(arguments[argCt++]);
                break;
                case "v":
                    case "-verbose":
                    testEnv.verboseMode = true;
                break;
                case "x":
                    case "-xml-log":
                    case "-xml_log":
                    if (argCt == arguments.length || arguments[argCt].substr(0, 1) == "-") {
                        exitWithArgError("Invalid use of option `" + arguments[argCt-1] + "', argument expected");
                    }
                testEnv.logFile = arguments[argCt++];
                break;
                default:
                exitWithArgError("Unrecognized option `" + arguments[argCt-1] + "'");
                break;
            }
        }
        else {
            if (usingOutfileOption) {
                // it is a argument to be passed to main
                testEnv.argvArgs[argvNum++] = arguments[argCt++];
            }
            else {
                // it is the outfile list, and all arguments that follow it are arguments to be passed to main

                testEnv.outFiles = arguments[argCt++];

                while (argCt < arguments.length)
                {
                    testEnv.argvArgs[argvNum++] = arguments[argCt++];
                }

                break;
            }
        }
    }
}

/**
 * Print command-line argument error along with correct usage and exit.
 */
function exitWithArgError(message)
{
    print("ERROR: " + message);
    print();

    printHelp();

    delete testEnv;
    java.lang.System.exit(1);
}

/**
 * Print help and exit.
 */
function exitWithHelp()
{
    printHelp();

    delete testEnv;
    java.lang.System.exit(0);
}

/**
 * Print help to console.
 */
function printHelp()
{
    print(
            "Usage: CCS4xConnector.js [OPTION]... [OUT_FILE1[+OUT_FILE2]...] [ARGUMENT]...\n" +
            "Load OUT_FILE executable(s) to TI target and run, passing ARGUMENT(s) to main.\n" +
            "\n" +
            "Mandatory arguments to long options are mandatory for short options too.\n" +
            "Options:\n" +
            "  -b,   --init-bss-section[=VALUE]\n" +
            "  -c,   --cfg-file=CONFIG_FILE\n" +
            "  -h,   --help\n" +
            "  -l,   --load\n" +
            "  -mlr, --mem-load-raw=\"PAGE,ADDR,FILE,TYPE_SIZE,BYTE_SWAP\"\n" +
            "  -mld, --mem-load-dat=\"PAGE,ADDR,FILE,LEN\"\n" +
            "  -msr, --mem-save-raw=\"PAGE,ADDR,FILE,LEN,TYPE_SIZE,BYTE_SWAP\"\n" +
            "  -msd, --mem-save-dat=\"PAGE,ADDR,FILE,LEN,IO_FORMAT,APPEND\"\n" +
            "  -n,   --no-profile\n" +
            "  -q,   --quiet\n" +
            "  -p,   --stop-at-symbol=SYMBOL" +
            "  -r,   --reset\n" +
            "  -s,   --stdout-file=FILE\n" +
            "  -t,   --timeout=VALUE\n" +
            "  -v,   --verbose\n" +
            "  -x,   --xml-log=FILE\n" +
            "  -@,   --options-file=FILE\n");
}

/*
 * Main function.
 */
function CCSConnector()
{
    var inst;

    var errCode = 0;
    var retVal = 0;
    var date = 0;
    var defaultTimeout = -1;

    isDebugServer = false;
    isDebugSession = false;

    getArgs();

    // Create base scripting environment.
    dssScriptEnv = Packages.com.ti.ccstudio.scripting.environment.ScriptingEnvironment.instance();

    // Set overall script timeout value.
    dssScriptEnv.setScriptTimeout(defaultTimeout);

    // Enable logging to a file if specified.
    if (testEnv.logFile != null) {
        // NOTE: Log output folder must already exist.
        try {
            dssScriptEnv.traceBegin(testEnv.logFile, java.lang.System.getenv("LOADTI_PATH").replace("\\", "/") +
                    "/DefaultStylesheet.xsl");
            dssScriptEnv.traceSetFileLevel(Packages.com.ti.ccstudio.scripting.environment.TraceLevel.ALL);
        }
        catch (ex) {
            errCode = getErrorCode(ex);
            dssScriptEnv.traceWrite("Error code #" + errCode + ", failed to enable logging for " + testEnv.logFile +
                    "\nLogging disabled!");
            testEnv.logFile = null;
        }
    }

    // Set console verbosity.
    if (testEnv.verboseMode) {
        dssScriptEnv.traceSetConsoleLevel(Packages.com.ti.ccstudio.scripting.environment.TraceLevel.ALL);
    }

    printTrace("\n***** DSS Generic Loader *****\n");

    date = new Date();
    printTrace("START: " + date.toTimeString() + "\n");

    // Configure the Debug Server.
    if (testEnv.setupCfgFile != null) {
        if (!java.io.File(testEnv.setupCfgFile).exists()) {
            dssScriptEnv.traceWrite("Bad target ("+testEnv.setupCfgFile+") setup configuration file specified. Aborting!");
            quit(1);
        }
        printTrace("Configuring Debug Server for specified target...");

        errCode = configureDebugServer(testEnv.setupCfgFile, dssScriptEnv);
        if (errCode != 0) {
            quit(errCode);
        }

        printTrace("Done");

        // There's no more to do if no outfiles have been provided.
        if (testEnv.outFiles == null) {
            quit(0);
        }
    }
    else {
        dssScriptEnv.traceWrite("No target setup configuration file specified. Aborting!");
        quit(1);
    }

    // Open Debug Server session.
    if (!isDebugServer) {
        debugServer = dssScriptEnv.getServer("DebugServer.1");
        isDebugServer = true;
    }

    debugSession = debugServer.openSession("*", "*");
    isDebugSession = true;


    printTrace("TARGET: " + debugSession.getBoardName());

    printTrace("Connecting to target...");

    // Connect to target. If target is simulator or already connected, a warning will be reported.
    try {
        debugSession.target.connect();
    }
    catch (ex) {
        errCode = getErrorCode(ex);
        dssScriptEnv.traceWrite("Error code #" + errCode + ", could not connect to target!\nAborting!");
        quit(errCode != 0 ? errCode : 1);
    }

    if (testEnv.resetTarget) {
        printTrace("Resetting target...");

        // Reset target.
        try {
            debugSession.target.reset();
        }
        catch (ex) {
            errCode = getErrorCode(ex);
            dssScriptEnv.traceWrite("Error code #" + errCode + ", could reset target!\nAborting!");
            quit(errCode != 0 ? errCode : 1);
        }
    }

    // Load and run each program provided.
    java.lang.System.out.println("testEnv.outFiles: " + testEnv.outFiles);
    var st = new java.util.StringTokenizer(testEnv.outFiles, "+");
    while (st.hasMoreTokens()) {
        var outFile = st.nextToken();
        var filePath = new java.io.File(outFile);
        var outFileName = filePath.getName();
        var address = null;
        var bp2 = null;


        testEnv.argvArgs[0] = outFileName;

        printTrace("Loading " + outFile);

        // Load program and pass arguments to main (if applicable).
        try {
            if (testEnv.initBss) {
                debugSession.memory.setBssInitValue(testEnv.initBssValue);
            }

            if (testEnv.argvArgs.length < 2) {
                debugSession.memory.loadProgram(outFile);
            }
            else {
                debugSession.memory.loadProgram(outFile, testEnv.argvArgs);
            }
        }
        catch (ex) {
            errCode = getErrorCode(ex);
            printTrace("Error code #" + errCode + ", " + outFile + " load failed!\nAborting!");
            quit(errCode != 0 ? errCode : 1);
        }

        printTrace("Done");

        // Load data from the host to target memory (if applicable).
        if ((testEnv.loadRaw.length > 0) || (testEnv.loadDat.length > 0)) {
            printTrace("Loading data to target memory...");

            errCode = memLoad(dssScriptEnv, debugSession, testEnv.loadRaw, testEnv.loadDat);

            if (errCode != 0) {
                printTrace("Memory load failed with errCode: " + errCode);
            }
            else {
                printTrace("Done");
            }
        }

        if (!testEnv.onlyLoad) {
            printTrace("Target running...");

            // Set script timeout value for run API.
            dssScriptEnv.setScriptTimeout(testEnv.timeoutValue);

            if (testEnv.cioFile != null) {
                // Begin CIO logging.
                debugSession.beginCIOLogging(testEnv.cioFile);
            }

            // Run to end of program (or timeout) and return total cycles unless asynch run.
            try {

                if (testEnv.stopAtSymbol != "" && debugSession.symbol.exists(testEnv.stopAtSymbol)) {
                    address = debugSession.symbol.getAddress(testEnv.stopAtSymbol)
                    bp2 = debugSession.breakpoint.add(address)
				}

                printTrace("Interrupt to abort . . .");

                if (!testEnv.noProfile) {
                    var cycles = debugSession.clock.runBenchmark();

                }
                else {
                    debugSession.target.run();
                }
            }
            catch (ex) {
                errCode = getErrorCode(ex);
                if (errCode == 1001) {
                    printTrace(">> OVERALL TIMED OUT");
                    debugSession.target.halt();
                }
                else {
                    dssScriptEnv.traceWrite("Error code #" + errCode +
                            ", error encountered during program execution!\nAborting!");
                    quit(errCode != 0 ? errCode : 1);
                }
            }

            if (testEnv.cioFile != null && !testEnv.asyncRun) {
                // Stop CIO logging.
                debugSession.endCIOLogging();
            }

            // Set script timeout value to default.
            dssScriptEnv.setScriptTimeout(defaultTimeout);

            // Check halt position
            var nPC = debugSession.expression.evaluate("PC")
            if (nPC == address) {
	            printTrace("SUCCESS: Halted at correct location")
            } else {
                printTrace("FAIL: Expected halt at symbol/address: " + testEnv.stopAtSymbol +
                ", actually halted at 0x" + nPC.toString(16))
            }


            if (!testEnv.noProfile) {
                // Print cycle counts unless script timout occured on program execution.
                if (errCode != 1001) {
                    printTrace("NORMAL COMPLETION: " + cycles + " cycles");
                }
            }
        }

        // Save data from target memory to a file on the host (if applicable).
        if ((testEnv.saveRaw.length > 0) || (testEnv.saveDat.length > 0)) {
            // Only dump data if it is not a asynchronous run.
            printTrace("Saving data to file...");
            errCode = memSave(dssScriptEnv, debugSession, testEnv.saveRaw, testEnv.saveDat);
            if (errCode != 0) {
                printTrace("Memory save failed with errCode: " + errCode);
                retVal = errCode;
            }
            else {
                printTrace("Done");
            }
        }
    }

    // End automation.
    quit(retVal);
}

