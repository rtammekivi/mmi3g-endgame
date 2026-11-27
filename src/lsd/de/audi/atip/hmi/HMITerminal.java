/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi;

import de.audi.atip.hmi.IRootWindow;
import de.audi.atip.hmi.view.IAnimationController;
import de.audi.atip.hmi.view.IGUIManager;
import de.audi.atip.hmi.view.IImageLoader;

public interface HMITerminal {
    public static final int MAIN = 0;
    public static final int CLUSTER = 1;
    public static final int REAR_SEAT1 = 2;
    public static final int REAR_SEAT2 = 3;
    public static final int MAX_TERMINALS = 4;

    public void setRootWindow(IRootWindow var1);

    public IAnimationController getIAnimationController();

    public void start();

    public void stop();

    public boolean isStarted();

    public IGUIManager getGUIManager();

    public IImageLoader getImageLoader();
}

