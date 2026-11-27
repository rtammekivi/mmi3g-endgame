/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carcomfort;

import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.carcomfort.DoorLockingCapabilities;
import org.dsi.ifc.carcomfort.DoorLockingComfort;
import org.dsi.ifc.carcomfort.DoorLockingFunctionality;
import org.dsi.ifc.carcomfort.RDKCapabilities;
import org.dsi.ifc.carcomfort.RDKCurrentPressures;
import org.dsi.ifc.carcomfort.RDKCurrentTemperatures;
import org.dsi.ifc.carcomfort.RDKSensorStatus;
import org.dsi.ifc.carcomfort.RDKTargetPressures;
import org.dsi.ifc.carcomfort.RDKTireStatus;
import org.dsi.ifc.carcomfort.SeatMemory;
import org.dsi.ifc.carcomfort.SeatmemoryCapabilities;
import org.dsi.ifc.carcomfort.WiperCapabilities;

public interface DSICarComfortListener
extends DSIListener {
    public void updateSeatMemoryCapabilities(SeatmemoryCapabilities var1, int var2);

    public void updateSeatMemorySpecialPosition(int var1, int var2);

    public void updateSeatMemoryFrontLeftStopButton(boolean var1, int var2);

    public void updateSeatMemoryFrontRightStopButton(boolean var1, int var2);

    public void updateSeatMemoryRearLeftStopButton(boolean var1, int var2);

    public void updateSeatMemoryRearRightStopButton(boolean var1, int var2);

    public void updateSeatMemoryCoDriverDisplacement(boolean var1, int var2);

    public void updateSeatMemoryEasyEntryRearLeft(boolean var1, int var2);

    public void updateSeatMemoryEasyEntryRearRight(boolean var1, int var2);

    public void updateSeatMemoryRadioKeyMode(int var1, int var2);

    public void updateSeatMemoryRadioKeyPos(int var1, int var2);

    public void updateSeatMemoryRadioKeyAutomatic(boolean var1, int var2);

    public void updateSeatMemoryFPIAutomatic(boolean var1, int var2);

    public void updateSeatMemory(SeatMemory var1, int var2);

    public void updateRDKCapabilities(RDKCapabilities var1, int var2);

    public void updateRDKCurrentPressures(RDKCurrentPressures var1, int var2);

    public void updateRDKTargetPressures(RDKTargetPressures var1, int var2);

    public void updateRDKCurrentTemperatures(RDKCurrentTemperatures var1, int var2);

    public void updateRDKTireStatus(RDKTireStatus var1, int var2);

    public void updateRDKSensorStatus(RDKSensorStatus var1, int var2);

    public void updateRDKStatus(boolean var1, int var2);

    public void updateDoorLockingCapabilities(DoorLockingCapabilities var1, int var2);

    public void updateDoorLockingTheftWarning(boolean var1, int var2);

    public void updateDoorLockingMirrorProtection(boolean var1, int var2);

    public void updateDoorLockingHeckLock(boolean var1, int var2);

    public void updateDoorLockingAutoLock(boolean var1, int var2);

    public void updateDoorLockingFunctionality(DoorLockingFunctionality var1, int var2);

    public void updateDoorLockingHeckrollo(boolean var1, int var2);

    public void updateDoorLockingSunRoof(boolean var1, int var2);

    public void updateDoorLockingComfort(DoorLockingComfort var1, int var2);

    public void updateWiperCapabilities(WiperCapabilities var1, int var2);

    public void updateWiperServicePosition(boolean var1, int var2);

    public void updateWiperWinterPosition(boolean var1, int var2);

    public void updateWiperTearsWiping(boolean var1, int var2);

    public void updateWiperRearWiping(boolean var1, int var2);

    public void updateWiperRainSensor(boolean var1, int var2);

    public void updateWiperRainSensorConfig(int var1, int var2);

    public void acknowledgeRDKEducateSensors();

    public void acknowledgeRDKSavePressures();
}

