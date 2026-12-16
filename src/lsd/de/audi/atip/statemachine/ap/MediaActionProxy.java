/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.statemachine.ap;

import de.audi.atip.statemachine.ActionProxy;

public interface MediaActionProxy
extends ActionProxy {
    public static final int APP_TV = 0;
    public static final int APP_AV = 1;
    public static final int APP_DVD = 2;
    public static final int APP_MEDIA = 3;
    public static final int VIDEO_SETTING_CONTRAST = 0;
    public static final int VIDEO_SETTING_BRIGHTNESS = 1;
    public static final int VIDEO_SETTING_COLOR = 2;
    public static final int VIDEO_SETTING_TINT = 3;
    public static final int COMBI_LIST_ENTERED_VIA_SCROLLING = 1;
    public static final int COMBI_LIST_ENTERED_VIA_MODE = 0;

    public void hmiActivated();

    public void hmiDeactivated();

    public void combiHMIActivated();

    public void combiHMIDeactivated();

    public void audioFocusLost();

    public void releaseAudio();

    public void takeAudio();

    public void functionWheelActivated(int var1);

    public void functionWheelDeactivated();

    public void reinit();

    public void persistSettings();

    public void toggleSource();

    public void displaySetupActivated();

    public void tvSelectEntered();

    public void tvSelectExited();

    public void tvMemoryLoadEntered();

    public void tvMemoryLoadExited();

    public void tvMemorySaveEntered();

    public void tvMemoryDeleteEntered();

    public void tvPlayEntered();

    public void tvPlayExited();

    public void tvPlayRadioEntered();

    public void tvPlayRadioExited();

    public void tvSpeedDisclaimerLeft();

    public void tvEPGEntered();

    public void tvEPGLeft();

    public void tvEPGDetailsLeft();

    public void tvTeletextEntered();

    public void tvTeletextLeft();

    public void tvDatabroadcastEntered();

    public void tvDatabroadcastLeft();

    public void tvEWSPopupLeft();

    public void dvdFullscreenOrDisclaimerEntered();

    public void dvdFullscreenOrDisclaimerLeft();

    public void videoFullScreenEntered();

    public void videoFullScreenExited();

    public void changeToRootFolder();

    public void changeToParentFolder();

    public void changeToParentTransferFolder();

    public void chapterListEntered();

    public void chapterListExit();

    public void videoGroupListEntered();

    public void videoGroupListLeft();

    public void videoChildlockPassInputEntered();

    public void videoChildlockPassNewEntered();

    public void avListEntered();

    public void avListLeft();

    public void setupEntered(int var1);

    public void importSelectionAborted();

    public void deletionSelectionAborted();

    public void videoSettingLeft(int var1);

    public void combiMediaListEntered(int var1);

    public void joinListCursors();

    public void tvUpdateLeft();

    public void tempTvEwsEntered();
}

