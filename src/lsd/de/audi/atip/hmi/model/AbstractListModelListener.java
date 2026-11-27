/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.model;

import de.audi.atip.hmi.model.ListRow;

public interface AbstractListModelListener {
    public static final byte FASTSCROLLING_UP = 0;
    public static final byte FASTSCROLLING_DOWN = 1;

    public void itemFocused(int var1, ListRow var2, int var3, int var4);

    public void itemSelected(int var1, ListRow var2, int var3);

    public void rebuildListFromStart(int var1);

    public void rebuildListFromEnd(int var1);

    public void fastScrolling(int var1, byte var2, ListRow var3);

    public void scrollingActive(int var1, boolean var2);
}

