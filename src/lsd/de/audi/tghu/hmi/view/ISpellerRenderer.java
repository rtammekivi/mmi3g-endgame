/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.tghu.hmi.view.ListWidget;

public interface ISpellerRenderer {
    public static final int FONT_CHARSET = 0;
    public static final int FONT_CONTROLSET = 1;
    public static final int FONT_DIGITS = 2;
    public static final int FONT_TEXT_INPUT = 3;
    public static final int FONT_ZOOMED = 4;
    public static final int FONT_ZOOMED_TEXT = 5;
    public static final int CAMOUFLAGE_CHARACTER = 1;

    public void setSubmitTextIDs(int[] var1);

    public void setPreviewList(ListWidget var1);

    public void setCamouflage(int var1);

    public void setPosition(int var1, int var2, int var3, boolean var4);

    public void setPossibleCompletion(String var1);

    public void setMatchCount(int var1);

    public void setMatchCountVisible(boolean var1);

    public void refreshView(String var1, int var2);

    public void setAutoGrouping(int var1, char var2);

    public void updatePreviewList(boolean var1);

    public void listSizeChanged(ListWidget var1);
}

