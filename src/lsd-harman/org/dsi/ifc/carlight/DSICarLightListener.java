/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carlight;

import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.carlight.ExtLightCapabilities;
import org.dsi.ifc.carlight.IntLightCapabilities;

public interface DSICarLightListener
extends DSIListener {
    public void updateATTR_INTLIGHT_CAPABILITIES(IntLightCapabilities var1, int var2);

    public void updateATTR_INTLIGHT_ACTIVE_PROFILE(int var1, int var2);

    public void updateATTR_INTLIGHT_STANDARD(int var1, int var2);

    public void updateATTR_INTLIGHT_HIGHWAY(int var1, int var2);

    public void updateATTR_INTLIGHT_CITY(int var1, int var2);

    public void updateATTR_INTLIGHT_COCKPIT(int var1, int var2);

    public void updateATTR_INTLIGHT_FOND(int var1, int var2);

    public void updateATTR_INTLIGHT_ADDON1(int var1, int var2);

    public void updateATTR_INTLIGHT_ADDON2(int var1, int var2);

    public void updateATTR_EXTLIGHT_CAPABILITIES(ExtLightCapabilities var1, int var2);

    public void updateATTR_EXTLIGHT_COMING_HOME(int var1, int var2);

    public void updateATTR_EXTLIGHT_LEAVING_HOME(boolean var1, int var2);

    public void updateATTR_EXTLIGHT_SWITCH_ON_SENSITIVITY(int var1, int var2);

    public void updateATTR_EXTLIGHT_FULL_BEAM(boolean var1, int var2);

    public void updateATTR_EXTLIGHT_DAYLIGHT(boolean var1, int var2);

    public void updateATTR_EXTLIGHT_TOURIST_LIGHT(boolean var1, int var2);
}

