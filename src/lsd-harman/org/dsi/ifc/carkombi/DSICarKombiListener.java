/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carkombi;

import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.carkombi.SBCCapabilities;
import org.dsi.ifc.carkombi.SBCMenueDisplayCapabilities;
import org.dsi.ifc.carkombi.SBCWarningSpeed;
import org.dsi.ifc.carkombi.SBordComputerDisplayData;
import org.dsi.ifc.carkombi.SClockDate;
import org.dsi.ifc.carkombi.SClockModus;
import org.dsi.ifc.carkombi.SClockTime;
import org.dsi.ifc.carkombi.SOilInspectionService;
import org.dsi.ifc.carkombi.SSIACapabilities;
import org.dsi.ifc.carkombi.SServiceInformation;
import org.dsi.ifc.carkombi.SSettingsCapabilities;

public interface DSICarKombiListener
extends DSIListener {
    public void updateSIAServiceData(SServiceInformation var1, int var2);

    public void updateSIAOilInspection(SOilInspectionService var1, int var2);

    public void updateClockDate(SClockDate var1, int var2);

    public void updateClockTime(SClockTime var1, int var2);

    public void updateClockSource(SClockModus var1, int var2);

    public void updateBCDisplay(SBordComputerDisplayData var1, int var2);

    public void updateBCWarningVelocity(SBCWarningSpeed var1, int var2);

    public void updateShiftUpIndicationStatus(boolean var1, int var2);

    public void updateLanguage(int var1, int var2);

    public void updateTemperatureUnit(int var1, int var2);

    public void updateDistanceUnit(int var1, int var2);

    public void updateDistanceSpeedUnit(int var1, int var2);

    public void updatePressureUnit(int var1, int var2);

    public void updateVolumeUnit(int var1, int var2);

    public void updateConsumptionUnit(int var1, int var2);

    public void updateClockFormat(int var1, int var2);

    public void updateDateFormat(int var1, int var2);

    public void updateBCCapabilities(SBCCapabilities var1, int var2);

    public void updateSIACapabilities(SSIACapabilities var1, int var2);

    public void updateSettingsCapabilites(SSettingsCapabilities var1, int var2);

    public void updateBCDisplayMenueCapabilities(SBCMenueDisplayCapabilities var1, int var2);

    public void updateBCLangauge(String var1, int var2);

    public void updateClockDateByUserIsChanged(boolean var1, int var2);
}

