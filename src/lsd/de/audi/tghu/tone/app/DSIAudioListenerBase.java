/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tone.app;

import de.audi.tghu.tone.app.ToneAppBase;
import de.audi.tghu.tone.app.audio.AudioManager;
import org.dsi.ifc.audiomanagement.DSIAudioManagementListener;

public class DSIAudioListenerBase
implements DSIAudioManagementListener {
    private final ToneAppBase toneBase;
    private boolean userMuteActive = false;

    DSIAudioListenerBase(ToneAppBase toneAppBase) {
        this.toneBase = toneAppBase;
    }

    public void asyncException(int n, String string, int n2) {
        this.toneBase.logger.dsiaudio.log(10000, 655410, (Object)string, (long)n, (long)n2);
    }

    public void errorConnection(int n, int n2) {
        this.toneBase.logger.dsiaudio.log(10000, 655411, (long)n, (long)n2);
        this.toneBase.connStore.stopConnection(n);
        this.callStopAudioDone(n);
    }

    public void fadedIn(int n) {
        this.toneBase.logger.dsiaudio.log(10000000, 655412, (long)n);
        this.toneBase.connStore.fadedIn(n);
    }

    public void responseActiveConnection(int n, int n2) {
        this.toneBase.logger.dsiaudio.log(10000000, 655414, (long)n, (long)n2);
        this.toneBase.updateActiveConnection(n);
        this.toneBase.connStore.setActiveConnection(n);
    }

    public void responseActiveEntertainmentConnection(int n, int n2) {
        this.toneBase.logger.dsiaudio.log(10000000, 655415, (long)n, (long)n2);
        if (n != this.toneBase.connStore.getActiveEntertainmentConnection()) {
            this.toneBase.connStore.setActiveEntertainmentConnection(n);
        }
    }

    public void startConnection(int n) {
        this.toneBase.logger.dsiaudio.log(10000000, 655416, (long)n);
        this.toneBase.connStore.startConnection(n);
        switch (n) {
            case 97: {
                this.toneBase.getDSIHandler().fadeToConnection(n);
                break;
            }
            case 8: {
                this.userMuteActive = true;
                this.toneBase.showMuteSymbol();
                break;
            }
            case 96: {
                this.toneBase.showMuteSymbol();
                break;
            }
            default:
        }
    }

    public void pauseConnection(int n) {
        this.toneBase.logger.dsiaudio.log(10000000, 655413, (long)n);
        this.toneBase.connStore.pauseConnection(n);
        this.callStopAudioDone(n);
        if (n == 8) {
            this.userMuteActive = true;
            this.toneBase.showMuteSymbol();
        }
    }

    public void stopConnection(int n) {
        this.toneBase.logger.dsiaudio.log(10000000, 655417, (long)n);
        this.toneBase.connStore.stopConnection(n);
        switch (n) {
            case 8: {
                this.userMuteActive = false;
                this.toneBase.hideMuteSymbol();
                break;
            }
            case 96: {
                this.toneBase.hideMuteSymbol();
                break;
            }
            default:
        }
        this.callStopAudioDone(n);
    }

    public void updateAMAvailable(boolean bl, int n) {
        if (n == 1) {
            this.toneBase.logger.dsiaudio.log(10000000, 655418, bl);
            if (bl && this.userMuteActive) {
                this.toneBase.logger.dsiaudio.log(1000000, 655419, bl);
                this.toneBase.getDSIHandler().requestConnection(8);
            }
            AudioManager.getInstance().updateAMAvailable(bl);
        }
    }

    protected void callStopAudioDone(int n) {
        switch (n) {
            case 8: 
            case 83: 
            case 84: 
            case 86: 
            case 87: 
            case 90: 
            case 96: 
            case 97: {
                this.toneBase.logger.app.log(10000000, 655420, (long)n);
                this.toneBase.getDSIHandler().stopAudioDone(n);
                break;
            }
            default:
        }
    }
}

