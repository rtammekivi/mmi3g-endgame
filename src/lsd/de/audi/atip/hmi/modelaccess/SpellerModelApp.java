/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.modelaccess;

import de.audi.atip.hmi.model.SpellerListener;
import de.audi.atip.hmi.modelaccess.HMIModelApp;

public interface SpellerModelApp
extends HMIModelApp {
    public static final int BUTTON_DEFAULT = -1;
    public static final int BUTTON_OFF = 0;
    public static final int BUTTON_ON = 1;
    public static final int EXIT_DEFAULT = -1;
    public static final int EXIT_OK = 0;
    public static final int EXIT_LIST = 1;
    public static final int EXIT_IMPORT = 2;
    public static final int EXIT_OPTIONS = 3;
    public static final int EXIT_SEARCH = 4;

    public void setMaxLength(int var1);

    public int getMaxLength();

    public void setMinLength(int var1);

    public int getMinLength();

    public void setSpellerListener(SpellerListener var1);

    public void setText(String var1);

    public String getText();

    public void clear();

    public void setControlButtonStates(int var1, int var2);

    public void setExitButtonText(int var1);

    public void setCommandAvailable(int var1, boolean var2);
}

