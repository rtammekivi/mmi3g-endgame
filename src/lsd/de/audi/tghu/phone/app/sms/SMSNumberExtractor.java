/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.phone.app.sms;

import de.audi.atip.base.Framework;
import de.audi.atip.log.LogChannel;
import de.audi.atip.sds.GCFList;
import java.util.ArrayList;

abstract class SMSNumberExtractor {
    private static final LogChannel logger = Framework.getLogChannel("App.Phone.SMS");

    SMSNumberExtractor() {
    }

    static ArrayList extractPhoneNumbers(String string) {
        logger.log(10000000, 198393);
        ArrayList arrayList = new ArrayList();
        if (string == null) {
            logger.log(10000000, 198394);
            return arrayList;
        }
        int n = string.length();
        int n2 = 0;
        int n3 = 0;
        while (n2 < n && n3 < 10) {
            char c = string.charAt(n2);
            if (SMSNumberExtractor.isPhoneNumberStart(c)) {
                int n4 = SMSNumberExtractor.skipOverPhoneNumber(string, n2 + 1);
                String string2 = string.substring(n2, n4);
                if (SMSNumberExtractor.isPhoneNumber(string2)) {
                    arrayList.add(SMSNumberExtractor.truncateNumber(SMSNumberExtractor.filterNumber(string2)));
                    ++n3;
                }
                n2 = n4;
            }
            else {
                ++n2;
            }
        }
        logger.log(10000000, 198395);
        return arrayList;
    }

    private static String filterNumber(final String s) {
        final StringBuffer sb = new StringBuffer();
        for (int length = s.length(), i = 0; i < length; ++i) {
            final char char1 = s.charAt(i);
            if (!isPhoneNumberPart2(char1)) {
                sb.append(char1);
            }
        }
        return sb.toString();
    }

    private static String truncateNumber(String string) {
        String string2 = string.trim();
        if (string2.length() > 40) {
            return string2.substring(0, 39);
        }
        return string2;
    }

    private static boolean isPhoneNumber(String string) {
        logger.log(10000000, 198396);
        if (string == null) {
            logger.log(10000000, 198397);
            return false;
        }
        int n = string.length();
        logger.log(10000000, 198398);
        return n >= 4;
    }

    private static int skipOverPhoneNumber(String string, int n) {
        logger.log(10000000, 198399);
        if (string == null) {
            logger.log(10000000, 198400);
            return n;
        }
        int n2 = 0;
        boolean bl = false;
        int n3 = string.length();
        for (int i = n; i < n3; ++i) {
            char c = string.charAt(i);
            bl = SMSNumberExtractor.isPhoneNumberPart2(c);
            if (bl) {
                if (++n2 == 2) {
                    logger.log(10000000, 198401);
                    return i - 1;
                }
            } else {
                n2 = 0;
            }
            boolean bl2;
            if (!((bl2 = SMSNumberExtractor.isPhoneNumberPart1(c)) || bl)) {
                return i;
            }
        }
        logger.log(10000000, 198402);
        return n3;
    }

    private static boolean isPhoneNumberStart(char c) {
        return SMSNumberExtractor.isPhoneNumberPart1(c) || SMSNumberExtractor.isPhoneNumberPart3(c);
    }

    private static boolean isPhoneNumberPart1(char c) {
        return c == '0' || c == '1' || c == '2' || c == '3' || c == '4' || c == '5' || c == '6' || c == '7' || c == '8' || c == '9' || c == '*' || c == '#';
    }

    private static boolean isPhoneNumberPart2(char c) {
        return c == '/' || c == '-' || c == '.' || c == ' ';
    }

    private static boolean isPhoneNumberPart3(char c) {
        return c == '+';
    }

    public static void main(String[] stringArray) {
        String string = "An example number for a dot separated number114.555.66.666 or call 11..222.333.555";
        System.out.println("Der Text '" + string + "' enth\u00e4lt die Telefonnummern:\n" + GCFList.arrayListToGCFListStr(SMSNumberExtractor.extractPhoneNumbers(string)));
    }
}

