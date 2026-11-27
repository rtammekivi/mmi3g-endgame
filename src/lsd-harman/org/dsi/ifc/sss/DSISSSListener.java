/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.sss;

import org.dsi.ifc.base.DSIListener;

public interface DSISSSListener
extends DSIListener {
    public void updateGcfState(int var1, int var2);

    public void updateAvailableLanguages(String[] var1, int var2);

    public void gcfCommand(String var1);

    public void setLanguage(int var1);
}

