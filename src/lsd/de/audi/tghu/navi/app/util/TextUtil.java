/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.util;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.HMIService;
import de.audi.tghu.navi.app.Navigation;

public class TextUtil {
    private static final String DEFAULT_CENTER_NAME = "ZENTRUM";
    private static final String DEFAULT_OFFROAD_NAME = "off road";

    public static String getCenterName() {
        return TextUtil.getText(47001, DEFAULT_CENTER_NAME);
    }

    public static String getOffRoadName() {
        return TextUtil.getText(47002, DEFAULT_OFFROAD_NAME);
    }

    public static String getText(int n, String string) {
        HMIService hMIService = Framework.getHMIService();
        if (hMIService == null) {
            Navigation.getLogChannel().log(100000, "TextUtil#getText( %1 ) - failed to resolve HMIService!");
            return string;
        }
        String string2 = hMIService.getText(n);
        if (string2 == null) {
            Navigation.getLogChannel().log(100000, 263963, (long)n);
            string2 = string;
        }
        return string2;
    }
}

