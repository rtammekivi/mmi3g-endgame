/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.modelaccess;

import de.audi.atip.hmi.modelaccess.SpellerModelGUI;

public interface SpellerModelAsiaGUI
extends SpellerModelGUI {
    public String getPhonetic();

    public void textChanged(String var1, String var2);

    public void textChanged(String var1, String var2, char var3);
}

