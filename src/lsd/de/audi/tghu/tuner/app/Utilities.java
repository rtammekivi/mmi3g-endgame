/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  de.audi.atip.base.SystemOutLogChannel
 */
package de.audi.tghu.tuner.app;

import de.audi.atip.base.Framework;
import de.audi.atip.base.StartupManager;
import de.audi.atip.base.SystemOutLogChannel;
import de.audi.atip.hmi.HMIService;
import de.audi.atip.log.LogChannel;
import de.audi.atip.storage.StorageManager;
import de.audi.atip.sysapp.SysApp;
import de.audi.atip.sysapp.SysConst;
import de.audi.tghu.diag.DiagnosisApp;
import de.audi.tghu.jdsi.JDSIManager;

public class Utilities {
    public static boolean windows = Framework.isWindows();
    public static boolean qnx = Framework.isQNX();
    public static JDSIManager jdsiAdmin;
    private static final boolean basicCD;
    private static final boolean isNAR;
    private static final boolean isJapan;
    private static final boolean isEU;
    public static SysApp sysApp;
    public static HMIService hmiService;
    public static StartupManager startupMgr;
    public static StorageManager storage;
    public static boolean jUnitTest;

    public static HMIService getHMIService() {
        if (Utilities.hmiService == null) {
            Utilities.hmiService = Framework.getHMIService();
        }
        return Utilities.hmiService;
    }

    public static DiagnosisApp getDiagnosisApp() {
        return Framework.getDiagnosisApp();
    }

    public static LogChannel getLogChannel(final String s) {
        if (Utilities.jUnitTest) {
            return (LogChannel)new SystemOutLogChannel(s);
        }
        return Framework.getLogChannel(s);
    }

    public static SysApp getSysApp() {
        if (Utilities.sysApp == null) {
            if (Utilities.jUnitTest) {
                Utilities.sysApp = SysApp.getInstance();
            }
            else {
                Utilities.sysApp = Framework.getSysApp();
            }
        }
        return Utilities.sysApp;
    }

    public static JDSIManager getJDSIAdmin() {
        if (Utilities.jdsiAdmin == null) {
            Utilities.jdsiAdmin = Framework.getJDSIAdmin();
        }
        return Utilities.jdsiAdmin;
    }

    public static StorageManager getStorageManager() {
        if (Utilities.storage == null) {
            Utilities.storage = Framework.getStorageManager();
        }
        return Utilities.storage;
    }

    public static StartupManager getStartupManager() {
        if (Utilities.startupMgr == null) {
            Utilities.startupMgr = Framework.getStartupManager();
        }
        return Utilities.startupMgr;
    }

    public static String kHzToMHz(long l) {
        long l2;
        long l3;
        StringBuffer stringBuffer = new StringBuffer((int)3);
        l2 = l / 1000L;
        l3 = l % 1000L / 100L;
        stringBuffer.append((long)l2);
        stringBuffer.append((String)".");
        stringBuffer.append((long)l3);
        return stringBuffer.toString();
    }

    public static String getFormatedStationNumber(final short n) {
        final StringBuffer sb = new StringBuffer();
        if (n > 99) {
            sb.append(n);
        }
        else if (n > 9) {
            sb.append("0");
            sb.append(n);
        }
        else {
            sb.append("00");
            sb.append(n);
        }
        return sb.toString();
    }

    public static String getShortName(String string, int n) {
        if (n == 0) {
            n = 65280;
        }
        char[] cArray = new char[16];
        int n2 = string.length();
        string.getChars((int)0, (int)n2, cArray, (int)0);
        int[] nArray = new int[16];
        nArray[0] = n & 0x8000;
        nArray[1] = n & 0x4000;
        nArray[2] = n & 0x2000;
        nArray[3] = n & 0x1000;
        nArray[4] = n & 0x800;
        nArray[5] = n & 0x400;
        nArray[6] = n & 0x200;
        nArray[7] = n & 0x100;
        nArray[8] = n & 0x80;
        nArray[9] = n & 0x40;
        nArray[10] = n & 0x20;
        nArray[11] = n & 0x10;
        nArray[12] = n & 8;
        nArray[13] = n & 4;
        nArray[14] = n & 2;
        nArray[15] = n & 0x81;
        StringBuffer stringBuffer = new StringBuffer();
        int n3 = 0;
        while (n3 < cArray.length) {
            if (nArray[n3] != 0 && nArray[n3] != 128) {
                stringBuffer.append((char)cArray[n3]);
            }
            ++n3;
        }
        return stringBuffer.toString().trim();
    }

    public static boolean isWindows() {
        return windows;
    }

    public static boolean isNAR() {
        return isNAR;
    }

    public static boolean isJapan() {
        return isJapan;
    }

    public static boolean isEU() {
        return isEU;
    }

    public static boolean isQnx() {
        return qnx;
    }

    public static boolean isBasicCD() {
        return basicCD;
    }

    public static int getNewBitMask(String string, int n) {
        if (string.startsWith((String)" ")) {
            int n2 = 1;
            for (int i = 1; i < string.length() && string.startsWith((String)" ", (int)i); ++i) {
                ++n2;
            }
            n <<= n2;
        }
        return n;
    }

    static {
        basicCD = SysConst.getSysConst((int)52) == 1;
        isNAR = SysConst.getSysConst((int)29) == 1;
        isJapan = SysConst.getSysConst((int)29) == 3;
        isEU = SysConst.getSysConst((int)29) == 0;
        jUnitTest = false;
    }
}

