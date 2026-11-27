/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.event;

import de.audi.atip.hmi.event.ATIPEvent;
import de.audi.atip.hmi.event.ATIPEventListener;

public class ATIPNotifyEvent
extends ATIPEvent {
    public static final int FIRST_ID = 10601;
    public static final int TIMER_FIRED = 10601;
    public static final int TIMER_CANCELLED = 10602;
    public static final int BITMAP_PRELOADED = 10603;
    public static final int NAV_RESET_COMPLETE = 10604;
    public static final int XY_ID = 10605;
    public static final int LAST_ID = 10605;

    public ATIPNotifyEvent(ATIPEventListener aTIPEventListener, int n) {
        super(aTIPEventListener, n);
    }

    String type2Text() {
        switch (this.getID()) {
            case 10601: {
                return "TIMER_FIRED";
            }
            case 10602: {
                return "TIMER_CANCELLED";
            }
            case 10603: {
                return "BITMAP_PRELOADED";
            }
            case 10604: {
                return "NAV_RESET_COMPLETE";
            }
        }
        return "<UNKNOWN>";
    }

    public String toString() {
        return "de.audi.atip.hmi.event.ATIPNotifyEvent: [" + this.getPosted() + "] type = " + this.type2Text() + " (" + this.getID() + ")";
    }
}

