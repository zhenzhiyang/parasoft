/**
 * Simple utility class for synchronization with SocketListener class
 **/

import java.io.*;

public class Synchronize {
	private static String sSyncFile = null;
	private static boolean bFileFound = false;
	private static long lTimeout = 0;
	private static final String _EMPTY_TXT = "";
	private static final String _COMMA_TXT = ", ";
	private static final String _SINGLE_SPACE_TXT = " ";
	private static final String _SIX_SPACES_TXT = "      ";
	private static final String _TABULATURE = "	";
	private static final String _SYNC_FILE_SHORT_OPT_TXT = "-sf";
	private static final String _SYNC_FILE_LONG_OPT_TXT = "--sync_file";
	private static final String _TIMEOUT_SHORT_OPT_TXT = "-to";
	private static final String _TIMEOUT_LONG_OPT_TXT = "--timeout";
	private static final String _MINUS_H_OPT_TXT = "-h";
	private static final String _MINUS_MINUS_H_OPT_TXT = "--h";
	private static final String _MINUS_HELP_OPT_TXT = "-help";
	private static final String _MINUS_MINUS_HELP_OPT_TXT = "--help";
	private static final String _UNKNOWN_ARG_TXT = "Unknown argument: ";
	private static final String _INC_CMD_LINE_TXT = "Incorrect command line";
	private static final String _INC_OPT_FORMAT_TXT = "Incorrect option format";
	private static final String _VERSION_TXT = "version: 1.0";
	private static final String _USAGE_TXT = "Usage: ";
	private static final String _PROGRAM_NAME_TXT = "Synchronize";
	private static final String _JAVA_EXEC_TXT = "java";
	private static final String _LEFT_SQUARE_BRACKET = "[";
	private static final String _RIGHT_SQUARE_BRACKET = "]";
	private static final String _LEFT_BRACKET = "(";
	private static final String _RIGHT_BRACKET = ")";
	private static final String _SYNC_FILE = "filename";
	private static final String _TIMEOUT = "timeout";
	private static final String _SECONDS = "in seconds";

	public static void main( String[] args ){
		try {
			if (!computeCommandLine(args)){
				printHelp();
				return;
			}

			do { 
			    checkFile();
				Thread.sleep(1000);
				if (System.currentTimeMillis() >= lTimeout && lTimeout > 0){
					System.out.println("Timeout reached");
				}
				if (bFileFound){
					System.out.println("Synchronization file found");
				}
			}
			while (!bFileFound && (System.currentTimeMillis() < lTimeout || lTimeout <= 0));
		} catch ( Exception e ) {
			System.out.println( e.getMessage());
			e.printStackTrace();
		}
	}

	private static void checkFile()
	{
		File myFile = null;
		try {
			myFile = new File( sSyncFile );
			if (myFile.exists()){
				bFileFound = true;
				if (!myFile.delete()){
					System.out.println( "The synchronization file could not be deleted!" );
				}
			} else {
				System.out.println( "Waiting..." );
			}
		} catch (SecurityException se) {
			System.out.println( se.getMessage());
		}
	}

	private static boolean computeCommandLine( String[] args )
	throws Exception
	{
		boolean bFirst = true;
		String sCurrentOption = _EMPTY_TXT;
		String[] availableDoubleOptions = new String[] { _SYNC_FILE_SHORT_OPT_TXT, _SYNC_FILE_SHORT_OPT_TXT,
				_TIMEOUT_SHORT_OPT_TXT, _TIMEOUT_LONG_OPT_TXT };
		String[] availableSingleOptions = new String[] { _MINUS_H_OPT_TXT, _MINUS_MINUS_H_OPT_TXT, 
				_MINUS_HELP_OPT_TXT, _MINUS_MINUS_HELP_OPT_TXT };

		if (args.length == 0){
			return false;
		}

		for ( int i = 0 ; i < args.length ; i++ ) {
			if ( bFirst ) {
				boolean bFirstArgInAvailableSet = false;
				for ( int j = 0 ; j < availableDoubleOptions.length ; j++ ) {
					if ( args[i].equals( availableDoubleOptions[j] ) ) {
						bFirstArgInAvailableSet = true;
						sCurrentOption = args[i];
						bFirst = false;
					}
				}
				for ( int j = 0 ; j < availableSingleOptions.length ; j++ ) {
					if ( args[i].equals( availableSingleOptions[j] ) ) {
						bFirstArgInAvailableSet = true;
						sCurrentOption = args[i];
					}
				}

				if ( bFirstArgInAvailableSet && bFirst ) {
					if ( _MINUS_H_OPT_TXT.equals( args[i] ) || _MINUS_MINUS_H_OPT_TXT.equals( args[i] ) || 
							_MINUS_HELP_OPT_TXT.equals( args[i] ) || _MINUS_MINUS_HELP_OPT_TXT.equals( args[i] )) {
						return false;
					}
				} else if ( !bFirstArgInAvailableSet ) {
					OptionsFormatException ofe = new OptionsFormatException(_UNKNOWN_ARG_TXT + args[i]);
					throw ofe;
				}
			} else {
				bFirst = true;
				if ( _SYNC_FILE_SHORT_OPT_TXT.equals( sCurrentOption ) || _SYNC_FILE_LONG_OPT_TXT.equals( sCurrentOption ) ){
					sSyncFile = args[i];
				} else if ( _TIMEOUT_SHORT_OPT_TXT.equals( sCurrentOption ) || _TIMEOUT_LONG_OPT_TXT.equals( sCurrentOption ) ){
					lTimeout = (Long.parseLong(args[i]) * 1000) + System.currentTimeMillis();
				} else {
					Exception e = new Exception(_INC_OPT_FORMAT_TXT);
					throw e;
				}
			}
		}

		if ( !bFirst ) {
			Exception e = new Exception(_INC_CMD_LINE_TXT);
			throw e;
		}
		return true;
	}    

	private static void printHelp()
	{
		System.out.println( _EMPTY_TXT );
		System.out.println( _VERSION_TXT );
		System.out.println( _USAGE_TXT + _JAVA_EXEC_TXT + _SINGLE_SPACE_TXT + _PROGRAM_NAME_TXT + _SINGLE_SPACE_TXT + 
				_SYNC_FILE_LONG_OPT_TXT + _SINGLE_SPACE_TXT + _SYNC_FILE + _SINGLE_SPACE_TXT + _LEFT_SQUARE_BRACKET +
				_TIMEOUT_LONG_OPT_TXT + _SINGLE_SPACE_TXT + _TIMEOUT + _RIGHT_SQUARE_BRACKET);

		System.out.println( _EMPTY_TXT );
		System.out.println( _SIX_SPACES_TXT + _SYNC_FILE_SHORT_OPT_TXT + _COMMA_TXT + _SYNC_FILE_LONG_OPT_TXT +
				_TABULATURE + _SYNC_FILE);

		System.out.println( _EMPTY_TXT );
		System.out.println( _SIX_SPACES_TXT + _TIMEOUT_SHORT_OPT_TXT + _COMMA_TXT + _TIMEOUT_LONG_OPT_TXT + _TABULATURE +
				_TIMEOUT + _SINGLE_SPACE_TXT + _LEFT_BRACKET + _SECONDS + _RIGHT_BRACKET );

		System.out.println( _EMPTY_TXT );
		System.out.println( _SIX_SPACES_TXT + _MINUS_MINUS_HELP_OPT_TXT );
		System.out.println( _EMPTY_TXT );
	}

	private static class OptionsFormatException extends Exception
	{
		private static final long serialVersionUID = 1L;

		public OptionsFormatException(String msg) {
			super(msg);
		}
	}
}