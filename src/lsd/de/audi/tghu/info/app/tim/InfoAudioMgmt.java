/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.info.app.tim;

import de.audi.atip.interapp.HMIAudioManagementListener;
import de.audi.atip.log.LogChannel;
import de.audi.atip.log.LogChannelFactory;
import de.audi.tghu.info.app.tim.AppTIMTuner;
import org.dsi.ifc.audiomanagement.DSIAudioManagement;
import org.dsi.ifc.audiomanagement.DSIAudioManagementListener;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;

public class InfoAudioMgmt
implements DSIAudioManagementListener,
HMIAudioManagementListener {
    AppTIMTuner timTunerApp;
    DSIAudioManagement dsiAudio;
    private LogChannel logger;
    private boolean audioActive = false;

    public InfoAudioMgmt(AppTIMTuner appTIMTuner, LogChannelFactory logChannelFactory) {
        this.logger = logChannelFactory.getLogChannel("App.TIM.Audio");
        this.timTunerApp = appTIMTuner;
    }

    public boolean isAudioActive() {
        return this.audioActive;
    }

    public void stop() {
        this.dsiAudio = null;
        this.timTunerApp = null;
        this.logger = null;
    }

    public void setAudioManagementDSI(DSIAudioManagement dSIAudioManagement) {
        this.dsiAudio = dSIAudioManagement;
    }

    public void requestAudioConnection() {
        if (this.dsiAudio == null) {
            this.logger.log(10000, 327853);
            return;
        }
        try {
            this.logger.log(10000000, 327854);
            this.dsiAudio.requestConnection(30);
        }
        catch (DSIFatalException dSIFatalException) {
            this.logger.log(10000, 327855, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logger.log(10000, 327855, (Throwable)dSINonFatalException);
        }
    }

    public void releaseAudioConnection() {
        if (this.dsiAudio == null) {
            this.logger.log(10000, 327856);
            return;
        }
        try {
            this.logger.log(10000000, 327857);
            this.dsiAudio.releaseConnection(30);
        }
        catch (DSIFatalException dSIFatalException) {
            this.logger.log(10000, 327858, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logger.log(10000, 327858, (Throwable)dSINonFatalException);
        }
    }

    public void responseActiveConnection(int n, int n2) {
        if (n != 30) {
            return;
        }
        this.logger.log(10000000, 327859, (long)n2);
    }

    public void pauseConnection(int n) {
        if (n != 30) {
            return;
        }
        this.logger.log(10000000, 327860);
        this.timTunerApp.audioConnectionPaused();
        this.acknowledgeStopAudio(n);
    }

    public void fadedIn(int n) {
        if (n != 30) {
            return;
        }
        this.logger.log(10000000, 327861);
        this.timTunerApp.checkPlayingTIMMessage();
        this.audioActive = true;
    }

    public void startConnection(int n) {
        if (this.dsiAudio == null) {
            this.logger.log(10000, 327862);
            return;
        }
        if (n != 30) {
            return;
        }
        if (!this.timTunerApp.isTIMEntered()) {
            this.logger.log(10000000, "[InfoAudioMgmt#startConnection] TIM list is not entered, do not fade in but release TIM connection.");
            this.releaseAudioConnection();
            return;
        }
        try {
            this.logger.log(10000000, 327863);
            this.logger.log(10000000, 327864);
            this.dsiAudio.releaseConnection(5);
            this.dsiAudio.fadeToConnection(30);
        }
        catch (DSIFatalException dSIFatalException) {
            this.logger.log(10000, 327855, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logger.log(10000, 327855, (Throwable)dSINonFatalException);
        }
    }

    public void stopConnection(int n) {
        if (n != 30) {
            return;
        }
        this.logger.log(10000000, 327865);
        this.audioActive = false;
        this.acknowledgeStopAudio(n);
    }

    private void acknowledgeStopAudio(int n) {
        try {
            this.logger.log(10000000, 327866, (long)n);
            this.dsiAudio.stopAudioDone(n);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logger.log(10000000, 327867, (long)n);
        }
        catch (DSIFatalException dSIFatalException) {
            this.logger.log(10000000, 327868, (long)n);
        }
    }

    public void asyncException(int n, String string, int n2) {
        this.logger.log(10000, 327869, (Object)string, (long)n);
    }

    public void errorConnection(int n, int n2) {
        if (n != 30) {
            return;
        }
        this.logger.log(10000000, 327870, (long)n2);
        this.audioActive = false;
        this.acknowledgeStopAudio(n);
    }

    public void responseActiveEntertainmentConnection(int n, int n2) {
        if (n != 30) {
            return;
        }
        this.logger.log(10000000, 327871, (long)n2);
    }

    public void updateAMAvailable(boolean bl, int n) {
    }

    public void updateAMAvailable(boolean bl) {
        this.logger.log(10000000, 327872);
        if (this.timTunerApp.isTIMEntered()) {
            if (bl) {
                this.logger.log(1000000, 327873, bl);
                this.requestAudioConnection();
            } else {
                this.logger.log(1000000, 327874, bl);
                this.timTunerApp.audioConnectionPaused();
            }
        }
    }
}

