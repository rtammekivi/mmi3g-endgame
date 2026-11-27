/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.modelaccess;

import de.audi.atip.hmi.modelaccess.HMIModelGUI;

public interface MatchspellerModelGUI
extends HMIModelGUI {
    public static final int BUTTON_DEFAULT = -1;
    public static final int BUTTON_OFF = 0;
    public static final int BUTTON_ON = 1;

    public boolean isEmpty();

    public int getMaxLength();

    public int getMinLength();

    public String getText();

    public String getValidChars();

    public int getDeleteButtonState();

    public int getExitButtonState();

    public int getMatchCountVisibility();

    public void keyPressed();

    public void keyReleased();

    public void keyTyped();

    public void textChanged(String var1, char var2);

    public boolean isUniqueMatch();

    public boolean isFullMatch();

    public void setFullMatch(boolean var1);

    public int getMatchCount();

    public String getCompletionText();

    public boolean getCommandAvailable(int var1);

    public void commandPressed(int var1);

    public int getLanguage();

    public String getCountryAbbreviation();
}

