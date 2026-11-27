/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.base.Framework;
import de.audi.atip.log.LogChannel;

public interface ISpellerController {
    public static final String CHARACTER_ENCODING = "UTF-16BE";
    public static final LogChannel spellerLogCh = Framework.getLogChannel("Fw.Widgets.Speller");
    public static final int UNLOCKED = 0;
    public static final int LOCKED = 1;
    public static final int DISABLED = 2;

    public void setSpellerType(int var1);

    public void setTextUpdate(boolean var1);

    public void setExitType(int var1);

    public int getLocked();
}

