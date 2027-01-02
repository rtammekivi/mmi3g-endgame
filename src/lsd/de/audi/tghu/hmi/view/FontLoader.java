/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.base.Framework;
import de.audi.atip.log.LogChannel;
import de.audi.atip.sysapp.SysConst;
import de.audi.tghu.hmi.view.ATIPFont;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import fi.hybrid.hwg.Font;
import fi.hybrid.hwg.Graphics;
import java.util.Enumeration;
import java.util.Hashtable;

public class FontLoader {
    public static final String STANDARD_FONT_PLAIN;
    public static final String STANDARD_FONT_BOLD;
    private static final int ICON_FONT_ID_PLAIN = 1;
    private static final int ICON_FONT_ID_BOLD = 2;
    private static LogChannel logHybridCalls;
    private static String[] idFontMapping;
    private Hashtable atipFonts = new Hashtable();
    private HMITerminalImpl terminal;

    protected FontLoader(HMITerminalImpl hMITerminalImpl) {
        this.terminal = hMITerminalImpl;
        logHybridCalls = Framework.getLogChannel("Ext.HybridHWGCalls");
    }

    public ATIPFont getATIPFont(int n, int n2) {
        String string;
        int n3;
        if (idFontMapping != null) {
            if (0 <= n && n < idFontMapping.length) {
                string = idFontMapping[n];
                n3 = 0;
            } else {
                string = STANDARD_FONT_PLAIN;
                n3 = 0;
                AbstractWidget.logChannel.log(10000000, "FontLoader#getATIPFont no font defined for reference %1, returning standard font", (long)n);
            }
        } else if (n != 1 && n != 2) {
            string = STANDARD_FONT_PLAIN;
            n3 = 0;
            AbstractWidget.logChannel.log(10000000, "FontLoader#getATIPFont no font defined for reference %1, returning standard font", (long)n);
        } else if (n == 1) {
            string = STANDARD_FONT_PLAIN;
            n3 = 0;
            AbstractWidget.logChannel.log(10000000, "FontLoader#getATIPFont using plain font");
        } else {
            string = STANDARD_FONT_BOLD;
            n3 = 0;
            AbstractWidget.logChannel.log(10000000, "FontLoader#getATIPFont using bold");
        }
        return this.getATIPFont(string, n3, n2);
    }

    public ATIPFont getATIPFont(String string, int n, int n2) {
        n = 0;
        ATIPFont aTIPFont = null;
        Object object = this.atipFonts.get(string + n + n2);
        if (object == null) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            hWGManager.makeContextCurrent();
            Graphics graphics = hWGManager.getGraphicsHWG();
            logHybridCalls.log(10000000, "FontLoader#getATIPFont before createFont call name: %1, style: %2, size: %3", (Object)string, (long)n, (long)n2);
            Font font = graphics.createFont(string, n, n2);
            logHybridCalls.log(10000000, "FontLoader#getATIPFont after createFont call name: %1, style: %2, size: %3", (Object)string, (long)n, (long)n2);
            aTIPFont = new ATIPFont(font);
            this.atipFonts.put(string + n + n2, aTIPFont);
        } else {
            aTIPFont = (ATIPFont)object;
        }
        return aTIPFont;
    }

    public void clearFontCache() {
        HWGManager hWGManager = this.terminal.getHWGManager();
        hWGManager.makeContextCurrent();
        Graphics graphics = hWGManager.getGraphicsHWG();
        Enumeration enumeration = this.atipFonts.elements();
        logHybridCalls.log(10000000, "FontLoader#clearFontCache before destroyFont (multiple fonts) call");
        while (enumeration.hasMoreElements()) {
            ATIPFont aTIPFont = (ATIPFont)enumeration.nextElement();
            graphics.destroyFont(aTIPFont.getFont());
        }
        logHybridCalls.log(10000000, "FontLoader#clearFontCache after destroyFont (multiple fonts) call");
        this.atipFonts.clear();
    }

    public static void setIdFontMapping(String[] stringArray) {
        idFontMapping = stringArray;
    }

    static {
        int n = SysConst.getSysConst(52);
        switch (n) {
            case 8: {
                STANDARD_FONT_PLAIN = "MSungGBK-Medium-U";
                STANDARD_FONT_BOLD = "MSungGBK-Medium-U";
                break;
            }
            case 9: {
                STANDARD_FONT_PLAIN = "HYGoThic-Medium";
                STANDARD_FONT_BOLD = "HYGoThic-Medium";
                break;
            }
            case 4: 
            case 7: {
                STANDARD_FONT_PLAIN = "HK Gothic ARIB Zurich";
                STANDARD_FONT_BOLD = "HK Gothic ARIB Zurich";
                break;
            }
            case 1: 
            case 2: 
            case 3: 
            case 10: 
            case 11: 
            case 12: {
                STANDARD_FONT_PLAIN = "LTUnivers 540 ExtdMedium";
                STANDARD_FONT_BOLD = "LTUnivers 540 ExtdMedium";
                break;
            }
            default: {
                STANDARD_FONT_PLAIN = Theme.font("Zurich_with Utah_9");
                STANDARD_FONT_BOLD = Theme.font("Audi Univers 540 Med");
            }
        }
    }
}

