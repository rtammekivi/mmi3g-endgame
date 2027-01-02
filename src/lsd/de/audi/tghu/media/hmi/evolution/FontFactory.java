/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.hmi.evolution;

import de.audi.atip.base.Framework;
import de.audi.tghu.fwhmi.HMITerminalRegistry;
import de.audi.tghu.hmi.view.ATIPFont;
import de.audi.tghu.hmi.view.FontLoader;
import de.audi.tghu.hmi.view.HMITerminalImpl;

public class FontFactory {
    private static final FontLoader fontLoader = ((HMITerminalImpl)HMITerminalRegistry.getTerminal(0)).getFontLoader();
    private static ATIPFont[][] fontArrays = new ATIPFont[12][];

    public static ATIPFont[] getFonts(int n) {
        if (fontArrays[n] != null) {
            return fontArrays[n];
        }
        switch (n) {
            case 0: {
                FontFactory.fontArrays[0] = new ATIPFont[]{fontLoader.getATIPFont(FontLoader.STANDARD_FONT_PLAIN, 0, 29)};
                break;
            }
            case 1: {
                FontFactory.fontArrays[1] = new ATIPFont[]{fontLoader.getATIPFont(FontLoader.STANDARD_FONT_PLAIN, 0, 24)};
                break;
            }
            case 2: {
                FontFactory.fontArrays[2] = new ATIPFont[]{fontLoader.getATIPFont(FontLoader.STANDARD_FONT_PLAIN, 0, 28)};
                break;
            }
            case 3: {
                FontFactory.fontArrays[3] = new ATIPFont[]{fontLoader.getATIPFont(FontLoader.STANDARD_FONT_PLAIN, 0, 32)};
                break;
            }
            case 4: {
                FontFactory.fontArrays[4] = new ATIPFont[]{fontLoader.getATIPFont(FontLoader.STANDARD_FONT_PLAIN, 0, 27)};
                break;
            }
            case 5: {
                FontFactory.fontArrays[5] = new ATIPFont[]{fontLoader.getATIPFont(FontLoader.STANDARD_FONT_PLAIN, 0, 21)};
                break;
            }
            case 6: {
                FontFactory.fontArrays[6] = new ATIPFont[]{fontLoader.getATIPFont(FontLoader.STANDARD_FONT_PLAIN, 0, 30)};
                break;
            }
            case 7: {
                FontFactory.fontArrays[7] = new ATIPFont[]{fontLoader.getATIPFont(FontLoader.STANDARD_FONT_PLAIN, 0, 27), fontLoader.getATIPFont(FontLoader.STANDARD_FONT_PLAIN, 0, 20)};
                break;
            }
            case 8: {
                FontFactory.fontArrays[8] = new ATIPFont[]{fontLoader.getATIPFont(FontLoader.STANDARD_FONT_PLAIN, 0, 29), fontLoader.getATIPFont(FontLoader.STANDARD_FONT_PLAIN, 0, 29)};
                break;
            }
            case 9: {
                FontFactory.fontArrays[9] = new ATIPFont[]{fontLoader.getATIPFont(FontLoader.STANDARD_FONT_PLAIN, 0, 22), fontLoader.getATIPFont(FontLoader.STANDARD_FONT_PLAIN, 0, 21), fontLoader.getATIPFont(FontLoader.STANDARD_FONT_PLAIN, 0, 29), fontLoader.getATIPFont(FontLoader.STANDARD_FONT_PLAIN, 0, 27), fontLoader.getATIPFont(FontLoader.STANDARD_FONT_PLAIN, 0, 86), fontLoader.getATIPFont(FontLoader.STANDARD_FONT_PLAIN, 0, 29)};
                break;
            }
            case 10: {
                FontFactory.fontArrays[10] = new ATIPFont[]{fontLoader.getATIPFont(FontLoader.STANDARD_FONT_PLAIN, 0, 72)};
                break;
            }
            case 11: {
                FontFactory.fontArrays[11] = new ATIPFont[]{fontLoader.getATIPFont(FontLoader.STANDARD_FONT_PLAIN, 0, 44), fontLoader.getATIPFont(FontLoader.STANDARD_FONT_PLAIN, 0, 30), fontLoader.getATIPFont(FontLoader.STANDARD_FONT_PLAIN, 0, 26)};
                break;
            }
            default: {
                Framework.getLogChannel("FontFactory").log(10000, "Invalid font array id " + n + ".");
            }
        }
        return fontArrays[n];
    }
}

