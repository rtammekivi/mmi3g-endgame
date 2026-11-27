/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.interapp.navtmc;

public interface TMCService {
    public static final long TMC_REPEAT_MIN_TIMESLOT = 2000L;
    public static final int TMC_REPEAT_SUCCESS = 0;
    public static final int TMC_REPEAT_NO_MESSAGE_AVAILABLE = 1;
    public static final int TMC_REPEAT_NO_TIMESLOT = 2;
    public static final int TMC_ABORTED = 3;

    public void updateDistanceToDestination(long var1);

    public void updateTimeToNextAnnouncement(long var1);

    public void updateRgActive(boolean var1);

    public void updateDynamicRgActive(boolean var1);

    public void updateRcci();

    public int repeatOrAbortTmcMessageReadOutSince(long var1);
}

