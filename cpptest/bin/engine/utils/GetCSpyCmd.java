import java.io.File;
import java.io.Reader;
import java.io.FileReader;
import java.io.BufferedReader;
import java.io.IOException;
import java.util.List;
import java.util.ArrayList;
import java.util.regex.Pattern;
import java.util.regex.Matcher;


class GetCSpyCmd
{
    private static final String _PLUGIN_NAME = "armbat.dll";
    private static final String _FLASH_OPT = "--generate_sim --flash_loader";

    private static final Pattern _CMD_LN_PAT = Pattern.compile("cspybat.*--plugin");
    private static final Pattern _ARG_PAT = Pattern.compile("\\s+\\\"[^\"]*\\\"");
    private static final Pattern _PLUG_PAT = Pattern.compile("<libsupport_plugin>");


    private static String[] toLines(File file)
        throws IOException
    {
        BufferedReader reader = null;
        
        try {
            reader = new BufferedReader(new FileReader(file));
            final List list = new ArrayList();
            String line = null;
            
            while ((line = reader.readLine()) != null) {
                list.add(line);
            }
            
            return (String[]) list.toArray(new String[list.size()]);
            
        } finally {
            if (reader != null) {
                reader.close();
            }
        }
    }


    private static String resolvePlugArg(String sPlugArg)
    {
        final Matcher m = _PLUG_PAT.matcher(sPlugArg);
        
        if (m.find()) {
            final StringBuffer sb = new StringBuffer();
            m.appendReplacement(sb, _PLUGIN_NAME);
            m.appendTail(sb);
            return sb.toString();
        }
        
        return sPlugArg;
    }


    private static String patchCmdLn(String sLn, int iPos, String sFlashArg)
    {
        final Matcher m = _ARG_PAT.matcher(sLn);
        
        if (m.find(iPos)) {
            final StringBuffer sb =
                new StringBuffer(sLn.substring(0, m.start()));
            
            sb.append(resolvePlugArg(m.group()));
            
            if (sFlashArg.length() > 0) {
                sb.append(' ').append(_FLASH_OPT)
                    .append(" \"").append(sFlashArg).append('"');
            }
            
            sb.append(sLn.substring(m.end()));
            return sb.toString();
        }
        
        return sLn;
    }


    public static void main(String[] asArg)
        throws IOException
    {
        if (asArg.length == 0) {
            System.err.println(
                "usage: GetCSpyCmd <cspy.bat_script> [<flash_loader_path>]");
            System.exit(1);
        }
        
        final File f = new File(asArg[0]);
        
        if (!f.isFile()) {
            System.err.println("No such file: " + f);
            System.exit(1);
        }
        
        final String[] asLn = toLines(f);
        
        for (int i = 0; i < asLn.length; ++i) {
            final String sLn = asLn[i];
            final Matcher m = _CMD_LN_PAT.matcher(sLn);
            
            if (m.find()) {
                System.out.println(patchCmdLn(sLn, m.end(),
                    (asArg.length > 1) ? asArg[1] : ""));
                break;
            }
        }
    }

}
