/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.video.setup;

import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.model.SpellerListener;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.media.app.MediaModelBank;
import de.audi.tghu.media.app.video.VideoContent;
import de.audi.tghu.media.app.video.setup.DVDStorage;
import de.audi.tghu.media.app.video.setup.VideoSettings;
import org.dsi.ifc.media.DSIMedia;

public class Childlock
implements ButtonListener,
SpellerListener,
ListListener,
TimerListener {
    private static final String LABEL = "[MC Video] Childlock";
    private static final int MAX_WRONG_PASSWORD_TRIALS = 3;
    private static final int MIN_PASSWORD_LENGTH = 4;
    private static final int MAX_PASSWORD_LENGTH = 8;
    private static final int SPELLER_INSERT_NEW_PASSWORD = 0;
    private static final int SPELLER_REPEAT_NEW_PASSWORD = 1;
    private static final int SPELLER_INSERT_PASSWORD = 2;
    private static final int LEVEL_LIST_COL_NUMBER = 0;
    private static final int LEVEL_LIST_COL_CHECKBOX = 1;
    private static final int LEVEL_LIST_COL_LLD = 2;
    private static final int LEVEL_LIST_MAX_COLS = 3;
    private static final int LEVEL_LIST_MAX_ROWS = 9;
    private final Timer blockedByWrongPassTimer = new Timer(60000L, true, this);
    private final VideoContent vc;
    private final DVDStorage storage;
    private final MediaModelBank mmb;
    private String newPassword = null;
    private byte wrongPasswordTrials = 0;

    Childlock(VideoContent videoContent, DVDStorage dVDStorage) {
        this.vc = videoContent;
        this.mmb = this.vc.getModelBank();
        this.storage = dVDStorage;
        this.mmb.videoSetupEnterChildlockButton.setButtonListener(this);
        this.mmb.videoSetupChangePasswordButton.setButtonListener(this);
        this.mmb.videoSetupPasswordSpeller.setMinLength(4);
        this.mmb.videoSetupPasswordSpeller.setMaxLength(8);
        this.mmb.videoSetupPasswordSpeller.setSpellerListener(this);
        this.initLevelList();
        this.setChildlockAccess(true);
        this.blockedByWrongPassTimer.setName("blockedByWrongPassTimer");
    }

    public void updateChildlockLevel(int n) {
        for (int i = 0; i < 9; ++i) {
            this.mmb.dvdChildLockLevelList.setCell(i, 1, VideoSettings.CELL_CHECKBOX_DISABLED);
        }
        this.mmb.dvdChildLockLevelList.setSelected(n);
        this.mmb.dvdChildLockLevelList.setCell(n, 1, VideoSettings.CELL_CHECKBOX_ENABLED);
        this.storage.saveChildlockLevel(n);
    }

    public void restoreChildlockLevel(DSIMedia dSIMedia) {
        int n = this.storage.loadChildlockLevel();
        this.vc.logger.main.log(1000000, "%1.restoreChildlockLevel() --> pml:%2", (Object)LABEL, (long)n);
        this.callSetParentalML(dSIMedia, n);
        this.updateChildlockLevel(n);
    }

    public void resetPMLevel(DSIMedia dSIMedia) {
        int n = DVDStorage.DEFAULT_PM_LEVEL;
        this.vc.logger.main.log(1000000, "%1.resetPMLevel() --> pml:%2", (Object)LABEL, (long)n);
        this.storage.saveChildlockLevel(n);
        this.callSetParentalML(dSIMedia, n);
        this.updateChildlockLevel(n);
    }

    private void callSetParentalML(DSIMedia dSIMedia, int n) {
        this.vc.logger.dsi.log(10000000, "%1.callSetParentalML(%2, %3)", (Object)LABEL, (Object)dSIMedia, (long)n);
        try {
            dSIMedia.setParentalML(n);
        }
        catch (Exception exception) {
            this.vc.logger.dsi.log(10000000, "%1.callSetParentalML(%2, %3) FAILED", (Object)LABEL, (Object)dSIMedia, (long)n, (Throwable)exception);
        }
    }

    public void resetPMPassword() {
        this.vc.logger.main.log(1000000, "Childlock.resetPMPassword()");
        this.storage.saveChildlockPassword(DVDStorage.DEFAULT_PM_PASSWORD);
    }

    public void enterScreenPassInputMain() {
        this.setActiveSpeller(2);
        this.mmb.dvdChildlockPasswordEntryStateChoice.setStatus(0);
        this.mmb.videoSetupEnterChildlockButton.fireEvent(0);
    }

    public void enterScreenPassNew1() {
        this.setActiveSpeller(0);
        this.mmb.dvdChildlockPasswordChangeStateChoice.setStatus(0);
        this.mmb.videoSetupChangePasswordButton.fireEvent(0);
    }

    public void fireTimer(Timer timer) {
        this.vc.logger.main.log(10000000, "%1.fireTimer( %2 )", (Object)LABEL, (Object)timer.getName());
    }

    public void cancelTimer(Timer timer) {
        this.vc.logger.main.log(10000000, "%1.cancelTimer( %2 )", (Object)LABEL, (Object)timer.getName());
    }

    public void textChanged(int n, String string) {
        this.vc.logger.hmi.log(10000000, 132432, (Object)LABEL, (Object)string);
        int n2 = this.getActiveSpeller();
        switch (n2) {
            case 2: {
                this.insertPassword(string);
                break;
            }
            case 0: {
                this.insertNewPassword(string);
                break;
            }
            case 1: {
                this.repeatNewPassword(string);
                break;
            }
            default: {
                this.vc.logger.main.log(10000, 132433, (Object)LABEL, (long)n2);
            }
        }
    }

    public void keyTyped(int n) {
        switch (n) {
            case 20242: {
                break;
            }
            case 20241: {
                if (this.blockedByWrongPassTimer.isRunning()) {
                    this.vc.logger.main.log(1000000, "%1.keyTyped() --> Password speller blocked for %2 millis", (Object)LABEL, this.blockedByWrongPassTimer.getDelay());
                    this.enterScreenPassInputErr2();
                    this.mmb.videoSetupEnterChildlockButton.fireEvent(0);
                    break;
                }
                this.vc.logger.hmi.log(10000000, 132434, (Object)LABEL, (long)n);
                this.wrongPasswordTrials = 0;
                this.enterScreenPassInputMain();
                break;
            }
            case 20240: {
                this.vc.logger.hmi.log(10000000, 132435, (Object)LABEL, (long)n);
                this.enterScreenPassNew1();
                break;
            }
            default: {
                this.vc.logger.hmi.log(100000, 132436, (Object)LABEL, (long)n);
            }
        }
    }

    public void keyReleased(int n) {
    }

    public void keyPressed(int n) {
    }

    public void commandPressed(int n, int n2) {
    }

    public void itemSelected(int n, int n2, int n3) {
        this.vc.logger.hmi.log(10000000, 132411, (Object)LABEL, (long)n, (long)n2);
        this.vc.dsi.setChildlockLevel(n2);
        if (this.vc.videoControl.getPlayState() == 4) {
            this.vc.play();
        }
    }

    public void itemFocused(int n, int n2, int n3) {
    }

    public void itemReleased(int n, int n2, int n3) {
    }

    private void initLevelList() {
        this.mmb.dvdChildLockLevelList.setMaxColumns(3);
        this.mmb.dvdChildLockLevelList.setMaxRows(9);
        ListCell[] listCellArray = new ListCell[3];
        listCellArray[2] = new IntegerListCell(1);
        this.mmb.dvdChildLockLevelList.addRow(listCellArray);
        for (int i = 0; i < 8; ++i) {
            ListCell[] listCellArray2 = new ListCell[3];
            listCellArray2[0] = new IntegerListCell(i);
            listCellArray2[1] = VideoSettings.CELL_CHECKBOX_DISABLED;
            listCellArray2[2] = new IntegerListCell(0);
            this.mmb.dvdChildLockLevelList.addRow(listCellArray2);
        }
        this.mmb.dvdChildLockLevelList.setListListener(this);
    }

    private void insertPassword(String string) {
        String string2 = this.storage.loadChildlockPassword();
        if (string2 == null) {
            this.vc.logger.main.log(1000000, 132437, (Object)LABEL);
            this.wrongPasswordTrials = 0;
            this.enterScreenMain();
        } else if (string2.equals(string)) {
            this.vc.logger.main.log(10000000, 132438, (Object)LABEL);
            this.wrongPasswordTrials = 0;
            this.enterScreenMain();
        } else {
            this.wrongPasswordTrials++;
            if (this.wrongPasswordTrials < 3) {
                this.vc.logger.main.log(10000000, 132439, (Object)LABEL, (long)this.wrongPasswordTrials);
                this.enterScreenPassInputErr1();
            } else {
                this.vc.logger.main.log(10000000, "%1.insertPassword() Password NOK (trial %2) --> block entry for %3 millis", (Object)LABEL, (long)this.wrongPasswordTrials, this.blockedByWrongPassTimer.getDelay());
                this.wrongPasswordTrials = 0;
                this.blockedByWrongPassTimer.restart();
                this.enterScreenPassInputErr2();
            }
        }
    }

    private void insertNewPassword(String string) {
        this.newPassword = string;
        this.enterScreenPassNew2();
    }

    private void repeatNewPassword(String string) {
        if (string.equals(this.newPassword)) {
            this.vc.logger.main.log(10000000, 132440, (Object)LABEL);
            this.storage.saveChildlockPassword(string);
            this.enterScreenPassOK();
        } else {
            this.vc.logger.main.log(10000000, 132441, (Object)LABEL);
            this.enterScreenPassErr();
        }
        this.newPassword = null;
    }

    private void setActiveSpeller(int n) {
        this.mmb.dvdChildlockMessageChoice.setValue(n);
        this.mmb.videoSetupPasswordSpeller.setStatus(1);
        this.mmb.videoSetupPasswordSpeller.clear();
    }

    private int getActiveSpeller() {
        return this.mmb.dvdChildlockMessageChoice.getValue();
    }

    private void setChildlockAccess(boolean bl) {
        int n = bl ? 1 : 0;
        this.mmb.tvChildlockButtonAvailableChoice.setValue(n);
    }

    private void enterScreenPassInputErr1() {
        this.mmb.dvdChildlockPasswordEntryStateChoice.setStatus(1);
        this.mmb.dvdChildlockPasswordEntryStateChoice.setValue(-1);
    }

    private void enterScreenPassInputErr2() {
        this.mmb.dvdChildlockPasswordEntryStateChoice.setStatus(2);
    }

    private void enterScreenMain() {
        this.mmb.dvdChildlockPasswordEntryStateChoice.setStatus(1);
        this.mmb.dvdChildlockPasswordEntryStateChoice.setValue(1);
    }

    private void enterScreenPassNew2() {
        this.setActiveSpeller(1);
        this.mmb.dvdChildlockPasswordChangeStateChoice.setStatus(0);
    }

    private void enterScreenPassErr() {
        this.mmb.dvdChildlockPasswordChangeStateChoice.setStatus(1);
        this.mmb.dvdChildlockPasswordChangeStateChoice.setValue(-1);
    }

    private void enterScreenPassOK() {
        this.mmb.dvdChildlockPasswordChangeStateChoice.setStatus(1);
        this.mmb.dvdChildlockPasswordChangeStateChoice.setValue(1);
    }
}

