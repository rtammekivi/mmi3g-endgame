package de.audi.tghu.settings.app;

import de.audi.tghu.hmi.view.Theme;

/** Texts of the theme row in SETUP MMI, under ids no resource file has. */
public class ThemeTexts {
    public static final int LABEL = 1190000;
    private static final int NAMES = 1190001;

    public static String get(int n) {
        if (n == LABEL) {
            return "Theme";
        }
        return n >= NAMES && n < NAMES + Theme.getCount() ? Theme.getName(n - NAMES) : null;
    }

    public static int[] names() {
        int[] nArray = new int[Theme.getCount()];
        for (int i = 0; i < nArray.length; ++i) {
            nArray[i] = NAMES + i;
        }
        return nArray;
    }
}
