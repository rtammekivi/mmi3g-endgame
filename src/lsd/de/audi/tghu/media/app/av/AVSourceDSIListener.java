/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.av;

import de.audi.tghu.media.app.av.AVContentDSIListener;
import de.audi.tghu.media.app.source.AVSource;
import org.dsi.ifc.tvtuner.DSITVTunerListener;
import org.dsi.ifc.tvtuner.EPGFullInfo;
import org.dsi.ifc.tvtuner.EPGShortInfo;
import org.dsi.ifc.tvtuner.EWSInfo;
import org.dsi.ifc.tvtuner.ProgramInfo;
import org.dsi.ifc.tvtuner.ServiceInfo;

public class AVSourceDSIListener
implements DSITVTunerListener {
    private final AVSource avSource;
    private AVContentDSIListener contentListener;

    public AVSourceDSIListener(AVSource aVSource) {
        this.avSource = aVSource;
    }

    public void setContentListener(AVContentDSIListener aVContentDSIListener) {
        if (aVContentDSIListener != null) {
            this.contentListener = aVContentDSIListener;
        }
    }

    public AVContentDSIListener getContentListener() {
        return this.contentListener;
    }

    public short[] getNotifications() {
        return new short[]{1};
    }

    public void updateTunerState(int n, int n2) {
        if (!this.isValid(n2, "updateTunerState")) {
            return;
        }
        this.avSource.getLogger().av.log(10000000, 131466, (long)n, (long)n2);
        this.avSource.setTunerState(n);
    }

    public void updateSelectedSource(int n, int n2) {
        if (!this.isValid(n2, "updateSelectedSource")) {
            return;
        }
        this.avSource.getLogger().av.log(10000000, 131467, (long)n, (long)n2);
        if (this.contentListener != null) {
            this.contentListener.updateSelectedSource(n);
        }
    }

    public void updateAV1Norm(int n, int n2) {
        if (!this.isValid(n2, "updateAV1Norm")) {
            return;
        }
        this.avSource.getLogger().av.log(10000000, 131468, (long)n, (long)n2);
        if (this.contentListener != null) {
            this.contentListener.updateAV1Norm(n);
        }
    }

    public void updateAV2Norm(int n, int n2) {
        if (!this.isValid(n2, "updateAV2Norm")) {
            return;
        }
        this.avSource.getLogger().av.log(10000000, 131469, (long)n, (long)n2);
        if (this.contentListener != null) {
            this.contentListener.updateAV2Norm(n);
        }
    }

    public void updateVideoFormat(int n, int n2) {
        if (!this.isValid(n2, "updateVideoFormat")) {
            return;
        }
        this.avSource.getLogger().av.log(10000000, 131470, (long)n, (long)n2);
        if (this.contentListener != null) {
            this.contentListener.updateVideoFormat(n);
        }
    }

    public void asyncException(int n, String string, int n2) {
        this.avSource.getLogger().av.log(10000, 131471, (Object)string, (long)n, (long)n2);
    }

    private boolean isValid(int n, String string) {
        switch (n) {
            case 1: {
                return true;
            }
            case 2: {
                this.avSource.getLogger().av.log(1000000, 131472, (Object)string);
                return false;
            }
            case 0: {
                this.avSource.getLogger().av.log(1000000, 131473, (Object)string);
                return false;
            }
        }
        this.avSource.getLogger().av.log(1000000, 131474, (Object)string, (long)n);
        return false;
    }

    public void switchSource(int n) {
    }

    public void TypeDescr(String string, int n) {
    }

    public void updateFBlockKey(int n, int n2) {
    }

    public void getEPGDetailData(int n) {
    }

    public void selectNextService(int n) {
    }

    public void selectService(int n) {
    }

    public void updateAudioFormat(int n, int n2) {
    }

    public void updateDiversityState(int n, int n2) {
    }

    public void updateEPGDetailData(EPGFullInfo ePGFullInfo, int n) {
    }

    public void updateEPGListData(EPGShortInfo[] ePGShortInfoArray, int n) {
    }

    public void updateEPGMode(int n, int n2) {
    }

    public void updateEPGProgress(byte by, int n) {
    }

    public void updateKeyPanelState(int n, int n2) {
    }

    public void updateMuteState(int n, int n2) {
    }

    public void updateScreenModeTT(int n, int n2) {
    }

    public void updateSelectedService(ProgramInfo programInfo, int n) {
    }

    public void updateServiceList(ServiceInfo[] serviceInfoArray, int n) {
    }

    public void updateTVNormArea(int n, int n2) {
    }

    public void updateTVNormAreaSubList(int[] nArray, int n) {
    }

    public void updateTVNormList(int[] nArray, int n) {
    }

    public void updateTerminalMode(int n, int n2) {
    }

    public void updatePresetKeyPanel(int n, int n2) {
    }

    public void startAutostore(int n) {
    }

    public void stopAutostore(int n) {
    }

    public void updateAutostoreProgress(byte by, int n) {
    }

    public void updateAutostoreRunning(boolean bl, int n) {
    }

    public void updateEWSInfoList(EWSInfo[] eWSInfoArray, int n) {
    }

    public void updateTypeDescr(String string, int n) {
    }
}

