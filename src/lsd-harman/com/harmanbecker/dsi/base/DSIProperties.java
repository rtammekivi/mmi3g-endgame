/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.base;

public class DSIProperties {
    public static final int OS_QNX = 2;
    public static final int OS_UNKNOWN = 0;
    public static final int OS_WINNT = 1;
    public static final String PROPERTY_DSICHANNEL = "dsi.channel";
    public static final String PROPERTY_DSICHANNELEXTA = "dsi.channelExtA";
    public static final String PROPERTY_DSICHANNELPRIORITY = "dsi.channel.priority";
    public static final String PROPERTY_DSIDECODERPRIORITY = "dsi.decoder.priority";
    public static final String PROPERTY_DSIDEBUGLEVEL = "dsi.debuglevel";
    public static final String PROPERTY_DSILOGPACKETS = "dsi.logPackets";
    public static final String PROPERTY_OSARCH = "os.arch";
    public static final String PROPERTY_JDSITRIALCOUNTER = "jdsi.trialcounter";
    public static final String PROPERTY_JDSITRIALTIMEOUT = "jdsi.trialtimeout";
    public static final String PROPERTY_DIAGNOSE1 = "dsi.diagnose1";
    public static final String PROPERTY_DIAGNOSE1LOGFILENAME = "dsi.diagnose1.logfilename";
    public static final String PROPERTY_MAXPACKETLENGTH = "dsi.maxPacketLength";
    public static final String PROPERTY_MEMMODE = "dsi.memmode";
    public static final int DIAGNOSTICVALUES_MAXSIZE = 40000;

    public static int getLogLevel() {
        int int1 = 0;
        String s = System.getProperty("dsi.debuglevel");
        if (null == s) {
            s = System.getProperty("jdsi.loglevel");
            if (null == s) {
                s = System.getProperty("dsi.loglevel");
            }
        }
        if (null != s) {
            try {
                int1 = Integer.parseInt(s);
                if (3 < int1) {
                    int1 = 3;
                }
                else if (0 > int1) {
                    int1 = 0;
                }
            }
            catch (final NumberFormatException ex) {
                int1 = 0;
            }
        }
        return int1;
    }

    public static boolean getLogPackets() {
        String string = System.getProperty(PROPERTY_DSILOGPACKETS);
        if (null == string) {
            return false;
        }
        return true;
    }

    public static int getOS() {
        String string = System.getProperty("os.name");
        if (string.startsWith("Windows")) {
            return 1;
        }
        if (string.startsWith("QNX")) {
            return 2;
        }
        return 0;
    }

    public static final int parsePropertyInt(String string, int n) {
        int n2 = n;
        if (null != string) {
            if (string.startsWith("+")) {
                int n3 = 0;
                try {
                    n3 = Integer.parseInt(string.substring(1));
                }
                catch (NumberFormatException numberFormatException) {
                    n3 = 0;
                }
                n2 = n + n3;
            } else if (string.startsWith("-")) {
                int n4 = 0;
                try {
                    n4 = Integer.parseInt(string.substring(1));
                }
                catch (NumberFormatException numberFormatException) {
                    n4 = 0;
                }
                n2 = n - n4;
            } else {
                try {
                    n2 = Integer.parseInt(string);
                }
                catch (NumberFormatException numberFormatException) {
                    n2 = n;
                }
            }
        }
        return n2;
    }

    public static final int getPropertyChannelPriority(int n) {
        String string = System.getProperty(PROPERTY_DSICHANNELPRIORITY);
        int n2 = DSIProperties.parsePropertyInt(string, n);
        n2 = 0 < n2 ? n2 : 1;
        n2 = 10 > n2 ? n2 : 10;
        return n2;
    }

    public static final int getPropertyDecoderPriority(int n) {
        String string = System.getProperty(PROPERTY_DSIDECODERPRIORITY);
        int n2 = DSIProperties.parsePropertyInt(string, n);
        n2 = 0 < n2 ? n2 : 1;
        n2 = 10 > n2 ? n2 : 10;
        return n2;
    }

    public static final String getPropertyDebugLevel() {
        return System.getProperty(PROPERTY_DSIDEBUGLEVEL);
    }

    public static final String getPropertyDsiChannel() {
        return System.getProperty(PROPERTY_DSICHANNEL);
    }

    public static final String getPropertyDsiChannelExtA() {
        return System.getProperty(PROPERTY_DSICHANNELEXTA);
    }

    public static final String getPropertyOSArch() {
        return System.getProperty(PROPERTY_OSARCH);
    }

    public static boolean isOS(int n) {
        return n == DSIProperties.getOS();
    }

    public static final int getPropertyTrialCounter(int n) {
        int n2 = n;
        try {
            String string = System.getProperty(PROPERTY_JDSITRIALCOUNTER);
            n2 = string == null ? n : Integer.parseInt(string);
        }
        catch (Exception exception) {
            n2 = n;
        }
        return n2;
    }

    public static final long getPropertyTrialTimeout(long l) {
        long l2 = l;
        try {
            String string = System.getProperty(PROPERTY_JDSITRIALTIMEOUT);
            l2 = string == null ? l : (long)Integer.parseInt(string);
        }
        catch (Exception exception) {
            l2 = l;
        }
        return l2;
    }

    public static boolean useDiagnose1() {
        String string = System.getProperty(PROPERTY_DIAGNOSE1);
        if (null != string && string.toLowerCase().equals("true")) {
            return true;
        }
        return false;
    }

    public static String getDiagnose1Logfilename() {
        String string = System.getProperty(PROPERTY_DIAGNOSE1LOGFILENAME);
        return string;
    }

    public static final int getPropertyMaxPacketLength() {
        String string = System.getProperty(PROPERTY_MAXPACKETLENGTH);
        int n = DSIProperties.parsePropertyInt(string, 8192);
        return n;
    }

    public static final String getPropertyMemMode() {
        String string = System.getProperty(PROPERTY_MEMMODE);
        if (null == string) {
            string = "classic";
        }
        return string;
    }
}

