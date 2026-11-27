/*
 * Decompiled with CFR 0.152.
 */
package java.net;

import com.ibm.oti.util.Util;

public class URLDecoder {
    public static String decode(String string) {
        return Util.decode(string, true);
    }
}

