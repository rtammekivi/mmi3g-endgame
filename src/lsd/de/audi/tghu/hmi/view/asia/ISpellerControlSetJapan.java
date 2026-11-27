/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.asia;

import de.audi.tghu.hmi.view.ISpellerControlSet;
import de.audi.tghu.hmi.view.asia.ISpellerControllerJapan;

public interface ISpellerControlSetJapan
extends ISpellerControlSet {
    public static final int SHOW_HIRAGANA = 0;
    public static final int SHOW_KATAKANA = 1;
    public static final int SHOW_ROMAJI = 2;
    public static final int SHOW_LATIN = 3;
    public static final int SHOW_DIGITS = 4;

    public void setController(ISpellerControllerJapan var1);

    public void setControlState(int var1, int var2);
}

