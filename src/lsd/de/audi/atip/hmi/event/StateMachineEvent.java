/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.event;

import de.audi.atip.hmi.event.ATIPEvent;
import de.audi.atip.hmi.event.ATIPEventListener;

public class StateMachineEvent
extends ATIPEvent {
    public static final int STATEMACHINE_FIRST = 10201;
    public static final int TRIGGER_STATEMACHINE = 10201;
    public static final int STATEMACHINE_LAST = 10201;
    private int smID = -1;
    private int smEventID = -1;

    public StateMachineEvent(ATIPEventListener aTIPEventListener, int n, int n2, int n3) {
        super(aTIPEventListener, n);
        this.smID = n2;
        this.smEventID = n3;
    }

    public int getStateMachineID() {
        return this.smID;
    }

    public int getSMEventID() {
        return this.smEventID;
    }

    public String toString() {
        return "de.audi.atip.hmi.event.StateMachineEvent: [" + this.getPosted() + "] StateMachineID = " + this.getStateMachineID() + " SMEventID = " + this.getSMEventID();
    }
}

