/*
 * Decompiled with CFR 0.152.
 */
package java.net;

public class URLEncoder {
    static final String digits = "0123456789ABCDEF";

    private URLEncoder() {
    }

    public static String encode(String string) {
        StringBuffer stringBuffer = new StringBuffer();
        int n = 0;
        while (n < string.length()) {
            char c = string.charAt(n);
            if (c >= 'a' && c <= 'z' || c >= 'A' && c <= 'Z' || c >= '0' && c <= '9' || ".-*_".indexOf(c) > -1) {
                stringBuffer.append(c);
            } else if (c == ' ') {
                stringBuffer.append('+');
            } else {
                byte[] byArray = new String(new char[]{c}).getBytes();
                int n2 = 0;
                while (n2 < byArray.length) {
                    stringBuffer.append('%');
                    stringBuffer.append(digits.charAt((byArray[n2] & 0xF0) >> 4));
                    stringBuffer.append(digits.charAt(byArray[n2] & 0xF));
                    ++n2;
                }
            }
            ++n;
        }
        return stringBuffer.toString();
    }
}

