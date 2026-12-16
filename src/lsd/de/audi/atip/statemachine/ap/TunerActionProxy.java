/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.statemachine.ap;

import de.audi.atip.statemachine.ActionProxy;

public interface TunerActionProxy
extends ActionProxy {
    public static final int MFL_MODE = 0;
    public static final int MFL_SCROLL = 1;

    public void autostoreStarted();

    public void autostoreAborted();

    public void deleteModeActivated();

    public void deleteModeDeactivated();

    public void functionWheelEntered();

    public void functionWheelLeft();

    public void hmiActivated();

    public void hmiDeactivated();

    public void memoryListEntered();

    public void setupEntered();

    public void setupLeft();

    public void stationListEntered();

    public void storeModeActivated();

    public void storeModeDeactivated();

    public void fmPtyFilterLeft();

    public void tunMainMenuScanLeft();

    public void tunBandEntered();

    public void tunBandLeft();

    public void tunTmpBandChangeEntered();

    public void tunTmpBandChangeLeft();

    public void browserScreenEntered();

    public void browserScreenLeft();

    public void audioFocusLost();

    public void releaseAudio();

    public void takeAudio();

    public void combiStationListEntered(int var1);

    public void combiMemoryListEntered();

    public void combiMemoryListLeft();

    public void taVolumeAdjustmentActivated();

    public void taVolumeAdjustmentDeactivated();

    public void advisoryCanceled();

    public void tpMemoListEntered();

    public void tpMemoListLeft();
}

