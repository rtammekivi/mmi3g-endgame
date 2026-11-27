/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tone.app;

import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.tone.app.ATIPServices;
import de.audi.tghu.tone.app.ToneAppFull;

public class Showroom
implements TimerListener {
    private static final int POPUP_ID = 17;
    private final ToneAppFull tone;
    private final Timer showPopupTimer = new Timer(2000L, true, this);
    private boolean muteStandbyActive;
    private boolean muteTheftProtectionActive;

    Showroom(ToneAppFull toneAppFull) {
        this.tone = toneAppFull;
        this.muteTheftProtectionActive = toneAppFull.connStore.isStarted(6);
    }

    void startConnection(int n) {
        switch (n) {
            case 6: {
                this.muteTheftProtectionActive = true;
                this.showPopup();
                break;
            }
            case 3: {
                this.muteStandbyActive = true;
                break;
            }
            default:
        }
    }

    void stopConnection(int n) {
        switch (n) {
            case 6: {
                this.muteTheftProtectionActive = false;
                this.hidePopup();
                break;
            }
            case 3: {
                this.muteStandbyActive = false;
                this.showPopup();
                break;
            }
            default:
        }
    }

    private void showPopup() {
        this.tone.logger.app.log(10000000, "Showroom.showPopup() muteTheftProtectionActive=%1 muteStandbyActive=%2", this.muteTheftProtectionActive, this.muteStandbyActive);
        if (this.muteTheftProtectionActive && !this.muteStandbyActive && !this.showPopupTimer.isRunning()) {
            this.showPopupTimer.start();
        }
    }

    private void hidePopup() {
        this.tone.logger.app.log(10000000, "Showroom.hidePopup() muteTheftProtectionActive=%1", this.muteTheftProtectionActive);
        if (!this.muteTheftProtectionActive) {
            this.tone.logger.hmi.log(10000000, "Showroom.hidePopup() --> remove popup");
            this.showPopupTimer.cancel();
            ATIPServices.getHMIService().removePopup(17);
        }
    }

    public void fireTimer(Timer timer) {
        this.tone.logger.hmi.log(10000000, "Showroom.fireTimer() --> show popup");
        ATIPServices.getHMIService().showPopup(17);
    }

    public void cancelTimer(Timer timer) {
    }
}

