/**
 * Simple utility class for listening on given port and dumping results
 * to a file. To be used with Parasoft's C++test Cross-Platform edition.
 **/

import java.io.*;
import java.net.*;
import java.util.*;

public class SocketListener implements Runnable {
	private Integer iPort;
	private String sLogFile;
	private static boolean isUDPMode = false;
	private static String sSyncFile = null;
	private static int iOpenThreads = 0;
	private static int iTimeout = 0;
	private static final int MAXBYTETABLESIZE = 1024;
	private static final int _CHANNEL_REQUIRED_PARTS_COUNT = 2;
	private static final String _NEW_LINE_TXT = "\n";
	private static final String _EMPTY_TXT = "";
	private static final String _COMMA_TXT = ", ";
	private static final String _SINGLE_SPACE_TXT = " ";
	private static final String _SIX_SPACES_TXT = "      ";
	private static final String _TABULATURE = "	";
	private static final String _MONKEY_SIGN_TXT = "@";
	private static final String _CHANNEL_SHORT_OPT_TXT = "-cl";
	private static final String _CHANNEL_LONG_OPT_TXT = "--channel";
	private static final String _SYNC_FILE_SHORT_OPT_TXT = "-sf";
	private static final String _SYNC_FILE_LONG_OPT_TXT = "--sync_file";
	private static final String _TIMEOUT_SHORT_OPT_TXT = "-to";
	private static final String _TIMEOUT_LONG_OPT_TXT = "--timeout";
	private static final String _USE_UDP_OPT_TXT = "--useUDP";
	private static final String _MINUS_H_OPT_TXT = "-h";
	private static final String _MINUS_MINUS_H_OPT_TXT = "--h";
	private static final String _MINUS_HELP_OPT_TXT = "-help";
	private static final String _MINUS_MINUS_HELP_OPT_TXT = "--help";
	private static final String _UNKNOWN_ARG_TXT = "Unknown argument: ";
	private static final String _INC_CMD_LINE_TXT = "Incorrect command line";
	private static final String _INC_OPT_FORMAT_TXT = "Incorrect option format";
	private static final String _NO_COMMUNICATION_CHANNELS_TXT = "No comunication channels specified";
	private static final String _PORT_TXT = "Port: ";
	private static final String _LOGFILE_TXT = "LogFile: ";
	private static final String _EXCEPT_SOCKET_TIMEOUT_TXT = "Timeout on socket listen: ";
	private static final String _EXCEPT_SOCKET_LISTEN_TXT = "IOException on socket listen: ";
	private static final String _EXCEPT_WHILE_CLOSING_TXT = "IOException while closing";
	private static final String _EXCEPT_WHILE_CREATING_SYNC_FILE = "IOException while creating synchronization file";
	private static final String _FILE_OUTPUT_STREAM_TXT = " FileOutputStream: ";
	private static final String _DATA_OUTPUT_STREAM_TXT = " DataInputStream: ";
	private static final String _VERSION_TXT = "version: 1.3";
	private static final String _USAGE_TXT = "Usage: ";
	private static final String _PROGRAM_NAME_TXT = "SocketListener";
	private static final String _JAVA_EXEC_TXT = "java";
	private static final String _PORT_NUMBER_TXT = "port_number";
	private static final String _LOG_FILE_TXT = "log_file";
	private static final String _LEFT_SQUARE_BRACKET = "[";
	private static final String _RIGHT_SQUARE_BRACKET = "]";
	private static final String _LEFT_BRACKET = "(";
	private static final String _RIGHT_BRACKET = ")";
	private static final String _SYNC_FILE = "filename";
	private static final String _OPTION_TXT = "option ";
	private static final String _MUST_HAVE_STRUCTURE_TXT = " must have structure ";
	private static final String _TIMEOUT = "timeout";
	private static final String _SECONDS = "in seconds";
	private static final String _UDP_OPTION_DESCRIPTION = "use UDP communication protocol";
	private static final int _LAST_MESG_ID = 4321;
	private static final int _REV_ENDIAN_MESG_ID = 5678;

	public SocketListener( Integer port, String logFile )
	{
		iPort = port;
		sLogFile = logFile;
	}

	public static void main( String[] args )
	{
		try {
			Map channels = computeCommandLine( args );
			if (channels == null) {
				printHelp();
				return;
			}

			Iterator iterPorts = channels.keySet().iterator();
			if (!iterPorts.hasNext()) {
				System.out.println( _NO_COMMUNICATION_CHANNELS_TXT );
				printHelp();
				return ;
			}
			while(iterPorts.hasNext()) {
				Integer IPort = (Integer) iterPorts.next(); 
				String sLogFile = (String) channels.get(IPort);
				System.out.println( _PORT_TXT + IPort );
				System.out.println( _LOGFILE_TXT + sLogFile );
				SocketListener myListener = new SocketListener( IPort, sLogFile );
				final Thread myThread = new Thread( myListener );
				myThread.start();
				incrementOT();
			}    	
		} catch ( Exception e ) {
			System.out.println( e.getMessage());
			e.printStackTrace();
		} finally {
			if (sSyncFile != null){
				FileOutputStream mySyncFile = null;
				try {
					mySyncFile = new FileOutputStream(sSyncFile + ".init");
					mySyncFile.write(new byte[0], 0, 0);
				} catch (IOException ioe){
					System.out.println( _EXCEPT_WHILE_CREATING_SYNC_FILE + ioe );
					ioe.printStackTrace();
				} finally {
					try {
						mySyncFile.close();	
					}catch ( IOException ioe ){
						ioe.printStackTrace();
					}
				}
			}
		}
	}

	public void run()
	{
		FileOutputStream myFileStream = null;
		DataInputStream myInputStream = null;
		try {
			if (!isUDPMode) {
				Socket myServer;
				ServerSocket listener = new ServerSocket(iPort.intValue());
				if (iTimeout >= 0) {
					listener.setSoTimeout(iTimeout * 1000);
				}
				myServer = listener.accept();

				myFileStream = new FileOutputStream(sLogFile);
				myInputStream = new DataInputStream(myServer.getInputStream());
				byte[] myByteTable = new byte[MAXBYTETABLESIZE];
				int size = 0;

				while (-1 != (size = myInputStream.read(myByteTable))) {
					myFileStream.write(myByteTable, 0, size);
				}
				myServer.close();
				
			} else {
				/**
				* Experimental UDP implementation.
				**/
				myFileStream = new FileOutputStream(sLogFile);
				DatagramSocket listener = new DatagramSocket(iPort.intValue());
				if (iTimeout >= 0) {
					listener.setSoTimeout(iTimeout * 1000);
				}
				byte[] receiveData = new byte[MAXBYTETABLESIZE];
				boolean finished = false;
				boolean switchOrderOfBytes = false;
				boolean firstDatagram = true;
				boolean writeMessage = true;
				
				while (!finished) {
					DatagramPacket receivePacket = new DatagramPacket(receiveData, receiveData.length);
					listener.receive(receivePacket);
					InputStream is = new ByteArrayInputStream(receivePacket.getData());
					
					byte[] tmpData = new byte[4];
					
					int numberOfBytesRead = 0;
					
					numberOfBytesRead = is.read(tmpData, 0, 4);
					int sequenceNumber = byteArrayToInt(tmpData, switchOrderOfBytes);
					
					numberOfBytesRead = is.read(tmpData, 0, 4);
					int messageID = byteArrayToInt(tmpData, switchOrderOfBytes);
					
					writeMessage = true;
					if (firstDatagram) {
						//check byte order
						if (messageID == _REV_ENDIAN_MESG_ID) {
							switchOrderOfBytes = true; 
						}
						firstDatagram = false;
						writeMessage = false;
					}
					
					if (messageID == _LAST_MESG_ID) { //end of transmission
						finished = true;
						break;
					}
					
					numberOfBytesRead = is.read(tmpData, 0, 4);
					int messageLength = byteArrayToInt(tmpData, switchOrderOfBytes);
					
					//read the remaining part of the buffer
					byte[] myByteTable = new byte[messageLength];
					numberOfBytesRead = is.read(myByteTable, 0, messageLength);
					
					if (writeMessage) {
						myFileStream.write(myByteTable, 0, numberOfBytesRead);
					}
										
					//send acknowledge packet
					InetAddress IPAddress = receivePacket.getAddress();
					int port = receivePacket.getPort();
					byte[] sendData = new byte[20];
					String strToSend = "ACK_OK";
					sendData = strToSend.getBytes();
					DatagramPacket sendPacket = new DatagramPacket(sendData, sendData.length, IPAddress, port);
	                listener.send(sendPacket);
	                  
				}
				
			}
		}catch ( SocketTimeoutException ste ) {
			System.out.println( _EXCEPT_SOCKET_TIMEOUT_TXT + ste );
		}catch ( FileNotFoundException fnfe ) {
			System.out.println( _EXCEPT_SOCKET_LISTEN_TXT + fnfe );
			fnfe.printStackTrace();
		} catch ( IOException ioe ) {
			System.out.println( _EXCEPT_SOCKET_LISTEN_TXT + ioe );
			ioe.printStackTrace();
		} catch ( Exception e ) {
			e.printStackTrace();
		} finally {
			if ( null != myFileStream ) {
				try {
					myFileStream.close();
				} catch (java.io.IOException ioe) {
					System.out.println( _EXCEPT_WHILE_CLOSING_TXT + _FILE_OUTPUT_STREAM_TXT + ioe );
					ioe.printStackTrace();
				}
			}
			if ( null != myInputStream ) {
				try {
					myInputStream.close();
				} catch (java.io.IOException ioe) {
					System.out.println( _EXCEPT_WHILE_CLOSING_TXT + _DATA_OUTPUT_STREAM_TXT + ioe );
					ioe.printStackTrace();
				}
			}
			decrementOT();
			if ((getOT() == 0) && sSyncFile != null){
				FileOutputStream mySyncFile = null;
				try {
					mySyncFile = new FileOutputStream(sSyncFile + ".final");
					mySyncFile.write(new byte[0], 0, 0);
				} catch (IOException ioe){
					System.out.println( _EXCEPT_WHILE_CREATING_SYNC_FILE + ioe );
					ioe.printStackTrace();
				} finally {
					try {
						mySyncFile.close();	
					}catch ( IOException ioe ){
						ioe.printStackTrace();
					}
				}
			}
		}
	}

	private static HashMap computeCommandLine( String[] args )
	throws Exception
	{
		boolean bFirst = true;
		String sCurrentOption = _EMPTY_TXT;
		String[] availableDoubleOptions = new String[] { _CHANNEL_SHORT_OPT_TXT, _CHANNEL_LONG_OPT_TXT,
				_SYNC_FILE_SHORT_OPT_TXT, _SYNC_FILE_LONG_OPT_TXT, _TIMEOUT_SHORT_OPT_TXT, _TIMEOUT_LONG_OPT_TXT };
		String[] availableSingleOptions = new String[] { _MINUS_H_OPT_TXT, _MINUS_MINUS_H_OPT_TXT, 
				_MINUS_HELP_OPT_TXT, _MINUS_MINUS_HELP_OPT_TXT, _USE_UDP_OPT_TXT };
		HashMap channels = null;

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

				if (_USE_UDP_OPT_TXT.equals( sCurrentOption )) {
					isUDPMode = true;
				}
				
				if ( bFirstArgInAvailableSet && bFirst ) {
					if ( _MINUS_H_OPT_TXT.equals( args[i] ) || _MINUS_MINUS_H_OPT_TXT.equals( args[i] ) || 
							_MINUS_HELP_OPT_TXT.equals( args[i] ) || _MINUS_MINUS_HELP_OPT_TXT.equals( args[i] )) {
						return null;
					}
				} else if ( !bFirstArgInAvailableSet ) {
					Exception e = new Exception(_UNKNOWN_ARG_TXT + args[i]);
					throw e;
				}
			} else {
				bFirst = true;
				if ( _CHANNEL_SHORT_OPT_TXT.equals( sCurrentOption ) || 
						_CHANNEL_LONG_OPT_TXT.equals( sCurrentOption ) ) {
					String portAndFile[]; 	
					portAndFile = args[i].split(_MONKEY_SIGN_TXT);
					if (portAndFile.length == _CHANNEL_REQUIRED_PARTS_COUNT) {
						if ( channels == null ) {
							channels = new HashMap();
						}
						Integer key = new Integer (Integer.parseInt( portAndFile[0] ));
						Object value = portAndFile[1];                           
						channels.put(key, value);
					} else {
						Exception e = new Exception(_INC_OPT_FORMAT_TXT + _NEW_LINE_TXT + _OPTION_TXT +
								_CHANNEL_LONG_OPT_TXT + _MUST_HAVE_STRUCTURE_TXT + _PORT_NUMBER_TXT + 
								_MONKEY_SIGN_TXT + _LOG_FILE_TXT);
						throw e;
					}
				} else if ( _SYNC_FILE_SHORT_OPT_TXT.equals( sCurrentOption ) || _SYNC_FILE_LONG_OPT_TXT.equals( sCurrentOption ) ){
					sSyncFile = args[i];
				} else if ( _TIMEOUT_SHORT_OPT_TXT.equals( sCurrentOption ) || _TIMEOUT_LONG_OPT_TXT.equals( sCurrentOption ) ){
					iTimeout = Integer.parseInt(args[i]);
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
		return channels;
	}

	private static synchronized void incrementOT(){
		iOpenThreads++;
	}

	private static synchronized void decrementOT(){
		iOpenThreads--;
	}

	private static synchronized int getOT(){
		return iOpenThreads;
	}

//	private static int byteArrayToInt(byte [] b) {
//		return byteArrayToInt(b, false);
//	}
	
	private static int byteArrayToInt(byte [] b, boolean switchOrder) {
		int result = 0;
		if (switchOrder) {
		    result = (b[3] << 24)
		         + ((b[2] & 0xFF) << 16)
		         + ((b[1] & 0xFF) << 8)
		         + (b[0] & 0xFF);
		} else {
			result = (b[0] << 24)
	             + ((b[1] & 0xFF) << 16)
	             + ((b[2] & 0xFF) << 8)
	             + (b[3] & 0xFF);
		}
		return result;
	}
	   
	private static void printHelp()
	{
		System.out.println( _EMPTY_TXT );
		System.out.println( _VERSION_TXT );
		System.out.println( _USAGE_TXT + _JAVA_EXEC_TXT + _SINGLE_SPACE_TXT + _PROGRAM_NAME_TXT + _SINGLE_SPACE_TXT +
				_CHANNEL_LONG_OPT_TXT + _SINGLE_SPACE_TXT + _PORT_NUMBER_TXT + _MONKEY_SIGN_TXT +
				_LOG_FILE_TXT + _SINGLE_SPACE_TXT + _LEFT_SQUARE_BRACKET + _SYNC_FILE_LONG_OPT_TXT +
				_SINGLE_SPACE_TXT + _SYNC_FILE + _RIGHT_SQUARE_BRACKET + _SINGLE_SPACE_TXT + _LEFT_SQUARE_BRACKET +
				_TIMEOUT_LONG_OPT_TXT + _SINGLE_SPACE_TXT + _TIMEOUT + _RIGHT_SQUARE_BRACKET);
		System.out.println( _EMPTY_TXT );
		System.out.println( _SIX_SPACES_TXT + _CHANNEL_SHORT_OPT_TXT + _COMMA_TXT + _CHANNEL_LONG_OPT_TXT +
				_TABULATURE + _PORT_NUMBER_TXT + _MONKEY_SIGN_TXT + _LOG_FILE_TXT );
		System.out.println( _EMPTY_TXT );
		System.out.println( _SIX_SPACES_TXT + _SYNC_FILE_SHORT_OPT_TXT + _COMMA_TXT + _SYNC_FILE_LONG_OPT_TXT +
				_TABULATURE + _SYNC_FILE);
		System.out.println( _EMPTY_TXT );
		System.out.println( _SIX_SPACES_TXT + _TIMEOUT_SHORT_OPT_TXT + _COMMA_TXT + _TIMEOUT_LONG_OPT_TXT + _TABULATURE +
				_TIMEOUT + _SINGLE_SPACE_TXT + _LEFT_BRACKET + _SECONDS + _RIGHT_BRACKET );
		System.out.println( _EMPTY_TXT );
		System.out.println( _SIX_SPACES_TXT + _USE_UDP_OPT_TXT + _TABULATURE + _TABULATURE + 
				_UDP_OPTION_DESCRIPTION  );
		System.out.println( _EMPTY_TXT );
		System.out.println( _SIX_SPACES_TXT + _MINUS_MINUS_HELP_OPT_TXT );
		System.out.println( _EMPTY_TXT );
	}
}
