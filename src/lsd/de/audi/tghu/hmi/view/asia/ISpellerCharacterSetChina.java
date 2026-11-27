/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.asia;

import de.audi.tghu.hmi.view.ISpellerCharacterSet;
import de.audi.tghu.hmi.view.asia.ISpellerControllerChina;

public interface ISpellerCharacterSetChina
extends ISpellerCharacterSet {
    public void setController(ISpellerControllerChina var1);

    public boolean processPinYinMatching(String var1);
}

