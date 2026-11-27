/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.combi;

import de.audi.atip.hmi.combi.CombiElementBank;

public interface CombiWidget {
    public void setLogicalWidgetID(int var1);

    public boolean isFrame();

    public boolean isCell();

    public void addDirtyCombiElements(CombiElementBank var1, boolean var2);

    public void setDirtyFlag(boolean var1);
}

