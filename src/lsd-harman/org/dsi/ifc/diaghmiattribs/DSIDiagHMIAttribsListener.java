/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.diaghmiattribs;

import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.diaghmiattribs.UnitTypes;

public interface DSIDiagHMIAttribsListener
extends DSIListener {
    public void updateSwitchUser(int var1, int var2);

    public void updateDeleteMemory(int var1, int var2);

    public void updateHMIState(int var1, int var2);

    public void updateTrafficProgramState(int var1, int var2);

    public void updateEngineeringMenuState(int var1, int var2);

    public void updatePopUpFlag(int var1, int var2);

    public void updateMenuTimeOut(long var1, int var3);

    public void updateDiagnosticMode(int var1, int var2);

    public void updateUnitSettings(UnitTypes var1, int var2);

    public void updateTestPictureDisplay(short var1, int var2);

    public void updateSourceSwitch(int var1, int var2);

    public void updatePmlPassword(boolean var1, int var2);

    public void updatePmlLevel(boolean var1, int var2);
}

