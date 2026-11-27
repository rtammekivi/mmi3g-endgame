/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.source;

import de.audi.tghu.media.app.AbstractMediaSource;
import de.audi.tghu.media.app.DSIServiceManager;
import de.audi.tghu.media.app.Logger;
import de.audi.tghu.media.app.MediaPlayer;
import de.audi.tghu.media.app.av.AVContentDSIListener;
import de.audi.tghu.media.app.av.AVSourceDSIListener;
import org.dsi.ifc.base.DSIBase;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.tvtuner.DSITVTuner;
import org.dsi.ifc.tvtuner.DSITVTunerListener;

public class AVSource
extends AbstractMediaSource {
    private final AVSourceDSIListener sourceListener = new AVSourceDSIListener(this);
    private int tunerState = 0;
    private boolean fullNotificationsSet = false;
    private DSITVTuner dsiTVTuner;

    public AVSource(MediaPlayer mediaPlayer) {
        super(mediaPlayer, 8, "AV input");
        this.loadedMedia = 1;
        this.audioMgr.registerConnection(this.source, 29);
    }

    public Logger getLogger() {
        return this.logger;
    }

    public DSITVTunerListener getDSITVTunerListener() {
        return this.sourceListener;
    }

    protected boolean activateDevice() {
        this.setDataState(false, true);
        return true;
    }

    public void setContentListener(AVContentDSIListener aVContentDSIListener) {
        this.logger.av.log(1000000, 131894);
        this.sourceListener.setContentListener(aVContentDSIListener);
        this.setFullNotifications();
    }

    public void setTunerState(int n) {
        this.tunerState = n;
        switch (n) {
            case 3: 
            case 4: {
                this.setStartUpFinished();
                break;
            }
            default:
        }
        this.setInitialised();
        if (this.isActive() && n == 3) {
            this.logger.av.log(1000000, 131895);
            this.establishAudio();
        }
    }

    public boolean isInitialised() {
        if (this.dsiTVTuner == null) {
            super.logger.av.log(100000, 131896);
            return false;
        }
        final boolean b = this.tunerState == 3 || this.tunerState == 4;
        if (!b) {
            super.logger.av.log(100000, 131897);
        }
        return b;
    }

    public void establishAudio() {
        this.audioMgr.establishAudio(this.source, 29);
    }

    public DSIBase getSourceDSI() {
        return this.dsiTVTuner;
    }

    public void setSourceListener(DSIListener dSIListener) {
    }

    public void deregisterSourceDSI(DSIBase dSIBase) throws IllegalArgumentException {
    }

    public void registerSourceDSI(DSIBase dSIBase) throws IllegalArgumentException {
        this.logger.av.log(1000000, 131898, (Object)dSIBase);
        this.dsiTVTuner = (DSITVTuner)dSIBase;
        if (!this.setFullNotifications()) {
            this.setBaseNotifications();
        }
    }

    public void initDSIListeners(DSIServiceManager dSIServiceManager) {
        this.logger.av.log(1000000, 131899);
        dSIServiceManager.registerDSIListener((org.dsi.ifc.tvtuner.DSITVTunerListener.class).getName(), 0, this.sourceListener);
    }

    public int getActiveContentType() {
        return 6;
    }

    private void setBaseNotifications() {
        if (this.dsiTVTuner != null) {
            try {
                this.logger.av.log(1000000, 131900);
                this.dsiTVTuner.setNotification(this.sourceListener.getNotifications(), (DSIListener)this.sourceListener);
            }
            catch (Exception exception) {
                this.logger.av.log(10000, 131901, (Throwable)exception);
            }
        }
    }

    private boolean setFullNotifications() {
        if (this.fullNotificationsSet) {
            return true;
        }
        AVContentDSIListener aVContentDSIListener = this.sourceListener.getContentListener();
        if (this.dsiTVTuner != null && aVContentDSIListener != null) {
            try {
                this.logger.av.log(1000000, 131902);
                this.dsiTVTuner.setNotification(aVContentDSIListener.getNotifications(), (DSIListener)this.sourceListener);
                this.fullNotificationsSet = true;
            }
            catch (Exception exception) {
                this.logger.av.log(10000, 131903, (Throwable)exception);
            }
        }
        return this.fullNotificationsSet;
    }

}

