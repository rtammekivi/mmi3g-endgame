/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.modelaccess;

import de.audi.atip.hmi.modelaccess.ButtonModelGUI;

public interface ChoiceModelGUI
extends ButtonModelGUI {
    public int getValue();

    public void itemSelected(int var1, int var2);

    public void joyN();

    public void joyNW();

    public void joyW();

    public void joySW();

    public void joyS();

    public void joySE();

    public void joyE();

    public void joyNE();

    public void joyIdle();
}

