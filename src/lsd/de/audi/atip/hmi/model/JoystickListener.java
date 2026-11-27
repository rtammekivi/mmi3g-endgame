/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.model;

import de.audi.atip.hmi.model.ChoiceListener;

public interface JoystickListener
extends ChoiceListener {
    public void stickN(int var1);

    public void stickNW(int var1);

    public void stickW(int var1);

    public void stickSW(int var1);

    public void stickS(int var1);

    public void stickSE(int var1);

    public void stickE(int var1);

    public void stickNE(int var1);

    public void stickIdle(int var1);
}

