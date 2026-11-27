/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.asia;

import de.audi.tghu.hmi.view.ISpellerRenderer;
import de.audi.tghu.hmi.view.asia.ISpellerCharacterSetChina;
import de.audi.tghu.hmi.view.asia.ISpellerControlSetChina;

public interface ISpellerRendererChina
extends ISpellerRenderer {
    public ISpellerCharacterSetChina getCharacterSet();

    public ISpellerControlSetChina getControlSet();

    public void setSpellerMode(int var1);
}

