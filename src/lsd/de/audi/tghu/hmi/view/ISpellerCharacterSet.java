/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.tghu.hmi.view.HMITerminalImpl;

public interface ISpellerCharacterSet {
    public void initialize(HMITerminalImpl var1);

    public boolean isPositionEnabled(int var1);

    public void setCharSet(int var1);

    public int getLength();

    public void setLanguage(int var1);

    public void setCountry(String var1);

    public void enableAll();

    public void disableAll(boolean var1);

    public boolean[] processMatching(String var1, int[] var2);

    public int keyReleased(int var1);

    public boolean isMatchOnSet(int var1);

    public int getNearestCharacterPosition(int var1);

    public void storeCharSet();

    public void setCharPositionX(int var1);

    public void setCharPositionY(int var1);

    public void setCharAngle(float var1);
}

