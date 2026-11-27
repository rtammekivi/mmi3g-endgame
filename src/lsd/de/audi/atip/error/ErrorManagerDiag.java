/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.error;

import de.audi.atip.base.Framework;
import de.audi.atip.diag.sw.SwDiagnosisGateway;
import de.audi.atip.error.ErrorManager;
import java.util.Iterator;
import java.util.Map;
import java.util.StringTokenizer;

public class ErrorManagerDiag
implements SwDiagnosisGateway {
    private static final String DUMP_DIR = "DumpDir";
    private static final String BLACKBOX_SIZE = "BlackBox Size";
    private static final String BLACKBOX_CONFIG = "BlackBox Config";
    private static final String[] KEYS = new String[]{"DumpDir", "BlackBox Size", "BlackBox Config"};
    private static final String CREATE_DUMP = "create_error_dump";
    private static final String SCREEN_SHOT = "create_screen_shot";
    private static final String REBOOT_SYSTEM = "reboot_system";
    private static final String[] COMMANDS = new String[]{"create_error_dump", "create_screen_shot", "reboot_system"};
    private static final String ERROR_MANAGER_DIAG_NAME = "ErrorManager";

    public int getId() {
        return 816;
    }

    public String[] getKeys() {
        return KEYS;
    }

    public String getName() {
        return ERROR_MANAGER_DIAG_NAME;
    }

    public Object getValue(String string) {
        if (DUMP_DIR.equals(string)) {
            return ErrorManager.getInstance().getDumpDir();
        }
        if (BLACKBOX_SIZE.equals(string)) {
            return new Integer(ErrorManager.BlackBoxProvider.getFlightRecorder().getBufferSize());
        }
        if (BLACKBOX_CONFIG.equals(string)) {
            StringBuffer stringBuffer = new StringBuffer();
            String string2 = "";
            Map map = ErrorManager.BlackBoxProvider.getFlightRecorder().getConfiguration();
            Iterator iterator = map.keySet().iterator();
            while (iterator.hasNext()) {
                Object object = iterator.next();
                stringBuffer.append(string2).append(object).append("=").append(map.get(object));
                string2 = ",";
            }
            return stringBuffer.toString();
        }
        return null;
    }

    public String[] getCommands() {
        return COMMANDS;
    }

    public int processCommand(final String s, final Object o) {
        try {
            if (s.equals("create_error_dump")) {
                ErrorManager.getInstance().handleError(new Exception("TestDump"), "Test", 0, 0, 0);
            }
            else if (s.equals("create_screen_shot")) {
                int int1 = 0;
                final StringTokenizer stringTokenizer = new StringTokenizer((String)o, ",");
                String s2;
                if (stringTokenizer.hasMoreTokens()) {
                    try {
                        int1 = Integer.parseInt(stringTokenizer.nextToken());
                    }
                    catch (final NumberFormatException ex) {
                        int1 = 0;
                    }
                }
                if (stringTokenizer.hasMoreTokens()) {
                    final String nextToken = stringTokenizer.nextToken();
                    if (nextToken.startsWith("/")) {
                        s2 = nextToken;
                    }
                    else {
                        s2 = ErrorManager.getInstance().getDumpDir() + nextToken;
                    }
                }
                else {
                    s2 = ErrorManager.getInstance().getDumpDir() + "Screenshot_" + System.currentTimeMillis() + "_" + int1 + ".png";
                }
                Framework.getHMIService().takeScreenshot(int1, s2);
            }
            else if (s.equals("reboot_system")) {
                ErrorManager.getInstance().handleError(new Exception("Reboot_TestDump"), "HMI Reset Test", 0, 3, 2);
            }
            else {
                return -10;
            }
        }
        catch (final Exception ex2) {
            return -1;
        }
        return 0;
    }
}

