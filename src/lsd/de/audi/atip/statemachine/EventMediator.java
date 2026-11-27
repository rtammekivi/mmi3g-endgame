/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.statemachine;

import de.audi.atip.hmi.event.ModelUpdateEvent;

public interface EventMediator {
    public boolean isStarted();

    public void start();

    public void stop();

    public boolean isActive();

    public int activate(boolean var1);

    public int reactivate(boolean var1);

    public void deactivate();

    public boolean locksScreen();

    public void processUpdate(ModelUpdateEvent var1);
}

