import java.io.BufferedReader;
import java.io.BufferedWriter;
import java.io.File;
import java.io.FileNotFoundException;
import java.io.FileReader;
import java.io.FileWriter;
import java.io.IOException;
import java.util.regex.Matcher;
import java.util.regex.Pattern;


public class LSISymLstGen
{
    private final static String _XML_HEAD="<?xml version=\"1.0\" encoding=\"UTF-8\"?>";
    private final static String _XML_ROOT_START="<LibrarySymbols tool=\"C++Test\" formatVersion=\"1.0\">";
    private final static String _XML_ROOT_END="</LibrarySymbols>";
    private final static String _XML_SYM_PREFIX="\t<Symbol name=\"";
    private final static String _XML_SYM_SUFFIX="\"/>";
    
    private final static String _BSD_REGEX  = "\\p{XDigit}+\\s\\w+\\s([\\w$@]+).*";
    private final static String _POSIX_REGEX = "([\\w$@]+)\\s\\w+\\s\\p{XDigit}+.*";

    
    public static void main(String[] args)
    {
        int status = 1;
        
        String symLineRegex = _BSD_REGEX;
        int inFileArgNo = 0;
        
        if ((args.length > 0) && ("-P".equals(args[0]))) {
            symLineRegex = _POSIX_REGEX;
            ++inFileArgNo;
        }
        
        if (args.length < (2 + inFileArgNo)) {
        
            System.err.println("LSI Symbol List Generator -\n");
            System.err.println("usage: LSISymLstGen [-P] <nm-out-input-file> <LSI-XML-sym-lst-output-file>\n");
            System.err.println("The optional '-P' specifies that input file is in POSIX portability format,");
            System.err.println(" while otherwise it's in popular BSD-like format (see similar 'nm' option).");
            
        } else {
        
            BufferedWriter writer = null;
            BufferedReader reader = null;
        
            try {
                reader = new BufferedReader(new FileReader(new File(args[inFileArgNo])));
                writer = new BufferedWriter(new FileWriter(new File(args[inFileArgNo + 1])));
                
                writer.write(_XML_HEAD);
                writer.newLine();
                writer.write(_XML_ROOT_START);
                writer.newLine();
                
                final Pattern symLinePat = Pattern.compile(symLineRegex);
                
                String line;
                boolean empty = true;
                
                while ((line = reader.readLine()) != null) {
                    final Matcher m = symLinePat.matcher(line);
                    
                    if (m.matches()) {
                        empty = false;
                        writer.write(_XML_SYM_PREFIX);
                        writer.write(m.group(1));
                        writer.write(_XML_SYM_SUFFIX);
                        writer.newLine();
                    }
                }

                writer.write(_XML_ROOT_END);
                writer.newLine();
                
                if (empty) {
                     System.err.println("LSISymLstGen - warning: no symbols processed!");
                }
                
                status = 0;

            } catch (FileNotFoundException e) {
                
                System.err.println("LSISymLstGen - file not found exception:");
                System.err.println(e.getMessage());
                
            } catch (IOException e) {
                
                System.err.println("LSISymLstGen - I/O exception:");
                System.err.println(e.getMessage());
                
            } finally {
                if (reader != null) {
                    try {
                        reader.close();
                    } catch (IOException e) {
                        System.err.println("LSISymLstGen - fatal input stream close exception:");
                        System.err.println(e.getMessage());
                    }
                }
                if (writer != null) {
                    try {
                        writer.close();
                    } catch (IOException e) {
                        System.err.println("LSISymLstGen - fatal output stream close exception:");
                        System.err.println(e.getMessage());
                    }
                }
            }
        }
                
        Runtime.getRuntime().exit(status);
    }
}
