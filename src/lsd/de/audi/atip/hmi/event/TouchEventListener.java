/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.event;

import de.audi.atip.hmi.event.TouchEvent;

public interface TouchEventListener {
    public void touchScreenPressed(TouchEvent var1);

    public void touchScreenReleased(TouchEvent var1);

    public void touchScreenPositionMoved(TouchEvent var1);
}

