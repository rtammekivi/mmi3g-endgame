/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.model;

import de.audi.atip.hmi.model.SpellerListener;

public interface MatchSpellerListener
extends SpellerListener {
    public void textChanged(int var1, String var2, char var3);

    public void commandPressed(int var1, int var2);
}

