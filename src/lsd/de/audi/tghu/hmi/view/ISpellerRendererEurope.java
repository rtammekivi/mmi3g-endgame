/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.tghu.hmi.view.ISpellerCharacterSetEurope;
import de.audi.tghu.hmi.view.ISpellerControlSetEurope;
import de.audi.tghu.hmi.view.ISpellerRenderer;

public interface ISpellerRendererEurope
extends ISpellerRenderer {
    public ISpellerCharacterSetEurope getCharacterSet();

    public ISpellerControlSetEurope getControlSet();
}

