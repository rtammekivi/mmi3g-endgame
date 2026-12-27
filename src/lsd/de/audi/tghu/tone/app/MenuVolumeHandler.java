/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tone.app;

import de.audi.atip.hmi.model.RangeListener;
import de.audi.atip.hmi.modelaccess.RangeModelApp;
import de.audi.tghu.tone.app.ToneAppFull;
import de.audi.tghu.tone.app.ToneTools;

public class MenuVolumeHandler
implements RangeListener {
    public static final int LC_TA_FM = 84;
    public static final int LC_RINGTONE = 87;
    public static final int LC_SDS = 86;
    public static final int LC_NAVI = 83;
    public static final int LC_PHONE_CALL = 90;
    static final byte ACTION_ENTER = 0;
    static final byte ACTION_LEAVE = 1;
    static final int STEP = 1;
    private final ToneAppFull tone;
    private int activeVolumeMenu = -1;
    private boolean hiddenByPopup = false;
    private boolean sdsVolumeActive = false;
    private boolean ringtoneVolumeActive = false;
    private boolean phoneCallVolumeActive = false;
    private boolean naviVolumeActive = false;
    private boolean loweredVolumeActive = false;
    private boolean taVolumeActive = false;

    MenuVolumeHandler(ToneAppFull toneAppFull) {
        this.tone = toneAppFull;
        this.tone.modelBank.volumeRange.setRangeListener(this);
        this.tone.modelBank.volumeDecRange.setRangeListener(this);
        this.tone.modelBank.volumeNavRange.setRangeListener(this);
        this.tone.modelBank.volumeSDSRange.setRangeListener(this);
        this.tone.modelBank.volumeTelRange.setRangeListener(this);
        this.tone.modelBank.volumeTelCallRange.setRangeListener(this);
        this.tone.modelBank.volumeTPRange.setRangeListener(this);
    }

    void screenHidden() {
        this.hiddenByPopup = true;
        if (this.activeVolumeMenu != -1) {
            this.tone.logger.app.log(10000000, 655421, (long)this.activeVolumeMenu);
            this.deactivateVolumeMenu();
        }
    }

    void screenVisible() {
        this.hiddenByPopup = false;
        if (this.activeVolumeMenu != -1) {
            this.tone.logger.app.log(10000000, 655422, (long)this.activeVolumeMenu);
            this.reactivateVolumeMenu();
        }
    }

    void setMenuVolumeLimits(int n, int n2, int n3) {
        RangeModelApp rangeModelApp;
        switch (n) {
            case 84: {
                rangeModelApp = this.tone.modelBank.volumeTPRange;
                break;
            }
            case 83: {
                rangeModelApp = this.tone.modelBank.volumeNavRange;
                this.tone.toneServices.setRangeLimits(0, n2, n3);
                break;
            }
            case 86: {
                rangeModelApp = this.tone.modelBank.volumeSDSRange;
                break;
            }
            case 87: {
                rangeModelApp = this.tone.modelBank.volumeTelRange;
                break;
            }
            case 90: {
                rangeModelApp = this.tone.modelBank.volumeTelCallRange;
                break;
            }
            default: {
                this.tone.logger.app.log(10000, 655423, (long)n, (long)n2, (long)n3);
                return;
            }
        }
        this.tone.logger.hmi.log(10000000, 655424, (long)n, (long)n2, (long)n3);
        rangeModelApp.setLimits(n2, n3, 1);
        this.tone.dsi.getVolume(n);
    }

    void setLoweredEntertainmentVolumeLimits(int n, int n2) {
        this.tone.logger.hmi.log(10000000, 655425, (long)n, (long)n2);
        this.tone.modelBank.volumeDecRange.setLimits(n, n2, 1);
        this.tone.toneServices.setRangeLimits(1, n, n2);
        this.tone.dsi.getLoweringEntertainment();
    }

    void requestLimits() {
        boolean bl = this.tone.dsi.isDSISoundAvailable();
        boolean bl2 = this.tone.audioListener.isAMAvailable();
        this.tone.logger.app.log(1000000, "MenuVolumeHandler.requestLimits() dsiSoundAvailable:%1 amAvailable:%2", bl, bl2);
        if (bl && bl2) {
            this.tone.dsi.getMenuVolumeRange(84);
            this.tone.dsi.getMenuVolumeRange(86);
            this.tone.dsi.getMenuVolumeRange(83);
            this.tone.dsi.getMenuVolumeRange(87);
            this.tone.dsi.getMenuVolumeRange(90);
        }
    }

    void updateLoweredEntertainmentModels(int n, int n2) {
        ToneTools.updateModel(this.tone.modelBank.volumeDecRange, n);
        this.tone.toneServices.setRangeValue(1, n);
    }

    void updateVolumeModels(int n, int n2) {
        switch (n) {
            case 31: 
            case 84: {
                ToneTools.updateModel(this.tone.modelBank.volumeTPRange, n2);
                break;
            }
            case 83: 
            case 116: 
            case 117: {
                ToneTools.updateModel(this.tone.modelBank.volumeNavRange, n2);
                this.tone.toneServices.setRangeValue(0, n2);
                break;
            }
            case 87: 
            case 98: 
            case 103: {
                ToneTools.updateModel(this.tone.modelBank.volumeTelRange, n2);
                break;
            }
            case 90: 
            case 97: 
            case 99: 
            case 100: 
            case 101: 
            case 102: 
            case 104: 
            case 105: 
            case 106: 
            case 107: 
            case 110: 
            case 111: {
                ToneTools.updateModel(this.tone.modelBank.volumeTelCallRange, n2);
                break;
            }
            case 86: 
            case 112: 
            case 113: {
                ToneTools.updateModel(this.tone.modelBank.volumeSDSRange, n2);
                break;
            }
            default:
        }
        if (n == this.tone.connStore.getActiveEntertainmentConnection()) {
            this.tone.modelBank.volumeDecRange.setMedialPosition(n2);
        }
    }

    void loweredVolumeScreen(byte by) {
        if (by == 0) {
            this.setActiveVolumeMenu(4);
            this.startLoweredVolume();
            if (this.tone.volSliderController.isEntryBlockedByAPS()) {
                this.tone.volSliderController.blockChangeMediator();
            }
            return;
        }
        if (by == 1) {
            this.stopLoweredVolume();
            this.setActiveVolumeMenu(-1);
            this.hiddenByPopup = false;
            if (this.tone.volSliderController.isEntryBlockedByAPS()) {
                this.tone.volSliderController.unblockChangeMediator();
            }
            return;
        }
    }

    void startLoweredVolume() {
        if (this.tone.volSliderController.isLoweredVolEnabled()) {
            this.tone.logger.app.log(10000000, 655426);
            this.tone.dsi.requestConnection(83);
            this.loweredVolumeActive = true;
        } else {
            this.tone.logger.app.log(10000000, 655427);
        }
    }

    void stopLoweredVolume() {
        if (this.loweredVolumeActive) {
            this.tone.logger.app.log(10000000, 655428);
            this.tone.dsi.releaseConnection(83);
            this.loweredVolumeActive = false;
        } else {
            this.tone.logger.app.log(10000000, 655429);
        }
    }

    void trafficAnnouncementVolumeScreen(byte by) {
        if (by == 0) {
            this.setActiveVolumeMenu(0);
            this.startTA();
            return;
        }
        if (by == 1) {
            this.stopTA();
            this.setActiveVolumeMenu(-1);
            this.hiddenByPopup = false;
            return;
        }
    }

    void startTA() {
        if (this.tone.volSliderController.isTAEnabled()) {
            this.tone.logger.app.log(10000000, 655430);
            int n = this.getActiveTAConnection();
            this.tone.dsi.requestConnection(n);
            this.limitVolumeToHmiLimits(n, this.tone.modelBank.volumeTPRange);
            this.taVolumeActive = true;
        } else {
            this.tone.logger.app.log(10000000, 655431);
        }
    }

    void stopTA() {
        if (this.taVolumeActive) {
            this.tone.logger.app.log(10000000, 655432);
            this.tone.dsi.releaseConnection(this.getActiveTAConnection());
            this.taVolumeActive = false;
        } else {
            this.tone.logger.app.log(10000000, 655433);
        }
    }

    void naviAnnouncementVolumeScreen(byte by) {
        if (by == 0) {
            this.setActiveVolumeMenu(3);
            this.startNavi();
            return;
        }
        if (by == 1) {
            this.stopNavi();
            this.setActiveVolumeMenu(-1);
            this.hiddenByPopup = false;
            return;
        }
    }

    void startNavi() {
        if (this.tone.volSliderController.isNaviEnabled()) {
            this.tone.logger.app.log(10000000, 655434);
            this.tone.toneServices.naviInUse(true);
            this.tone.dsi.requestConnection(83);
            this.limitVolumeToHmiLimits(83, this.tone.modelBank.volumeNavRange);
            this.tone.naviSample.play();
            this.naviVolumeActive = true;
        } else {
            this.tone.logger.app.log(10000000, 655435);
        }
    }

    void stopNavi() {
        if (this.naviVolumeActive) {
            this.tone.logger.app.log(10000000, 655436);
            this.tone.naviSample.stop();
            this.tone.dsi.releaseConnection(83);
            this.naviVolumeActive = false;
        } else {
            this.tone.logger.app.log(10000000, 655437);
        }
    }

    void ringtoneVolumeScreen(byte by) {
        if (by == 0) {
            this.setActiveVolumeMenu(2);
            this.startRingtone();
            return;
        }
        if (by == 1) {
            this.stopRingtone();
            this.setActiveVolumeMenu(-1);
            this.hiddenByPopup = false;
            return;
        }
    }

    void phoneCallVolumeScreen(byte by) {
        if (by == 0) {
            this.setActiveVolumeMenu(5);
            this.startPhoneCall();
            return;
        }
        if (by == 1) {
            this.stopPhoneCall();
            this.setActiveVolumeMenu(-1);
            this.hiddenByPopup = false;
            return;
        }
    }

    void startPhoneCall() {
        if (this.tone.volSliderController.isPhoneCallEnabled()) {
            this.tone.logger.app.log(10000000, "MenuVolumeHandler.startPhoneCall()");
            this.tone.dsi.requestConnection(90);
            this.limitVolumeToHmiLimits(90, this.tone.modelBank.volumeTelCallRange);
            this.phoneCallVolumeActive = true;
        } else {
            this.tone.logger.app.log(10000000, "MenuVolumeHandler.startPhoneCall(): volume slider disabled (greyed out) --> ignore call");
        }
    }

    void stopPhoneCall() {
        if (this.phoneCallVolumeActive) {
            this.tone.logger.app.log(10000000, "MenuVolumeHandler.stopPhoneCall()");
            this.tone.dsi.releaseConnection(90);
            this.phoneCallVolumeActive = false;
        } else {
            this.tone.logger.app.log(10000000, "MenuVolumeHandler.stopPhoneCall(): volume slider not active --> ignore call");
        }
    }

    void startRingtone() {
        if (this.tone.volSliderController.isRingtoneEnabled()) {
            this.tone.logger.app.log(10000000, 655438);
            this.tone.dsi.requestConnection(87);
            this.limitVolumeToHmiLimits(87, this.tone.modelBank.volumeTelRange);
            this.ringtoneVolumeActive = true;
        } else {
            this.tone.logger.app.log(10000000, 655439);
        }
    }

    void stopRingtone() {
        if (this.ringtoneVolumeActive) {
            this.tone.logger.app.log(10000000, 655440);
            this.tone.dsi.releaseConnection(87);
            this.ringtoneVolumeActive = false;
        } else {
            this.tone.logger.app.log(10000000, 655441);
        }
    }

    void sdsVolumeScreen(byte by) {
        if (by == 0) {
            this.setActiveVolumeMenu(1);
            this.startSDS();
            return;
        }
        if (by == 1) {
            this.stopSDS();
            this.setActiveVolumeMenu(-1);
            this.hiddenByPopup = false;
            return;
        }
    }

    void startSDS() {
        if (this.tone.volSliderController.isSDSEnabled()) {
            this.tone.logger.app.log(10000000, 655442);
            this.tone.dsi.requestConnection(86);
            this.limitVolumeToHmiLimits(86, this.tone.modelBank.volumeSDSRange);
            this.sdsVolumeActive = true;
        } else {
            this.tone.logger.app.log(10000000, 655443);
        }
    }

    void stopSDS() {
        if (this.sdsVolumeActive) {
            this.tone.logger.app.log(10000000, 655444);
            this.tone.dsi.releaseConnection(86);
            this.sdsVolumeActive = false;
        } else {
            this.tone.logger.app.log(10000000, 655445);
        }
    }

    void reactivateVolumeMenu() {
        if (this.activeVolumeMenu == -1) {
            return;
        }
        if (this.hiddenByPopup) {
            this.tone.logger.app.log(10000000, 655446, (long)this.activeVolumeMenu);
            return;
        }
        this.tone.logger.app.log(10000000, 655447, (long)this.activeVolumeMenu);
        switch (this.activeVolumeMenu) {
            case 3: {
                this.startNavi();
                break;
            }
            case 4: {
                this.startLoweredVolume();
                break;
            }
            case 2: {
                this.startRingtone();
                break;
            }
            case 5: {
                this.startPhoneCall();
                break;
            }
            case 1: {
                this.startSDS();
                break;
            }
            case 0: {
                this.startTA();
                break;
            }
            default:
        }
    }

    void deactivateVolumeMenu() {
        if (this.activeVolumeMenu == -1) {
            return;
        }
        this.tone.logger.app.log(10000000, 655448, (long)this.activeVolumeMenu);
        switch (this.activeVolumeMenu) {
            case 3: {
                this.stopNavi();
                break;
            }
            case 4: {
                this.stopLoweredVolume();
                break;
            }
            case 2: {
                this.stopRingtone();
                break;
            }
            case 5: {
                this.stopPhoneCall();
                break;
            }
            case 1: {
                this.stopSDS();
                break;
            }
            case 0: {
                this.stopTA();
                break;
            }
            default:
        }
    }

    public void increment(int n, int n2) {
        this.tone.logger.hmi.log(10000000, 655449, (long)n, (long)n2);
        this.change(n, n2);
    }

    public void decrement(int n, int n2) {
        this.tone.logger.hmi.log(10000000, 655450, (long)n, (long)n2);
        this.change(n, -n2);
    }

    public void keyTyped(int n) {
        if (n == 100021) {
            this.tone.volumePopup.hide();
            this.tone.toggleOnOffButton();
        } else {
            this.tone.logger.hmi.log(10000000, 655451, (long)n);
            this.tone.hmiService.getModel(n).fireEvent(0);
            this.tone.volSliderController.blockChangeMediator();
        }
    }

    public void keyPressed(int n) {
    }

    public void keyReleased(int n) {
    }

    private void change(int n, int n2) {
        switch (n) {
            case 100021:
                this.processOnOffChange(n2);
                break;
            case 31: 
            case 100022:
                short s = this.tone.soundControl.calculateNewValue(this.tone.modelBank.volumeDecRange, n2, "Lowered Entertainment Volume (Navi)");
                this.tone.dsi.setLoweringEntertainmentNav(s);
                this.tone.dsi.setLoweringEntertainmentAPS(s);
                break;
            case 100023:
                short s2 = this.tone.soundControl.calculateNewValue(this.tone.modelBank.volumeNavRange, n2, "Navi Volume");
                this.tone.dsi.setVolume(83, s2);
                break;
            case 100024:
                short s3 = this.tone.soundControl.calculateNewValue(this.tone.modelBank.volumeSDSRange, n2, "SDS Volume");
                this.tone.dsi.setVolume(86, s3);
                break;
            case 100025:
                short s4 = this.tone.soundControl.calculateNewValue(this.tone.modelBank.volumeTPRange, n2, "Traffic Volume");
                this.tone.dsi.setVolume(this.getActiveTAConnection(), s4);
                break;
            case 39: 
            case 100026:
                short s5 = this.tone.soundControl.calculateNewValue(this.tone.modelBank.volumeTelRange, n2, "Ringtone Volume");
                this.tone.dsi.setVolume(87, s5);
                break;
            case 100029:
                short s6 = this.tone.soundControl.calculateNewValue(this.tone.modelBank.volumeTelCallRange, n2, "Phonecall Volume");
                this.tone.dsi.setVolume(90, s6);
                break;
            default: {
                this.tone.logger.hmi.log(10000, 655452, (long)n);
            }
        }
    }

    private void processOnOffChange(int n) {
        if (this.activeVolumeMenu == -1 || this.hiddenByPopup) {
            this.changeAudibleVolume(n);
        } else if (this.activeVolumeMenu == 0 && this.tone.volSliderController.isTAEnabled()) {
            this.tone.logger.app.log(10000000, 655453);
            this.change(100025, n);
        } else if (this.activeVolumeMenu == 1 && this.tone.volSliderController.isSDSEnabled()) {
            this.tone.logger.app.log(10000000, 655454);
            this.change(100024, n);
        } else if (this.activeVolumeMenu == 2 && this.tone.volSliderController.isRingtoneEnabled()) {
            this.tone.logger.app.log(10000000, 655455);
            this.change(100026, n);
        } else if (this.activeVolumeMenu == 5 && this.tone.volSliderController.isPhoneCallEnabled()) {
            this.tone.logger.app.log(10000000, "MenuVolumeHandler.processOnOffChange(): Phone call volume menu --> mapping OnOff to DDS");
            this.change(100029, n);
        } else if (this.activeVolumeMenu == 3 && this.tone.volSliderController.isNaviEnabled()) {
            this.tone.logger.app.log(10000000, 655456);
            this.change(100023, n);
        } else if (this.activeVolumeMenu == 4 && this.tone.volSliderController.isLoweredVolEnabled()) {
            this.tone.logger.app.log(10000000, 655457);
            this.change(100022, n);
        } else {
            this.changeAudibleVolume(n);
        }
    }

    private void changeAudibleVolume(int n) {
        this.tone.volumePopup.show();
        if (n > 0) {
            if (this.tone.connStore.hasFocus(8) && this.tone.connStore.isStarted(5)) {
                this.tone.dsi.releaseConnection(8);
            }
            this.tone.dsi.increaseVolume(n);
        } else {
            this.tone.dsi.decreaseVolume(-n);
        }
    }

    private int getActiveTAConnection() {
        return 84;
    }

    private void limitVolumeToHmiLimits(int n, RangeModelApp rangeModelApp) {
        short s = (short)rangeModelApp.getValue();
        if (s <= rangeModelApp.getMinimum() || s >= rangeModelApp.getMaximum()) {
            this.tone.dsi.setVolume(n, s);
        }
    }

    private void setActiveVolumeMenu(int n) {
        if (n != -1) {
            this.tone.volumePopup.hide();
        }
        this.activeVolumeMenu = n;
        this.tone.toneServices.activeVolumeSetting(n);
    }

    public int getActiveVolumeMenu() {
        return this.activeVolumeMenu;
    }
}

