/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tone.app;

import de.audi.atip.hmi.modelaccess.RangeModelApp;
import de.audi.tghu.tone.app.DSIAudioListenerBase;
import de.audi.tghu.tone.app.ToneAppBase;
import de.audi.tghu.tone.app.ToneAppFull;

public class DSIAudioListenerFull
extends DSIAudioListenerBase {
    private final ToneAppFull tone;
    private Boolean amAvailable;

    DSIAudioListenerFull(ToneAppFull toneAppFull) {
        super((ToneAppBase)toneAppFull);
        this.tone = toneAppFull;
    }

    public void fadedIn(int n) {
        super.fadedIn((int)n);
        switch (n) {
            case 87: {
                this.tone.ringtoneSample.play();
                break;
            }
            case 86: {
                this.tone.sdsSample.play();
                break;
            }
            default:
        }
    }

    public void startConnection(int n) {
        super.startConnection((int)n);
        this.tone.volumePopup.connectionStarted(n);
        switch (n) {
            case 83: 
            case 84: 
            case 86: 
            case 87: 
            case 90: {
                this.tone.dsi.fadeToConnection((int)n);
                break;
            }
            case 16: 
            case 17: {
                this.tone.inputGainOffset.setActiveConnection((int)n);
                break;
            }
            default:
        }
        this.tone.volSliderController.startConnection((int)n);
        this.tone.showroom.startConnection((int)n);
    }

    public void responseActiveEntertainmentConnection(int n, int n2) {
        super.responseActiveEntertainmentConnection(n, n2);
        this.tone.volumePopup.connStateChanged();
    }

    public void pauseConnection(int n) {
        super.pauseConnection((int)n);
        this.tone.volumePopup.connStateChanged();
        this.stopSample((int)n);
    }

    public void stopConnection(int n) {
        super.stopConnection((int)n);
        this.tone.volumePopup.connStateChanged();
        this.stopSample((int)n);
        this.tone.volSliderController.stopConnection((int)n);
        this.tone.showroom.stopConnection((int)n);
    }

    public void errorConnection(int n, int n2) {
        super.errorConnection((int)n, (int)n2);
        this.tone.volumePopup.connStateChanged();
        this.stopSample((int)n);
        this.tone.volSliderController.stopConnection((int)n);
        if (n == 84 && n2 == 2) {
            this.tone.logger.dsiaudio.log((int)1000000, (String)"DSIAudioManagementListener.errorConnection(MENUSRCTAANN, REQUEST_NOT_POSSIBLE) --> reactivate volume menu");
            this.tone.menuVolumeHandler.reactivateVolumeMenu();
        }
    }

    public void updateAMAvailable(boolean bl, int n) {
        if (n != 1) {
            this.tone.logger.dsiaudio.log((int)1000000, (String)"DSIAudioListenerFull.updateAMAvailable(%1, %2) Not valid!", (boolean)bl, (long)((long)n));
            return;
        }
        this.tone.logger.dsiaudio.log((int)10000000, (String)"DSIAudioListenerFull.updateAMAvailable(%1, %2)", (boolean)bl, (long)((long)n));
        if (this.amAvailable == null || this.amAvailable.booleanValue() != bl) {
            this.tone.logger.app.log((int)1000000, (int)655606, (boolean)bl);
            this.amAvailable = new Boolean((boolean)bl);
            int n2 = bl ? 1 : 0;
            this.tone.volSliderController.updateSliderAccess((RangeModelApp)this.tone.modelBank.volumeDecRange, (int)0, (int)n2);
            this.tone.volSliderController.updateSliderAccess((RangeModelApp)this.tone.modelBank.volumeNavRange, (int)0, (int)n2);
            this.tone.volSliderController.updateSliderAccess((RangeModelApp)this.tone.modelBank.volumeTPRange, (int)0, (int)n2);
            this.tone.volSliderController.updateSliderAccess((RangeModelApp)this.tone.modelBank.volumeTelRange, (int)0, (int)n2);
            this.tone.volSliderController.updateSliderAccess((RangeModelApp)this.tone.modelBank.volumeSDSRange, (int)0, (int)n2);
            this.tone.volSliderController.updateChangeMediator();
            this.tone.setDSISoundNotifications();
            this.tone.menuVolumeHandler.requestLimits();
        }
        super.updateAMAvailable((boolean)bl, (int)n);
    }

    boolean isAMAvailable() {
        try {
            return this.amAvailable.booleanValue();
        }
        catch (NullPointerException nullPointerException) {
            return false;
        }
    }

    protected void callStopAudioDone(int n) {
        switch (n) {
            case 86: {
                this.tone.sdsSample.callStopAudioDone();
                break;
            }
            case 87: {
                this.tone.ringtoneSample.callStopAudioDone();
                break;
            }
            default: {
                super.callStopAudioDone((int)n);
            }
        }
    }

    private void stopSample(int n) {
        switch (n) {
            case 87: {
                this.tone.ringtoneSample.stop();
                break;
            }
            case 86: {
                this.tone.sdsSample.stop();
                break;
            }
            default:
        }
    }
}

