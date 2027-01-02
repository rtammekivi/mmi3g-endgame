/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.WidgetConstants;
import fi.hybrid.a2dg.SolidPaint;
import fi.hybrid.hwg.Font;

public class RedrawContext
implements WidgetConstants {
    public static final int BLACK = -16777216;
    public static final int WHITE = -1;
    public static final int YELLOW = -1638619;
    public static final int RED = -65536;
    public static final int GREEN = -9962982;
    public static final int BLUE = -13657089;
    public static final SolidPaint blackPaint = new SolidPaint(-16777216);
    public static final SolidPaint whitePaint = new SolidPaint(-1);
    public static final SolidPaint yellowPaint = new SolidPaint(-1638619);
    public static final SolidPaint orangePaint = new SolidPaint(-37376);
    public static final SolidPaint redPaint = new SolidPaint(-65536);
    public static final SolidPaint greenPaint = new SolidPaint(-9962982);
    public static final SolidPaint bluePaint = new SolidPaint(-13657089);
    public static final SolidPaint cyanPaint = new SolidPaint(-16711681);
    public static final SolidPaint PAINT_SHADE = new SolidPaint(-771751936);
    public static final int TRANSPARENT = 0;
    private static final int STANDARD_COLOR_SCHEME_LENGTH = 4;
    private Font[] fonts = null;
    private int fontIndex = 0;
    private SolidPaint[] foregroundPaints = null;
    private int colorScheme = 0;
    private int compositeID = 0;

    public void setFont(int n) {
        if (this.fonts != null && this.fonts.length > 0) {
            if (0 <= n && n < this.fonts.length && this.fonts[n] != null) {
                this.fontIndex = n;
            } else {
                AbstractWidget.logChannel.log(10000, "RedrawContext#setFont no font available for index %1", (long)n);
            }
        } else {
            AbstractWidget.logChannel.log(10000, "RedrawContext#setFont no fonts available");
        }
    }

    public Font getCurrentFont() {
        if (this.fonts != null && this.fonts.length > this.fontIndex && this.fonts[this.fontIndex] != null) {
            return this.fonts[this.fontIndex];
        }
        AbstractWidget.logChannel.log(10000, "RedrawContext#getCurrentFont no font available for index %1", (long)this.fontIndex);
        return null;
    }

    public Font getFont(int n) {
        if (this.fonts != null && this.fonts.length > n && this.fonts[n] != null) {
            return this.fonts[n];
        }
        if (n != 0) {
            AbstractWidget.logChannel.log(10000, "RedrawContext#getFont no font available for index %1 trying to get font for index 0", (long)n);
            return this.getFont(0);
        }
        AbstractWidget.logChannel.log(10000, "RedrawContext#getFont no font available for index 0 available - no fonts available ");
        return null;
    }

    public Font[] setFonts(Font[] fontArray) {
        Font[] fontArray2 = this.fonts;
        this.fonts = fontArray;
        return fontArray2;
    }

    public SolidPaint[] setPaints(SolidPaint[] solidPaintArray) {
        SolidPaint[] solidPaintArray2 = this.foregroundPaints;
        this.foregroundPaints = solidPaintArray;
        return solidPaintArray2;
    }

    public SolidPaint[] getPaints() {
        return this.foregroundPaints;
    }

    public SolidPaint getPaint(int n) {
        if (this.foregroundPaints == null) {
            AbstractWidget.logChannel.log(10000, "RedrawContext#getCurrentPaint no paints set at RedrawContext returning defaul color");
            return cyanPaint;
        }
        int n2 = (this.colorScheme << 2) + n;
        if (0 <= n2 && n2 < this.foregroundPaints.length) {
            return Theme.graphics(this.foregroundPaints[n2]);
        }
        if (0 <= n && n < this.foregroundPaints.length) {
            AbstractWidget.logChannel.log(10000, "RedrawContext#getCurrentPaint index out of bounds for state: %1 at color scheme: %2 returning default scheme", (long)n, (long)this.colorScheme);
            return Theme.graphics(this.foregroundPaints[n]);
        }
        AbstractWidget.logChannel.log(10000, "RedrawContext#getCurrentPaint index out of bounds for state: %1 at color scheme: %2 returning default color", (long)n, (long)this.colorScheme);
        return cyanPaint;
    }

    public int getColor(int n) {
        if (this.foregroundPaints == null) {
            AbstractWidget.logChannel.log(10000, "RedrawContext#getCurrentPaint no paints set at RedrawContext returning default color");
            return cyanPaint.getColor();
        }
        int n2 = (this.colorScheme << 2) + n;
        if (0 <= n2 && n2 < this.foregroundPaints.length) {
            return Theme.text(n, this.foregroundPaints[n2].getColor());
        }
        if (0 <= n && n < this.foregroundPaints.length) {
            AbstractWidget.logChannel.log(10000, "RedrawContext#getCurrentPaint index out of bounds for state: %1 at color scheme: %2 returning default scheme", (long)n, (long)this.colorScheme);
            return Theme.text(n, this.foregroundPaints[n].getColor());
        }
        AbstractWidget.logChannel.log(10000, "RedrawContext#getCurrentPaint index out of bounds for state: %1 at color scheme: %2 returning default color", (long)n, (long)this.colorScheme);
        return cyanPaint.getColor();
    }

    /** The section of the current screen's accent, for the theme's bitmaps. */
    public int getSection() {
        if (this.foregroundPaints == null || this.foregroundPaints.length < 2) {
            return Theme.CAR;
        }
        int n = (this.colorScheme << 2) + 1;
        n = Theme.section(this.foregroundPaints[n < this.foregroundPaints.length ? n : 1].getColor());
        return n < 0 ? Theme.CAR : n;
    }

    /** The accent of the current screen, for graphics. */
    public int getAccent() {
        return this.getPaint(1).getColor();
    }

    public int setCompositeID(int n) {
        int n2 = this.compositeID;
        this.compositeID = n;
        return n2;
    }

    public int getCompositeID() {
        return this.compositeID;
    }

    public void setColorScheme(int n) {
        this.colorScheme = n;
    }

    public int getColorScheme() {
        return this.colorScheme;
    }
}

