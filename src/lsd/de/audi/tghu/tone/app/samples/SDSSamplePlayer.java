/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tone.app.samples;

import de.audi.atip.sds.GCFContainer;
import de.audi.atip.sds.SDSApplication;
import de.audi.atip.sds.SDSService;
import de.audi.tghu.tone.app.ToneAppBase;

public class SDSSamplePlayer
implements SDSApplication {
    private final ToneAppBase tone;
    private SDSService sdsService;
    private boolean pttBlocked = false;
    private boolean waitingForSessionEnd = false;
    private boolean sdsSessionRunning = false;

    public SDSSamplePlayer(ToneAppBase toneAppBase) {
        this.tone = toneAppBase;
    }

    public void registerService(SDSService sDSService) {
        this.sdsService = sDSService;
    }

    public void deregisterService() {
        this.sdsService = null;
    }

    public void play() {
        try {
            this.pttBlocked = true;
            this.tone.logger.app.log(10000000, 655678);
            this.sdsService.sendSDSEvent(GCFContainer.VOLUME.id, -1);
            this.sdsSessionRunning = true;
        }
        catch (NullPointerException nullPointerException) {
            this.tone.logger.app.log(10000, 655679);
        }
    }

    public void stop() {
        try {
            if (this.pttBlocked) {
                this.tone.logger.app.log(10000000, 655680);
                this.sdsService.sendSDSEvent(GCFContainer.SILENT_ABORT.id, -1);
            } else {
                this.tone.logger.app.log(1000000, 655681);
            }
            this.pttBlocked = false;
        }
        catch (NullPointerException nullPointerException) {
            this.tone.logger.app.log(10000, 655682);
        }
    }

    public void callStopAudioDone() {
        if (this.sdsSessionRunning) {
            this.tone.logger.app.log(10000000, 655683);
            this.waitingForSessionEnd = true;
        } else {
            this.tone.logger.app.log(10000000, "SDSSamplePlayer.callStopAudioDone(): No SDS session running!");
            this.tone.getDSIHandler().stopAudioDone(86);
        }
    }

    public int[] getCommands() {
        return null;
    }

    public boolean isPTTBlocked() {
        return this.pttBlocked;
    }

    public void processCommand(int n, String string, String string2) {
        this.tone.logger.app.log(10000000, 655684, (Object)string2, (long)n);
    }

    public void sessionEnded() {
        this.sdsSessionRunning = false;
        if (this.waitingForSessionEnd) {
            this.waitingForSessionEnd = false;
            this.tone.logger.app.log(1000000, 655685, 86L);
            this.tone.getDSIHandler().stopAudioDone(86);
        }
    }

    public void pttTyped() {
    }

    public String getStatus(int n) {
        return null;
    }
}

