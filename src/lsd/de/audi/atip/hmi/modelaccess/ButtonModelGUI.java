/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.modelaccess;

import de.audi.atip.hmi.modelaccess.HMIModelGUI;

public interface ButtonModelGUI
extends HMIModelGUI {
    public boolean getPressed();

    public void keyPressed();

    public void keyReleased();

    public void keyTyped();
}

