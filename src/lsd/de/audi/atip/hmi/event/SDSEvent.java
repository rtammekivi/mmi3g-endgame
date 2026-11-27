/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.event;

import de.audi.atip.hmi.event.ATIPEvent;
import de.audi.atip.hmi.event.ATIPEventListener;

public class SDSEvent
extends ATIPEvent {
    public static final int SDSEvent_FIRST = 10701;
    public static final int SDS_COMMAND = 10701;
    public static final int SDSEvent_LAST = 10701;
    public static final int FIRST = 1;
    public static final int LAST = 2;
    public static final int UP = 3;
    public static final int DOWN = 4;
    public static final int ROW = 5;
    private int commandId;
    private int sdsCommand;
    private int value;

    public SDSEvent(ATIPEventListener aTIPEventListener, int n, int n2, int n3) {
        super(aTIPEventListener, n);
        this.commandId = n2;
        this.sdsCommand = n3;
    }

    public SDSEvent(ATIPEventListener aTIPEventListener, int n, int n2, int n3, int n4) {
        super(aTIPEventListener, n);
        this.commandId = n2;
        this.sdsCommand = n3;
        this.value = n4;
    }

    public int getCommandId() {
        return this.commandId;
    }

    public void setCommandId(int n) {
        this.commandId = n;
    }

    public int getSDSCommand() {
        return this.sdsCommand;
    }

    public void setSDSCommand(int n) {
        this.sdsCommand = n;
    }

    public int getValue() {
        return this.value;
    }

    public void setValue(int n) {
        this.value = n;
    }

    public String toString() {
        return "de.audi.atip.hmi.event.SDSEvent: [" + this.getPosted() + "] CommandId = " + this.getCommandId() + " SDSCommand = " + this.getSDSCommand();
    }
}

