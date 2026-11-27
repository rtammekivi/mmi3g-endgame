/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.li.sc;

import de.audi.tghu.navi.app.li.sc.POISpellerContext;
import de.audi.tghu.navi.app.li.sc.SpellerContext;

public class SpellerContextManager {
    public static final int CTX_NONE = -1;
    public static final int CTX_DEFAULT = 0;
    public static final int CTX_STREETFIRST = 1;
    public static final int CTX_STREETREFINEMENT = 2;
    public static final int CTX_ZIPCENTER = 3;
    public static final int CTX_POI = 4;
    public static final int CTX_POIPARENTCHILD = 5;
    private static final int FIRST_CTX = 0;
    private static final int LAST_CTX = 5;
    private static SpellerContext[] spellerContexts = new SpellerContext[6];

    public static SpellerContext getSpellerContext(int n) {
        SpellerContext spellerContext;
        if (n < 0 || 5 < n) {
            spellerContext = null;
        } else {
            spellerContext = spellerContexts[n];
            if (spellerContext == null) {
                switch (n) {
                    case 4: 
                    case 5: {
                        spellerContext = new POISpellerContext(n);
                        break;
                    }
                    default: {
                        spellerContext = new SpellerContext(n);
                    }
                }
                SpellerContextManager.spellerContexts[n] = spellerContext;
            }
        }
        return spellerContext;
    }

    public static String contextIDToString(int n) {
        String string;
        switch (n) {
            case -1: {
                string = "CTX_NONE";
                break;
            }
            case 0: {
                string = "CTX_DEFAULT";
                break;
            }
            case 1: {
                string = "CTX_STREETFIRST";
                break;
            }
            case 2: {
                string = "CTX_STREETREFINEMENT";
                break;
            }
            case 3: {
                string = "CTX_ZIPCENTER";
                break;
            }
            case 4: {
                string = "CTX_POI";
                break;
            }
            case 5: {
                string = "CTX_POIPARENTCHILD";
                break;
            }
            default: {
                string = "CTX_UNKNOWN";
            }
        }
        return string;
    }

    public static void reset() {
        for (int i = 0; i < spellerContexts.length; ++i) {
            if (spellerContexts[i] != null) {
                spellerContexts[i].reset();
            }
        }
    }

    public static String printStatus() {
        StringBuffer stringBuffer = new StringBuffer();
        for (int i = 0; i < spellerContexts.length; ++i) {
            if (spellerContexts[i] != null) {
                stringBuffer.append(spellerContexts[i].printStatus()).append('\n');
            }
        }
        return stringBuffer.toString();
    }
}

