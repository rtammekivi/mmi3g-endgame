/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.statemachine.ap;

import de.audi.atip.statemachine.ActionProxy;

public interface CarActionProxy
extends ActionProxy {
    public static final int SCREEN_ACC = 1;
    public static final int SCREEN_CABINLIGHT = 2;
    public static final int SCREEN_APS = 3;
    public static final int SCREEN_PREVIEW = 4;
    public static final int SCREEN_LANEASSIST = 5;
    public static final int SCREEN_SIDEASSIST = 6;
    public static final int SCREEN_EXTLIGHT = 7;
    public static final int SCREEN_BATTERY = 8;
    public static final int SCREEN_VIN = 9;
    public static final int SCREEN_WINDOW = 10;
    public static final int SCREEN_INSTR_COMP = 11;
    public static final int SCREEN_OILLEVEL = 12;
    public static final int SCREEN_RDK = 13;
    public static final int SCREEN_WIPER = 14;
    public static final int SCREEN_SIA = 15;
    public static final int SCREEN_SEAT = 16;
    public static final int SCREEN_LOCK = 17;
    public static final int SCREEN_CHARISMA = 18;
    public static final int SCREEN_PAUSE = 19;

    public void browserScreenEntered();

    public void browserScreenEnteredByHistory();

    public void browserScreenExited();

    public void setAccessControlModel(int var1);

    public void seatMovementScreenExited();

    public void parkingSettingsReturned(int var1);

    public void climateTimerScreenEntered();
}

