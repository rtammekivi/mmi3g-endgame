/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.swdl.app;

import de.audi.atip.base.Framework;
import de.audi.tghu.swdl.app.DeviceInfoManager;
import java.util.StringTokenizer;

public class Utilities {
    private static final String[] DIGIT = new String[]{"0", "1", "2", "3", "4", "5", "6", "7", "8", "9", "A", "B", "C", "D", "E", "F"};

    static String getI18nText(int n) {
        return Framework.getHMIService().getText(n);
    }

    static String getMediumNameById(int n) {
        switch (n) {
            case 0: {
                return Utilities.getI18nText(177175);
            }
            case 1: {
                return Utilities.getI18nText(177176);
            }
            case 2: {
                return Utilities.getI18nText(177177);
            }
            case 3: {
                return Utilities.getI18nText(177178);
            }
            case 4: {
                return Utilities.getI18nText(177179);
            }
            case 5: {
                return Utilities.getI18nText(177180);
            }
            case 6: {
                return Utilities.getI18nText(177181);
            }
            case 7: {
                return Utilities.getI18nText(177182);
            }
        }
        return Utilities.getI18nText(177175);
    }

    static String getUpdateAmountAsText(int n) {
        switch (n) {
            case 0: {
                return Utilities.getI18nText(177257);
            }
            case 1: {
                return Utilities.getI18nText(177264);
            }
            case 2: {
                return Utilities.getI18nText(177265);
            }
            case 3: {
                return Utilities.getI18nText(177258);
            }
            case 4: {
                return Utilities.getI18nText(177266);
            }
            case 5: {
                return Utilities.getI18nText(177267);
            }
            case 6: {
                return Utilities.getI18nText(177268);
            }
        }
        return Utilities.getI18nText(177257);
    }

    static String getSummaryAmountAsText(int n) {
        switch (n) {
            case 0: {
                return Utilities.getI18nText(177257);
            }
            case 1: {
                return Utilities.getI18nText(177258);
            }
            case 2: {
                return Utilities.getI18nText(177259);
            }
            case 3: {
                return Utilities.getI18nText(177260);
            }
            case 4: {
                return Utilities.getI18nText(177261);
            }
            case 5: {
                return Utilities.getI18nText(177262);
            }
        }
        return Utilities.getI18nText(177257);
    }

    static String additionalInfo2String(int n, DeviceInfoManager deviceInfoManager) {
        if (deviceInfoManager.isAccessSelection() || deviceInfoManager.isPreCondition()) {
            return Utilities.getUpdateAmountAsText(n);
        }
        return Utilities.getSummaryAmountAsText(n);
    }

    public static void sleep(long l) {
        try {
            Thread.sleep(l);
        }
        catch (InterruptedException interruptedException) {
            Thread.interrupted();
        }
    }

    public static String[] splitString(String string, char c) {
        int n = string.indexOf(c);
        if (n > 0) {
            return new String[]{string.substring(0, n), string.substring(n + 1)};
        }
        return new String[]{string};
    }

    public static String[] splitString(String string, char c, int n) {
        if (string.length() == 0) {
            return new String[]{string};
        }
        if (string.charAt(0) == '\'' && string.charAt(string.length() - 1) == '\'') {
            StringTokenizer stringTokenizer = new StringTokenizer(string, "'");
            String[] stringArray = new String[stringTokenizer.countTokens()];
            for (int i = 0; i < stringArray.length; ++i) {
                stringArray[i] = stringTokenizer.nextToken();
            }
            if (n < 2) {
                if (stringArray.length == 1) {
                    return new String[]{stringArray[0]};
                }
                StringBuffer stringBuffer = new StringBuffer();
                for (int i = 0; i < stringArray.length; ++i) {
                    stringBuffer.append(stringArray[i]);
                }
                return new String[]{stringBuffer.toString()};
            }
            if (stringArray.length == 1) {
                return new String[]{"?", stringArray[0]};
            }
            StringBuffer stringBuffer = new StringBuffer();
            for (int i = 0; i < stringArray.length - 2; ++i) {
                stringBuffer.append(stringArray[i]);
            }
            return new String[]{stringBuffer.toString(), stringArray[stringArray.length - 1]};
        }
        if (n < 2) {
            return new String[]{string};
        }
        int n2 = string.lastIndexOf(c);
        if (n2 > 0) {
            return new String[]{string.substring(0, n2), string.substring(n2 + 1)};
        }
        return new String[]{"?", string};
    }

    public static String formatMessage(String string, String[] stringArray) {
        StringBuffer stringBuffer = new StringBuffer();
        Utilities.formatMessage(stringBuffer, string, stringArray);
        return stringBuffer.toString();
    }

    public static String formatMessage(String string, int[] nArray) {
        StringBuffer stringBuffer = new StringBuffer();
        Utilities.formatMessage(stringBuffer, string, nArray);
        return stringBuffer.toString();
    }

    public static void formatHex(StringBuffer stringBuffer, int n) {
        int[] nArray = new int[8];
        int n2;
        for (n2 = 0; n2 < 8; ++n2) {
            nArray[7 - n2] = n & 0xF;
            n >>= 4;
        }
        for (n2 = 0; n2 < 8; ++n2) {
            stringBuffer.append(DIGIT[nArray[n2]]);
        }
    }

    public static String intToHex(int n) {
        StringBuffer stringBuffer = new StringBuffer();
        stringBuffer.append("0x");
        Utilities.formatHex(stringBuffer, n);
        return stringBuffer.toString();
    }

    public static String formatVersion(long l) {
        if (l > 9999L) {
            return "0x" + Long.toHexString(l);
        }
        return Long.toString(l);
    }

    public static void formatMessage(final StringBuffer sb, final String s, final String[] array) {
        int i = 0;
        int n = 0;
        char char1;
        while (i >= 0) {
            i = s.indexOf(37, n);
            if (i < 0) {
                break;
            }
            sb.append(s.substring(n, i));
            n = i + 2;
            if (i + 1 == s.length()) {
                sb.append("%");
                --n;
                break;
            }
            char1 = s.charAt(i + 1);
            if (char1 - '1' >= 0 && array != null && char1 - '1' < array.length) {
                sb.append(array[char1 - '1']);
            }
            else if (char1 == '%') {
                sb.append("%");
            }
            else {
                sb.append("%");
                --n;
            }
        }
        sb.append(s.substring(n));
    }

    public static void formatMessage(final StringBuffer sb, final String s, final int[] array) {
        int i = 0;
        int n = 0;
        char char1;
        while (i >= 0) {
            i = s.indexOf(37, n);
            if (i < 0) {
                break;
            }
            sb.append(s.substring(n, i));
            n = i + 2;
            if (i + 1 == s.length()) {
                sb.append("%");
                --n;
                break;
            }
            char1 = s.charAt(i + 1);
            if (char1 - '1' >= 0 && array != null && char1 - '1' < array.length) {
                sb.append(array[char1 - '1']);
            }
            else if (char1 == '%') {
                sb.append("%");
            }
            else {
                sb.append("%");
                --n;
            }
        }
        sb.append(s.substring(n));
    }
}

