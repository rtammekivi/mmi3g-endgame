/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.tghu.hmi.view.MenuItem;

public interface IMenuManager {
    public static final int UP = 1;
    public static final int DOWN = -1;

    public int getTabulatorPosition(int var1);

    public void comboBoxStateChanged(boolean var1);

    public void selectionChanged(MenuItem var1, int var2, int var3);

    public void sizeChanged(MenuItem var1, boolean var2, int var3);

    public void sizeChanged(MenuItem var1, boolean var2, int var3, int var4, int var5, int var6);

    public void visibilityChanged(MenuItem var1);

    public int getPaintAreaWidth();

    public void setPageCount(int var1, int var2);

    public void moveViewport(int var1, int var2);
}

