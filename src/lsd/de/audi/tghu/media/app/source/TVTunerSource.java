/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.source;

import de.audi.tghu.media.app.AbstractMediaSource;
import de.audi.tghu.media.app.DSIServiceManager;
import de.audi.tghu.media.app.MediaPlayer;
import de.audi.tghu.media.app.tvbroadcast.TVContent;
import de.audi.tghu.media.app.tvbroadcast.TVTunerContentListener;
import de.audi.tghu.media.app.tvbroadcast.TVTunerSourceListener;
import org.dsi.ifc.base.DSIBase;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.tvtuner.DSITVTuner;
import org.dsi.ifc.tvtuner.DSITVTunerListener;

public class TVTunerSource
extends AbstractMediaSource {
    private static final int AUDIO_CONNECTION = 29;
    private final TVTunerSourceListener sourceListener = new TVTunerSourceListener(this);
    private DSITVTuner dsiTv;
    private int tunerState = 0;

    public TVTunerSource(MediaPlayer mediaPlayer) {
        super(mediaPlayer, 7, "TV tuner");
        this.loadedMedia = 1;
        this.audioMgr.registerConnection(this.source, 29);
    }

    public DSITVTunerListener getDSITVTunerListener() {
        return this.sourceListener;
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
            this.logger.main.log(1000000, 131913);
            this.establishAudio();
        }
    }

    public void setContentListener(TVTunerContentListener tVTunerContentListener) {
        try {
            this.sourceListener.setContentListener(tVTunerContentListener);
            this.dsiTv.setNotification(tVTunerContentListener.getNotifications(), (DSIListener)this.sourceListener);
        }
        catch (NullPointerException nullPointerException) {
            this.logger.main.log(100000, 131914);
        }
        catch (Exception exception) {
            this.logger.main.log(100000, 131915);
        }
    }

    public boolean isInitialised() {
        if (this.dsiTv == null) {
            super.logger.main.log(100000, 131916);
            return false;
        }
        final boolean b = this.tunerState == 3 || this.tunerState == 4;
        if (!b) {
            super.logger.main.log(100000, 131917);
        }
        return b;
    }

    protected boolean activateDevice() {
        this.setDataState(false, true);
        return true;
    }

    public void establishAudio() {
        this.audioMgr.establishAudio(this.source, 29);
    }

    public DSIBase getSourceDSI() {
        return this.dsiTv;
    }

    public void setSourceListener(DSIListener dSIListener) {
    }

    public void deregisterSourceDSI(DSIBase dSIBase) throws IllegalArgumentException {
        if (dSIBase instanceof DSITVTuner) {
            this.dsiTv = null;
            TVContent tVContent = (TVContent)this.contentMgr.getContent(5);
            tVContent.dsi.deregisterDSI();
        }
    }

    public void registerSourceDSI(DSIBase dSIBase) throws IllegalArgumentException {
        try {
            this.dsiTv = (DSITVTuner)dSIBase;
            TVContent tVContent = (TVContent)this.contentMgr.getContent(5);
            tVContent.dsi.registerDSI(this.dsiTv);
            this.dsiTv.setNotification(this.sourceListener.getNotifications(), (DSIListener)this.sourceListener);
        }
        catch (ClassCastException classCastException) {
            this.logger.main.log(1000, 131918, (Object)dSIBase, (Throwable)classCastException);
        }
        catch (Exception exception) {
            this.logger.main.log(1000, 131919, (Object)dSIBase, (Throwable)exception);
        }
    }

    public void initDSIListeners(DSIServiceManager dSIServiceManager) {
        dSIServiceManager.registerDSIListener((org.dsi.ifc.tvtuner.DSITVTunerListener.class).getName(), 0, this.sourceListener);
    }

    public int getActiveContentType() {
        return 5;
    }

}

