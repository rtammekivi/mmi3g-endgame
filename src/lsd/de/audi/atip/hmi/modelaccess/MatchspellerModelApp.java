/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.modelaccess;

import de.audi.atip.hmi.model.MatchSpellerListener;
import de.audi.atip.hmi.modelaccess.HMIModelApp;

public interface MatchspellerModelApp
extends HMIModelApp {
    public static final int BUTTON_DEFAULT = -1;
    public static final int BUTTON_OFF = 0;
    public static final int BUTTON_ON = 1;

    public void setMinLength(int var1);

    public int getMinLength();

    public void setMaxLength(int var1);

    public int getMaxLength();

    public void setSpellerListener(MatchSpellerListener var1);

    public void setText(String var1);

    public int getMatchCount();

    public String getText();

    public void setValidChars(String var1);

    public void setValidChars(String var1, int var2);

    public void setValidChars(String var1, int var2, int var3);

    public String getValidChars();

    public void setZIPFlag(boolean var1);

    public boolean getZIPFlag();

    public void clear();

    public void setUniqueMatch(boolean var1);

    public void setMatchCount(int var1);

    public void setMatchCount(int var1, int var2);

    public void setFullMatch(boolean var1);

    public void setCompletionText(String var1);

    public void setCommandAvailable(int var1, boolean var2);

    public void setLanguage(int var1);

    public void setCountryAbbreviation(String var1);

    public String getCountryAbbreviation();
}

