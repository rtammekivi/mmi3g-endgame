/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.modelaccess;

import de.audi.atip.hmi.modelaccess.HMIModelGUI;

public interface SpellerModelGUI
extends HMIModelGUI {
    public static final int BUTTON_DEFAULT = -1;
    public static final int BUTTON_OFF = 0;
    public static final int BUTTON_ON = 1;
    public static final int EXIT_DEFAULT = -1;
    public static final int EXIT_OK = 0;
    public static final int EXIT_LIST = 1;
    public static final int EXIT_IMPORT = 2;
    public static final int EXIT_OPTIONS = 3;
    public static final int EXIT_SEARCH = 4;

    public void textChanged(String var1, char var2);

    public boolean isEmpty();

    public int getMaxLength();

    public int getMinLength();

    public String getText();

    public int getDeleteButtonState();

    public int getExitButtonState();

    public int getExitButtonText();

    public void keyPressed();

    public void keyReleased();

    public void keyTyped();

    public boolean getCommandAvailable(int var1);

    public void commandPressed(int var1);
}

