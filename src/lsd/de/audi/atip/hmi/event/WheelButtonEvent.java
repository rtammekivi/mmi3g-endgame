/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.event;

import de.audi.atip.hmi.event.ATIPEventListener;
import de.audi.atip.hmi.event.KeyEvent;

public class WheelButtonEvent
extends KeyEvent {
    public static final int RIGHTTURN = 0;
    public static final int LEFTTURN = 1;
    private int direction;
    private int clickCount;

    public WheelButtonEvent(ATIPEventListener aTIPEventListener, int n, long l, int n2, int n3, int n4) {
        super(aTIPEventListener, n, l, n2);
        this.direction = n3;
        this.clickCount = n4;
    }

    public int getDirection() {
        return this.direction;
    }

    public int getClickCount() {
        return this.clickCount;
    }

    String direction2Text() {
        switch (this.direction) {
            case 0: {
                return "RIGHTTURN";
            }
            case 1: {
                return "LEFTTURN";
            }
        }
        return "<UNKNOWN>";
    }

    public String toString() {
        return "de.audi.atip.hmi.event.WheelButtonEvent: keyCode = " + this.keycode2Text() + " (" + this.getKeyCode() + "), direction = " + this.direction2Text() + " (" + this.direction + "), count = " + this.clickCount;
    }
}

