/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.base;

import com.harmanbecker.dsi.base.DSIProperties;
import com.harmanbecker.dsi.base.DSIStream;
import java.io.FileWriter;
import java.io.IOException;
import java.io.StringWriter;

public class Helpers {
    private static final boolean DEBUG = true;
    private static final boolean TIMETRACE = false;

    public static boolean isDebug() {
        return true;
    }

    public static boolean isTimeTrace() {
        return false;
    }

    public static void DBG_MSG(String string) {
        if (Helpers.isDebug()) {
            System.out.println(string);
        }
    }

    public static void WARNING_MSG(String string) {
        if (Helpers.isDebug()) {
            System.out.println(string);
        }
    }

    public static void ERR_MSG(String string) {
        if (Helpers.isDebug()) {
            System.err.println(string);
        }
    }

    public static String getTimeStamp() {
        long l = System.currentTimeMillis();
        String string = String.valueOf(l);
        return string;
    }

    public static void log(String string) {
        String string2 = Helpers.getTimeStamp() + " - " + string;
        try {
            FileWriter fileWriter = null;
            if (DSIProperties.isOS(2)) {
                fileWriter = new FileWriter("/etc/dsi.log", true);
            } else if (DSIProperties.isOS(1)) {
                fileWriter = new FileWriter("dsi.log", true);
            }
            if (null != fileWriter) {
                fileWriter.write(string2 + "\n");
                fileWriter.close();
            }
        }
        catch (IOException iOException) {
            iOException.printStackTrace();
        }
    }

    private static String getHexStringFromBytes(byte[] byArray, int n, int n2) {
        char[] cArray = new char[byArray.length << 1];
        int n3 = 0;
        while (n2-- > 0) {
            int n4;
            int n5;
            n5 = (n5 = (n4 = byArray[n++] & 0xFF) >> 4) < 10 ? n5 + 48 : n5 - 10 + 65;
            cArray[n3++] = (char)n5;
            n5 = n4 & 0xF;
            n5 = n5 < 10 ? n5 + 48 : n5 - 10 + 65;
            cArray[n3++] = (char)n5;
            cArray[n3++] = 32;
        }
        return new String(cArray);
    }

    public static String getHexStringFromBytes(byte[] byArray) {
        return Helpers.getHexStringFromBytes(byArray, 0, byArray.length);
    }

    private static String getHexString(byte by) {
        String string = "";
        switch (by & 0xF0) {
            case 0: {
                string = string + "0";
                break;
            }
            case 16: {
                string = string + "1";
                break;
            }
            case 32: {
                string = string + "2";
                break;
            }
            case 48: {
                string = string + "3";
                break;
            }
            case 64: {
                string = string + "4";
                break;
            }
            case 80: {
                string = string + "5";
                break;
            }
            case 96: {
                string = string + "6";
                break;
            }
            case 112: {
                string = string + "7";
                break;
            }
            case 128: {
                string = string + "8";
                break;
            }
            case 144: {
                string = string + "9";
                break;
            }
            case 160: {
                string = string + "A";
                break;
            }
            case 176: {
                string = string + "B";
                break;
            }
            case 192: {
                string = string + "C";
                break;
            }
            case 208: {
                string = string + "D";
                break;
            }
            case 224: {
                string = string + "E";
                break;
            }
            case 240: {
                string = string + "F";
                break;
            }
            default: {
                string = string + " ";
            }
        }
        switch (by & 0xF) {
            case 0: {
                string = string + "0";
                break;
            }
            case 1: {
                string = string + "1";
                break;
            }
            case 2: {
                string = string + "2";
                break;
            }
            case 3: {
                string = string + "3";
                break;
            }
            case 4: {
                string = string + "4";
                break;
            }
            case 5: {
                string = string + "5";
                break;
            }
            case 6: {
                string = string + "6";
                break;
            }
            case 7: {
                string = string + "7";
                break;
            }
            case 8: {
                string = string + "8";
                break;
            }
            case 9: {
                string = string + "9";
                break;
            }
            case 10: {
                string = string + "A";
                break;
            }
            case 11: {
                string = string + "B";
                break;
            }
            case 12: {
                string = string + "C";
                break;
            }
            case 13: {
                string = string + "D";
                break;
            }
            case 14: {
                string = string + "E";
                break;
            }
            case 15: {
                string = string + "F";
                break;
            }
            default: {
                string = string + " ";
            }
        }
        return string;
    }

    private static String getHexString(short s) {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write(Helpers.getHexString((byte)(s >> 8 & 0xFF)));
        stringWriter.write(Helpers.getHexString((byte)(s & 0xFF)));
        return stringWriter.toString();
    }

    public static String getHexString(int n) {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write(Helpers.getHexString((byte)(n >> 24 & 0xFF)));
        stringWriter.write(Helpers.getHexString((byte)(n >> 16 & 0xFF)));
        stringWriter.write(Helpers.getHexString((byte)(n >> 8 & 0xFF)));
        stringWriter.write(Helpers.getHexString((byte)(n & 0xFF)));
        return stringWriter.toString();
    }

    public static String getHexDump(byte[] byArray, boolean bl) {
        return Helpers.getHexDump(byArray, byArray.length, bl);
    }

    public static String getHexDump(byte[] byArray, int n, boolean bl) {
        if (null != byArray) {
            int n2 = byArray.length;
            if (256 < n2) {
                n2 = 256;
            }
            if (0 < n2) {
                String string = "";
                String string2 = "";
                String string3 = "";
                String string4;
                for (int i = 0; i < n2; ++i) {
                    if (0 == i % 16) {
                        if (0 < string3.length() && 0 < string2.length()) {
                            string2 = string2 + " " + string3;
                            string3 = "";
                        }
                        string = string + string2 + "\n";
                        string2 = "";
                        string4 = Helpers.getHexString((short)i);
                        string2 = string2 + " 0x" + string4 + " : ";
                    }
                    string2 = string2 + Helpers.getHexString(byArray[i]);
                    string2 = string2 + " ";
                    if (false != bl) {
                        string3 = string3 + String.valueOf((char)byArray[i]);
                    }
                }
                if (0 < string2.length()) {
                    while (58 > string2.length()) {
                        string2 = string2 + " ";
                    }
                    string2 = string2 + " " + string3 + "\n";
                    string3 = "";
                    string = string + string2;
                }
                return string;
            }
        }
        return null;
    }

    public static void printHexDump(byte[] byArray, boolean bl) {
        String string = Helpers.getHexDump(byArray, bl);
        Helpers.DBG_MSG(string);
    }

    public static void printHexDump(byte[] byArray, int n, boolean bl) {
        String string = Helpers.getHexDump(byArray, n, bl);
        Helpers.DBG_MSG(string);
    }

    public static String getStreamAnalysis(DSIStream dSIStream) {
        return dSIStream.toString();
    }

    public static void traceTime(Object object, String string) {
        if (Helpers.isTimeTrace() && null != object && null != object.getClass()) {
            String string2 = String.valueOf(System.currentTimeMillis()) + " : " + object.getClass().getName() + " - " + string;
            System.out.println(string2);
        }
    }

    public static boolean isDebugLevel1(int n) {
        return 1 <= n;
    }

    public static boolean isDebugLevel2(int n) {
        return 2 <= n;
    }

    public static boolean isDebugLevel3(int n) {
        return 3 <= n;
    }
}

