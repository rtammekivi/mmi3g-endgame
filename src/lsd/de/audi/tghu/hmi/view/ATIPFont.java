/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import fi.hybrid.hwg.Font;

public class ATIPFont {
    private Font hwgFont = null;

    protected ATIPFont(Font font) {
        this.hwgFont = font;
    }

    public Font getFont() {
        return this.hwgFont;
    }
}

