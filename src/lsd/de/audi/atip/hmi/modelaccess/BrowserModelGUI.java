/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.modelaccess;

import de.audi.atip.hmi.modelaccess.HMIModelGUI;

public interface BrowserModelGUI
extends HMIModelGUI {
    public void keyPressed(int var1);

    public void keyReleased(int var1);

    public void keyTyped(int var1);

    public void decrement(int var1);

    public void increment(int var1);

    public void moveNW(int var1);

    public void moveN(int var1);

    public void moveNE(int var1);

    public void moveE(int var1);

    public void moveSE(int var1);

    public void moveS(int var1);

    public void moveSW(int var1);

    public void moveW(int var1);
}

