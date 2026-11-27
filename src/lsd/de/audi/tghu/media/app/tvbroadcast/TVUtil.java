/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.tvbroadcast;

import org.dsi.ifc.tvtuner.EWSInfo;
import org.dsi.ifc.tvtuner.ProgramInfo;
import org.dsi.ifc.tvtuner.ServiceInfo;
import org.dsi.ifc.tvtuner.Time;

public class TVUtil {
    public static final int LIST_TV_TYPE_DIGITAL = 0;
    public static final int LIST_TV_TYPE_ANALOG = 1;
    public static final int LIST_TV_TYPE_AUDIO = 2;
    public static final int LIST_TV_TYPE_ENCRYPTED = 3;
    public static final int LIST_TV_TYPE_UNDEF = 4;
    public static final int LIST_TV_TYPE_NO_SIGNAL = 5;
    public static final int LIST_TV_TYPE_BLANK = 6;
    public static final int LIST_TV_TYPE_CAS_MISSING = 7;
    public static final int LIST_TV_TYPE_CAS_ERROR = 8;
    public static final int LIST_TV_TYPE_NO_RECEPTION_LONG = 9;
    public static final int LIST_TV_TYPE_NO_RECEPTION_SHORT = 10;
    public static final int LIST_TV_TYPE_ISDBT_TV = 11;
    public static final int LIST_TV_TYPE_ISDBT_AUDIO = 12;
    public static final int LIST_TV_TYPE_DTMB_TV = 13;
    public static final int LIST_TV_TYPE_DTMB_AUDIO = 14;

    public static String toString(EWSInfo[] eWSInfoArray) {
        StringBuffer stringBuffer = new StringBuffer();
        stringBuffer.append("\n");
        for (int i = 0; i < eWSInfoArray.length; ++i) {
            stringBuffer.append("\n [" + i + "] " + eWSInfoArray[i]);
        }
        stringBuffer.append("\n");
        return stringBuffer.toString();
    }

    public static String toString(ServiceInfo[] serviceInfoArray) {
        if (serviceInfoArray.length == 0) {
            return "size = 0";
        }
        StringBuffer stringBuffer = new StringBuffer();
        stringBuffer.append("\n");
        for (int i = 0; i < serviceInfoArray.length; ++i) {
            stringBuffer.append("\n [" + i + "] " + serviceInfoArray[i]);
        }
        stringBuffer.append("\n");
        return stringBuffer.toString();
    }

    public static String toString(ServiceInfo serviceInfo) {
        return serviceInfo.name + " (" + serviceInfo.id + ", " + TVUtil.getTypeLabel(serviceInfo.tvtype) + ")";
    }

    static String toString(Time time, String string) {
        if (time == null || time.Hour == 99 || time.Minute == 99 || time.Hour < 0 || time.Minute < 0 || time.Hour > 23 || time.Minute > 59) {
            return string;
        }
        return time.Hour + ":" + (time.Minute < 10 ? "0" + time.Minute : Integer.toString(time.Minute));
    }

    static String toString(Time time) {
        return TVUtil.toString(time, "");
    }

    static String toString(int[] nArray) {
        if (nArray == null) {
            return null;
        }
        StringBuffer stringBuffer = new StringBuffer();
        for (int i = 0; i < nArray.length; ++i) {
            stringBuffer.append(",");
            stringBuffer.append(nArray[i]);
        }
        if (stringBuffer.length() > 0) {
            return stringBuffer.substring(1);
        }
        return "";
    }

    public static int toHMIContentGroup(int n) {
        switch (n) {
            case 7: {
                return 6;
            }
            case 5: {
                return 4;
            }
            case 9: {
                return 8;
            }
            case 10: {
                return 9;
            }
            case 1: {
                return 0;
            }
            case 6: {
                return 5;
            }
            case 2: {
                return 1;
            }
            case 3: {
                return 2;
            }
            case 8: {
                return 7;
            }
            case 11: {
                return 10;
            }
            case 4: {
                return 3;
            }
        }
        return 11;
    }

    public static int convertToHMIType(int n) {
        switch (n) {
            case 2: 
            case 8: {
                return 0;
            }
            case 3: 
            case 9: {
                return 2;
            }
            case 6: {
                return 11;
            }
            case 7: {
                return 12;
            }
            case 10: 
            case 12: {
                return 13;
            }
            case 11: 
            case 13: {
                return 14;
            }
            case 4: {
                return 3;
            }
            case 0: {
                return 5;
            }
            case 1: 
            case 255: {
                return 6;
            }
        }
        return 6;
    }

    static String getTypeLabel(int n) {
        switch (n) {
            case 1: {
                return "Analog";
            }
            case 2: {
                return "DVB-T";
            }
            case 8: {
                return "DVB-H";
            }
            case 3: {
                return "DVB-T Audio";
            }
            case 9: {
                return "DVB-H Audio";
            }
            case 6: {
                return "ISDBT Audio";
            }
            case 7: {
                return "ISDBT Audio";
            }
            case 4: {
                return "Encrypted";
            }
            case 0: {
                return "No Signal";
            }
            case 5: {
                return "Dummy";
            }
            case 255: {
                return "UNDEF";
            }
        }
        return Integer.toString(n);
    }

    static String getTunerState(int n) {
        switch (n) {
            case 3: {
                return "TV_STATE_ACTIVE";
            }
            case 4: {
                return "TV_STATE_ACTIVE_UNFOCUSED";
            }
            case 2: {
                return "TV_STATE_INACTIVE";
            }
            case 1: {
                return "TV_STATE_NOT_AVAILABLE";
            }
            case 0: {
                return "TV_STATE_UNDEF";
            }
        }
        return Integer.toString(n);
    }

    static String getServiceState(int n) {
        switch (n) {
            case 2: {
                return "TV_SERVICE_AVAILABLE";
            }
            case 1: {
                return "TV_SERVICE_NOT_AVAILABLE";
            }
            case 0: {
                return "TV_SERVICE_UNDEF";
            }
        }
        return String.valueOf(n);
    }

    static String getResultLabel(int n) {
        switch (n) {
            case 1: {
                return "SUCCESS";
            }
            case 0: {
                return "FAILURE";
            }
        }
        return "Unknown TV_RESULT: " + n;
    }

    static String getSourceLabel(int n) {
        switch (n) {
            case 0: {
                return "TV";
            }
            case 1: {
                return "AV1";
            }
            case 2: {
                return "AV2";
            }
            case 255: {
                return "UNDEF";
            }
        }
        return "Unknown TV_AV_SOURCE: " + n;
    }

    static String getMuteLabel(int n) {
        switch (n) {
            case 1: {
                return "AUDIO_GOOD";
            }
            case 2: {
                return "NO_AUDIO";
            }
            case 3: {
                return "NO_TV";
            }
            case 0: {
                return "UNDEF";
            }
        }
        return "Unknown TV_MUTE: " + n;
    }

    public static boolean equals(ProgramInfo programInfo, ProgramInfo programInfo2) {
        try {
            return programInfo.serviceInfo.id == programInfo2.serviceInfo.id && programInfo.serviceInfo.tvtype == programInfo2.serviceInfo.tvtype;
        }
        catch (Exception exception) {
            return false;
        }
    }

    public static boolean equals(ServiceInfo serviceInfo, ServiceInfo serviceInfo2) {
        try {
            return serviceInfo.id == serviceInfo2.id && serviceInfo.tvtype == serviceInfo2.tvtype && serviceInfo.normArea == serviceInfo2.normArea && serviceInfo.name.equals(serviceInfo2.name);
        }
        catch (Exception exception) {
            return false;
        }
    }
}

