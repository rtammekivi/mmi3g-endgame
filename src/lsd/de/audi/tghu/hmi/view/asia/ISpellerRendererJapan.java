/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.asia;

import de.audi.tghu.hmi.view.ISpellerRenderer;
import de.audi.tghu.hmi.view.asia.ISpellerCharacterSetJapan;
import de.audi.tghu.hmi.view.asia.ISpellerControlSetJapan;

public interface ISpellerRendererJapan
extends ISpellerRenderer {
    public ISpellerCharacterSetJapan getCharacterSet();

    public ISpellerControlSetJapan getControlSet();

    public void setSubelementPosition(int var1);

    public void setSpellerMode(int var1);

    public void setConversionGroup(String var1, int var2, int var3);

    public void setShowSubChars(boolean var1);

    public boolean getShowSubChars();
}

