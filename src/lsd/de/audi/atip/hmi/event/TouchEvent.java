/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.event;

import de.audi.atip.hmi.event.ATIPEvent;
import de.audi.atip.hmi.event.ATIPEventListener;

public class TouchEvent
extends ATIPEvent {
    public static final int TOUCH_SCREEN_EVENT_FIRST = 10401;
    public static final int TOUCH_SCREEN_PRESSED = 10401;
    public static final int TOUCH_SCREEN_RELEASED = 10402;
    public static final int TOUCH_SCREEN_CLICKED = 10403;
    public static final int TOUCH_SCREEN_LAST = 10403;
    private long when;
    private int touchCode;
    private int x;
    private int y;

    public TouchEvent(ATIPEventListener aTIPEventListener, int n, int n2, int n3, int n4) {
        super(aTIPEventListener, n);
        this.touchCode = n2;
        this.x = n3;
        this.y = n4;
    }

    public TouchEvent(ATIPEventListener aTIPEventListener, int n, long l, int n2, int n3, int n4) {
        super(aTIPEventListener, n);
        this.when = l;
        this.touchCode = n2;
        this.x = n3;
        this.y = n4;
    }

    public int getCode() {
        return this.touchCode;
    }

    public long getWhen() {
        return this.when;
    }

    public String toString() {
        return "de.audi.atip.hmi.event.TouchScreenEvent: [" + this.getPosted() + "] type = " + this.type2Text() + " (" + this.getID() + "), touchCode = " + this.touchCode2Text() + " (" + this.touchCode + ")";
    }

    String touchCode2Text() {
        switch (this.touchCode) {
            case 10401: {
                return "TOUCH_SCREEN_PRESSED";
            }
            case 10402: {
                return "TOUCH_SCREEN_RELEASED";
            }
            case 10403: {
                return "TOUCH_SCREEN_CLICKED";
            }
        }
        return null;
    }

    String type2Text() {
        switch (this.touchCode) {
            case 10401: {
                return "TOUCH_SCREEN_PRESSED";
            }
            case 10402: {
                return "TOUCH_SCREEN_RELEASED";
            }
            case 10403: {
                return "TOUCH_SCREEN_CLICKED";
            }
        }
        return null;
    }

    public int getX() {
        return this.x;
    }

    public int getY() {
        return this.y;
    }
}

