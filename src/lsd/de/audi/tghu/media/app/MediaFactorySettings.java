/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app;

import de.audi.tghu.media.app.ATIPServices;
import de.audi.tghu.media.app.MediaPlayer;
import org.dsi.ifc.media.DSIMedia;

public class MediaFactorySettings {
    private final MediaPlayer mp;
    private DSIMedia dsi;
    private boolean resetRunning = false;
    private int mode = 0;

    MediaFactorySettings(MediaPlayer mediaPlayer) {
        this.mp = mediaPlayer;
    }

    void register(DSIMedia dSIMedia) {
        this.dsi = dSIMedia;
    }

    void reset(int n) {
        if (this.resetRunning) {
            this.mp.logger.main.log(100000, 131103);
            return;
        }
        try {
            this.blockMedia(n);
            this.mp.logger.main.log(10000000, 131104, (long)n);
            this.dsi.requestResetFactorySettings(n);
            this.mp.contentMgr.resetContentSettings();
            if (n == 3) {
                this.mp.languageController.setCurrentHMILanguage();
            }
        }
        catch (NullPointerException nullPointerException) {
            this.mp.logger.main.log(10000, 131105);
            this.unblockMedia(n);
        }
        catch (Exception exception) {
            this.mp.logger.main.log(10000000, 131106, (long)n, (Throwable)exception);
            this.unblockMedia(n);
        }
    }

    public boolean isCompleteResetRunning() {
        return this.resetRunning && this.mode == 3;
    }

    public boolean isResetRunning() {
        return this.resetRunning;
    }

    public void responseResetFactorySettings(int n, boolean bl) {
        this.mp.logger.dsi.log(bl ? 10000000 : 10000, 131107, bl, (long)n);
        this.unblockMedia(n);
    }

    private void blockMedia(int n) {
        this.resetRunning = true;
        this.mode = n;
        if (n == 3) {
            this.mp.logger.main.log(1000000, 131108);
            ATIPServices.getSystemModelBank().stateMediaChoice.setValue(0);
            this.mp.logger.main.log(1000000, 131109);
            this.mp.releaseAudio();
        }
    }

    private void unblockMedia(int n) {
        if (n == 3) {
            this.mp.logger.main.log(1000000, 131110);
            if (this.mp.audioMgr.hasAudioFocus()) {
                this.mp.logger.main.log(1000000, 131111);
                this.mp.sourceCtrl.reactivateSourceAudio();
            }
            ATIPServices.getSystemModelBank().stateMediaChoice.setValue(1);
        }
        this.resetRunning = false;
    }
}

