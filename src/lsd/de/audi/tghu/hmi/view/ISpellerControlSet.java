/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.tghu.hmi.view.HMITerminalImpl;

public interface ISpellerControlSet {
    public void initialize(HMITerminalImpl var1);

    public boolean isPositionEnabled(int var1);

    public void setCharSet(int var1);

    public int getLength();

    public void setLanguage(int var1);

    public void setCountry(String var1);

    public void setEnabled(int var1, boolean var2);

    public boolean isEnabled(int var1);

    public void setExitType(int var1);

    public int getExitType();

    public int getPositionOfControl(int var1);

    public int getControlType(int var1);
}

