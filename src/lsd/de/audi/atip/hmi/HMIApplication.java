/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi;

import de.audi.atip.hmi.model.HMIModel;
import de.audi.atip.hmi.modelaccess.ButtonModelGUI;

public interface HMIApplication {
    public static final int VIRTUAL_BUTTON_HK_PREV = 1;
    public static final int VIRTUAL_BUTTON_HK_NEXT = 2;
    public static final int VIRTUAL_BUTTON_ON_OFF = 3;
    public static final int VIRTUAL_BUTTON_MFL_VOLUME = 4;
    public static final int VIRTUAL_BUTTON_RC_AC = 5;
    public static final int VIRTUAL_BUTTON_HK_INFO = 6;
    public static final String PROP_KEY_APP_NAME = "ApplicationName";
    public static final String PROP_KEY_MODULE_ID = "moduleID";

    public int getId();

    public HMIModel getModel(int var1);

    public HMIModel[] getModels();

    public ButtonModelGUI getVirtualButton(int var1);

    public ButtonModelGUI[] getVirtualButtons();

    public void popupVisible(int var1);

    public void popupHidden(int var1);

    public void popupRemoved(int var1);

    public void screenVisible(int var1);

    public void screenHidden(int var1);
}

