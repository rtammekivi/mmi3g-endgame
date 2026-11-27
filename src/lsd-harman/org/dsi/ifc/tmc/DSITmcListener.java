/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.tmc;

import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.tmc.TmcMessageExt;

public interface DSITmcListener
extends DSIListener {
    public void updateEventsOnRoute(long var1, int var3);

    public void updateEventsTotal(long var1, int var3);

    public void updateLocationTableAvailable(boolean var1, int var2);

    public void updateEtcLanguage(int var1, int var2);

    public void tmcState(int var1, int var2);

    public void updateIsEngineeringMode(boolean var1, int var2);

    public void updateCurrentLanguage(String var1, int var2);

    public void updateIsTmcProAvailable(boolean var1, int var2);

    public void phonemesForTmcMsg(String var1, String var2, String var3, String var4, String var5);

    public void windowChange(long var1);

    public void tmcWindowOne(TmcMessageExt[] var1, long var2, int var4);

    public void tmcWindowTwo(TmcMessageExt[] var1, long var2, int var4);

    public void tmcWindowThree(TmcMessageExt[] var1, long var2, int var4);
}

