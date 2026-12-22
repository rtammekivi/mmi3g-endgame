package de.audi.tghu.settings.app;

import de.audi.tghu.hmi.view.AbstractWidget;
import java.io.FileInputStream;
import java.io.IOException;
import java.io.InputStreamReader;

public class EndgameInfo {
    public static final String TITLE = "MMI 3G endgame";
    public static final String QR = "/mnt/efs-system/etc/endgame-qr.png";
    private static final String FILE = "/mnt/efs-system/etc/endgame.txt";

    public static String[] lines() {
        String string = EndgameInfo.read();
        return new String[]{"Version " + EndgameInfo.value(string, "version"), "on " + EndgameInfo.value(string, "base"), "Build " + EndgameInfo.value(string, "build")};
    }

    private static String value(String string, String string2) {
        String string3 = "\n" + string;
        int n = string3.indexOf("\n" + string2 + "=");
        if (n < 0) {
            return "unknown";
        }
        n += string2.length() + 2;
        int n2 = string3.indexOf(10, n);
        return n2 < 0 ? string3.substring(n) : string3.substring(n, n2);
    }

    private static String read() {
        StringBuffer stringBuffer = new StringBuffer();
        InputStreamReader inputStreamReader = null;
        try {
            inputStreamReader = new InputStreamReader(new FileInputStream(FILE), "UTF-8");
            char[] cArray = new char[1024];
            int n;
            while ((n = inputStreamReader.read(cArray)) > 0) {
                stringBuffer.append(cArray, 0, n);
            }
        }
        catch (IOException iOException) {
            AbstractWidget.logChannel.log(10000, "EndgameInfo#read %1 failed", (Object)FILE);
        }
        finally {
            if (inputStreamReader != null) {
                try {
                    inputStreamReader.close();
                }
                catch (IOException iOException) {}
            }
        }
        return stringBuffer.toString();
    }
}
