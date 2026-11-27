/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.view;

import de.audi.atip.hmi.HMITerminal;
import de.audi.atip.hmi.event.KeyListener;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.event.SDSEvent;
import de.audi.atip.hmi.event.TouchEventListener;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.hmi.view.HMIView;

public interface Screen
extends KeyListener,
TouchEventListener {
    public static final int EVENTPROCESSING_DEFAULT = 0;
    public static final int EVENTPROCESSING_HIDDEN = 1;

    public HMIView[] getViews();

    public int[] getConditionIDs();

    public int[] getReplacementIDs();

    public int getPriority();

    public void disconnecting();

    public void connected(boolean var1);

    public int getID();

    public void processModelUpdateEvent(ModelUpdateEvent var1);

    public void processSDSEvent(SDSEvent var1);

    public void setTerminal(HMITerminal var1);

    public void setState(int[] var1);

    public HMITerminal getTerminal();

    public int getTerminalID();

    public void setLocked(boolean var1);

    public AbstractScreenFactory getScreenFactory();

    public void paint();

    public int getEventProcessing();
}

