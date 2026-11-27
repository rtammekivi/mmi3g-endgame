/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.tvbroadcast;

import de.audi.tghu.media.app.source.TVTunerSource;
import de.audi.tghu.media.app.tvbroadcast.TVContent;
import de.audi.tghu.media.app.tvbroadcast.TVNormAreaSublist;
import de.audi.tghu.media.app.tvbroadcast.TVTunerContentListener;
import org.dsi.ifc.tvtuner.DSITVTuner;
import org.dsi.ifc.tvtuner.ServiceInfo;

public class DSIHandler {
    private final TVContent tv;
    private DSITVTuner dsiTVTuner;

    DSIHandler(TVContent tVContent) {
        this.tv = tVContent;
    }

    public void deregisterDSI() {
        this.tv.logger.dsi.log(1000000, 132078);
        this.dsiTVTuner = null;
    }

    public void registerDSI(DSITVTuner dSITVTuner) {
        this.tv.logger.dsi.log(1000000, 132079);
        this.dsiTVTuner = dSITVTuner;
        TVTunerSource tVTunerSource = (TVTunerSource)this.tv.mediaPlayer.sourceCtrl.getSource(7);
        tVTunerSource.setContentListener(new TVTunerContentListener(this.tv));
    }

    void setNormAreaSubList(TVNormAreaSublist tVNormAreaSublist) {
        this.tv.logger.dsi.log(10000000, 132080, (Object)tVNormAreaSublist);
        if (this.isDSIAvailable()) {
            try {
                this.dsiTVTuner.setNormAreaSubList(tVNormAreaSublist.toArray());
            }
            catch (Exception exception) {
                this.tv.logger.dsi.log(10000, 132081, (Object)tVNormAreaSublist);
            }
        }
    }

    public void setVideoFormat(int n) {
        try {
            this.tv.logger.dsi.log(10000000, 132082, (long)n);
            if (this.isDSIAvailable()) {
                this.dsiTVTuner.setVideoFormat(n);
            }
        }
        catch (Exception exception) {
            this.tv.logger.dsi.log(10000, 132083, (Throwable)exception);
        }
    }

    public void setTeletextZoom(int n) {
        try {
            this.tv.logger.dsi.log(10000000, 132084, (long)n);
            if (this.isDSIAvailable()) {
                this.dsiTVTuner.setTerminalMode(1, n);
            }
        }
        catch (Exception exception) {
            this.tv.logger.dsi.log(10000, 132085, (Throwable)exception);
        }
    }

    public void setNormArea(int n) {
        this.tv.logger.dsi.log(10000000, 132086, (long)n);
        try {
            if (this.isDSIAvailable()) {
                this.dsiTVTuner.setNormArea(n);
            }
        }
        catch (Exception exception) {
            this.tv.logger.dsi.log(10000, 132087, (long)n);
        }
    }

    public void setAudioFormat(int n) {
        try {
            if (this.tv.logger.dsi.getCurrentLogThreshold() == 100000000) {
                this.tv.logger.dsi.log(10000000, 132088, (Object)Integer.toHexString(n));
            } else {
                this.tv.logger.dsi.log(10000000, 132089, (long)n);
            }
            if (this.isDSIAvailable()) {
                this.dsiTVTuner.setAudioFormat(n);
            }
        }
        catch (Exception exception) {
            this.tv.logger.dsi.log(10000, 132090, (Throwable)exception);
        }
    }

    public void enableDiversity(boolean bl) {
        try {
            this.tv.logger.dsi.log(10000000, 132091, bl);
            if (this.isDSIAvailable()) {
                this.dsiTVTuner.enableDiversity(bl);
            }
        }
        catch (Exception exception) {
            this.tv.logger.dsi.log(10000, 132092, (Throwable)exception);
        }
    }

    void selectService(ServiceInfo serviceInfo) {
        this.tv.storage.setTunedService(serviceInfo);
        this.selectService(serviceInfo.id, serviceInfo.tvtype);
    }

    void selectService(long l, int n) {
        this.tv.mediaPlayer.getAudioManager().releaseTA();
        this.tv.demute();
        try {
            if (this.isDSIAvailable()) {
                this.tv.logger.dsi.log(10000000, 132093, l, (long)n);
                this.dsiTVTuner.selectService(l, n);
            }
        }
        catch (Exception exception) {
            this.tv.logger.dsi.log(10000, 132094, l, (long)n);
        }
    }

    void selectNextStation(int n) {
        this.tv.mediaPlayer.getAudioManager().releaseTA();
        this.tv.demute();
        try {
            this.tv.logger.dsi.log(10000000, 132095, (long)n);
            if (this.isDSIAvailable()) {
                this.dsiTVTuner.selectNextService(1, n);
            }
        }
        catch (Exception exception) {
            this.tv.logger.dsi.log(10000, 132096, (Throwable)exception);
        }
    }

    void selectPreviousStation(int n) {
        this.tv.mediaPlayer.getAudioManager().releaseTA();
        this.tv.demute();
        try {
            this.tv.logger.dsi.log(10000000, 132097, (long)n);
            if (this.isDSIAvailable()) {
                this.dsiTVTuner.selectNextService(2, n);
            }
        }
        catch (Exception exception) {
            this.tv.logger.dsi.log(10000, 132096, (Throwable)exception);
        }
    }

    void selectTVSource() {
        this.tv.mediaPlayer.getAudioManager().releaseTA();
        this.tv.demute();
        try {
            this.tv.logger.dsi.log(10000000, 132098);
            if (this.isDSIAvailable()) {
                this.dsiTVTuner.switchSource(0);
            }
        }
        catch (Exception exception) {
            this.tv.logger.dsi.log(10000, 132099, (Throwable)exception);
        }
    }

    void enableEPG(boolean bl) {
        int n;
        if (bl) {
            n = 2;
            this.tv.logger.dsi.log(10000000, 132100);
        } else {
            n = 1;
            this.tv.logger.dsi.log(10000000, 132101);
        }
        try {
            this.dsiTVTuner.setEPGMode(n);
        }
        catch (Exception exception) {
            this.tv.logger.dsi.log(10000, 132102, (long)n, (Throwable)exception);
        }
    }

    void getEPGDetailData(long l, int n) {
        this.tv.logger.dsi.log(10000000, 132103, l, (long)n);
        try {
            this.dsiTVTuner.getEPGDetailData(l, n);
        }
        catch (Exception exception) {
            this.tv.logger.dsi.log(10000, 132104, l, (long)n, (Throwable)exception);
        }
    }

    void setTeletextMode(boolean bl, boolean bl2) {
        this.tv.logger.dsi.log(10000000, "DSIHandler.setTeletextMode(%1, %2)", bl, bl2);
        int n = bl ? 2 : 1;
        int n2 = bl2 ? 2 : 1;
        this.setTerminalMode(n, n2);
    }

    public void setDatabroadcastMode(boolean bl) {
        this.tv.logger.dsi.log(10000000, "DSIHandler.setDatabroadcastMode(%1)", bl);
        int n = bl ? 4 : 1;
        this.setTerminalMode(n, 1);
    }

    public void setTerminalMode(int n, int n2) {
        this.tv.logger.dsi.log(10000000, 132105, (long)n, (long)n2);
        try {
            this.dsiTVTuner.setTerminalMode(n, n2);
        }
        catch (Exception exception) {
            this.tv.logger.dsi.log(10000, 132106, (long)n, (long)n2, (Throwable)exception);
        }
    }

    public void incMoved(int n) {
        this.tv.logger.dsi.log(10000000, 132107, (long)n);
        try {
            this.dsiTVTuner.incMoved((byte)n);
        }
        catch (Exception exception) {
            this.tv.logger.dsi.log(10000, 132108, (long)n, (Throwable)exception);
        }
    }

    public void keyPressed(int n, int n2) {
        this.tv.logger.dsi.log(10000000, 132109, (long)n, (long)n2);
        try {
            this.dsiTVTuner.keyPressed(n, n2);
        }
        catch (Exception exception) {
            this.tv.logger.dsi.log(10000, 132110, (long)n, (long)n2, (Throwable)exception);
        }
    }

    public void startAutostore() {
        this.tv.logger.dsi.log(10000000, "DSITVTuner.startAutostore()");
        try {
            this.dsiTVTuner.startAutostore();
        }
        catch (Exception exception) {
            this.tv.logger.dsi.log(10000, "DSITVTuner.startAutostore() failed!", (Throwable)exception);
        }
    }

    public void stopAutostore() {
        this.tv.logger.dsi.log(10000000, "DSITVTuner.stopAutostore()");
        try {
            this.dsiTVTuner.stopAutostore();
        }
        catch (Exception exception) {
            this.tv.logger.dsi.log(10000, "DSITVTuner.stopAutostore() failed!", (Throwable)exception);
        }
    }

    private boolean isDSIAvailable() {
        if (this.dsiTVTuner == null) {
            this.tv.logger.main.log(10000, 132111);
            return false;
        }
        return true;
    }
}

