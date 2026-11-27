/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.asia;

import de.audi.tghu.hmi.view.ISpellerCharacterSet;
import de.audi.tghu.hmi.view.asia.ISpellerControllerJapan;

public interface ISpellerCharacterSetJapan
extends ISpellerCharacterSet {
    public void setController(ISpellerControllerJapan var1);

    public boolean processRomajiMatching(String var1);

    public int getSubelementLength(int var1);

    public boolean isSubelementEnabled(int var1, int var2);

    public void enableCharacter(char var1, boolean var2);
}

