/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.tvbroadcast;

import de.audi.tghu.media.app.source.TVTunerSource;
import de.audi.tghu.media.app.tvbroadcast.TVLogger;
import de.audi.tghu.media.app.tvbroadcast.TVTunerContentListener;
import de.audi.tghu.media.app.tvbroadcast.TVUtil;
import org.dsi.ifc.tvtuner.DSITVTunerListener;
import org.dsi.ifc.tvtuner.EPGFullInfo;
import org.dsi.ifc.tvtuner.EPGShortInfo;
import org.dsi.ifc.tvtuner.EWSInfo;
import org.dsi.ifc.tvtuner.ProgramInfo;
import org.dsi.ifc.tvtuner.ServiceInfo;

public class TVTunerSourceListener
implements DSITVTunerListener {
    private final TVLogger logger = new TVLogger();
    private final TVTunerSource tvSource;
    private TVTunerContentListener contentListener;

    public TVTunerSourceListener(TVTunerSource tVTunerSource) {
        this.tvSource = tVTunerSource;
    }

    public void setContentListener(TVTunerContentListener tVTunerContentListener) {
        if (tVTunerContentListener != null) {
            this.contentListener = tVTunerContentListener;
        }
    }

    public short[] getNotifications() {
        return new short[]{1};
    }

    public void selectService(int n) {
        if (this.logger.dsi.getCurrentLogThreshold() < 100000000) {
            this.logger.dsi.log(10000000, 132041, (long)n);
        } else {
            this.logger.dsi.log(100000000, 132041, (Object)TVUtil.getResultLabel(n));
        }
    }

    public void selectNextService(int n) {
        if (this.logger.dsi.getCurrentLogThreshold() < 100000000) {
            this.logger.dsi.log(10000000, 132042, (long)n);
        } else {
            this.logger.dsi.log(100000000, 132042, (Object)TVUtil.getServiceState(n));
        }
    }

    public void switchSource(int n) {
        if (this.logger.dsi.getCurrentLogThreshold() < 100000000) {
            this.logger.dsi.log(10000000, 132043, (long)n);
        } else {
            this.logger.dsi.log(100000000, 132043, (Object)TVUtil.getResultLabel(n));
        }
        if (this.contentListener != null) {
            this.contentListener.switchSource(n);
        }
    }

    public void TypeDescr(String string, int n) {
    }

    public void getEPGDetailData(int n) {
        if (this.logger.dsi.getCurrentLogThreshold() < 100000000) {
            this.logger.dsi.log(10000000, 132044, (long)n);
        } else {
            this.logger.dsi.log(100000000, 132044, (Object)TVUtil.getResultLabel(n));
        }
    }

    public void updateTunerState(int n, int n2) {
        if (!this.isValid(n2, "updateTunerState")) {
            return;
        }
        if (this.logger.dsi.getCurrentLogThreshold() < 100000000) {
            this.logger.dsi.log(10000000, 132045, (long)n);
        } else {
            this.logger.dsi.log(100000000, 132045, (Object)TVUtil.getTunerState(n));
        }
        this.tvSource.setTunerState(n);
        if (this.contentListener != null) {
            this.contentListener.updateTunerState(n);
        }
    }

    public void updateFBlockKey(int n, int n2) {
        if (!this.isValid(n2, "updateFBlockKey")) {
            return;
        }
        this.logger.dsi.log(10000000, 132046, (long)n);
    }

    public void updateScreenModeTT(int n, int n2) {
        if (!this.isValid(n2, "updateScreenModeTT")) {
            return;
        }
        this.logger.dsi.log(10000000, 132047, (long)n);
        if (this.contentListener != null) {
            this.contentListener.updateScreenModeTT(n);
        }
    }

    public void updateVideoFormat(int n, int n2) {
        if (!this.isValid(n2, "updateVideoFormat")) {
            return;
        }
        this.logger.dsi.log(10000000, 132048, (long)n);
        if (this.contentListener != null) {
            this.contentListener.updateVideoFormat(n);
        }
    }

    public void updateServiceList(ServiceInfo[] serviceInfoArray, int n) {
        if (!this.isValid(n, "updateServiceList")) {
            return;
        }
        if (serviceInfoArray == null) {
            this.logger.dsi.log(10000, 132049);
            return;
        }
        if (this.logger.dsi.getCurrentLogThreshold() < 100000000) {
            this.logger.dsi.log(10000000, 132050, (long)serviceInfoArray.length);
        } else {
            this.logger.dsi.log(100000000, 132050, (Object)TVUtil.toString(serviceInfoArray));
        }
        if (this.contentListener != null) {
            this.contentListener.updateServiceList(serviceInfoArray);
        }
    }

    public void updateSelectedService(ProgramInfo programInfo, int n) {
        if (!this.isValid(n, "updateSelectedService")) {
            return;
        }
        if (programInfo == null) {
            this.logger.dsi.log(10000, 132051);
            return;
        }
        this.logger.dsi.log(10000000, 132052, (Object)programInfo);
        if (this.contentListener != null) {
            this.contentListener.updateSelectedService(programInfo);
        }
    }

    public void updateSelectedSource(int n, int n2) {
        if (!this.isValid(n2, "updateSelectedSource")) {
            return;
        }
        if (this.logger.dsi.getCurrentLogThreshold() < 100000000) {
            this.logger.dsi.log(10000000, 132053, (long)n);
        } else {
            this.logger.dsi.log(100000000, 132053, (Object)TVUtil.getSourceLabel(n));
        }
        if (this.contentListener != null) {
            this.contentListener.updateSelectedSource(n);
        }
    }

    public void updateTVNormArea(int n, int n2) {
        if (!this.isValid(n2, "updateTVNormArea")) {
            return;
        }
        if (this.logger.dsi.getCurrentLogThreshold() == 100000000) {
            this.logger.dsi.log(10000000, 132054, (Object)Integer.toHexString(n));
        } else {
            this.logger.dsi.log(10000000, 132055, (long)n);
        }
        if (this.contentListener != null) {
            this.contentListener.updateTVNormArea(n);
        }
    }

    public void updateAudioFormat(int n, int n2) {
    }

    public void updateTerminalMode(int n, int n2) {
        if (!this.isValid(n2, "updateTerminalMode")) {
            return;
        }
        this.logger.dsi.log(10000000, 132056, (long)n);
        if (this.contentListener != null) {
            this.contentListener.updateTerminalMode(n);
        }
    }

    public void updateKeyPanelState(int n, int n2) {
        if (!this.isValid(n2, "updateKeyPanelState")) {
            return;
        }
        this.logger.dsi.log(10000000, 132057, (long)n);
    }

    public void updateDiversityState(int n, int n2) {
        if (!this.isValid(n2, "updateDiversityState")) {
            return;
        }
        this.logger.dsi.log(10000000, 132058, (long)n);
        if (this.contentListener != null) {
            this.contentListener.updateDiversityState(n);
        }
    }

    public void updateTVNormAreaSubList(int[] nArray, int n) {
        if (!this.isValid(n, "updateTVNormAreaSubList")) {
            return;
        }
        if (nArray == null) {
            this.logger.dsi.log(10000, 132059);
            return;
        }
        this.logger.dsi.log(10000000, 132060, (long)nArray.length);
    }

    public void updateAV1Norm(int n, int n2) {
    }

    public void updateAV2Norm(int n, int n2) {
    }

    public void updateEPGDetailData(EPGFullInfo ePGFullInfo, int n) {
        if (!this.isValid(n, "updateEPGDetailData")) {
            return;
        }
        if (ePGFullInfo == null) {
            this.logger.dsi.log(10000, 132061);
            return;
        }
        if (this.logger.dsi.getCurrentLogThreshold() != 100000000) {
            this.logger.dsi.log(10000000, 132062);
        } else {
            this.logger.dsi.log(100000000, 132063, (Object)ePGFullInfo);
        }
        if (this.contentListener != null) {
            this.contentListener.updateEPGDetailData(ePGFullInfo);
        }
    }

    public void updateEPGListData(EPGShortInfo[] ePGShortInfoArray, int n) {
        if (!this.isValid(n, "updateEPGListData")) {
            return;
        }
        if (ePGShortInfoArray == null) {
            this.logger.dsi.log(10000, 132064);
            return;
        }
        if (this.logger.dsi.getCurrentLogThreshold() != 100000000) {
            this.logger.dsi.log(10000000, 132065, (long)ePGShortInfoArray.length);
        } else {
            StringBuffer stringBuffer = new StringBuffer(1000);
            for (int i = 0; i < ePGShortInfoArray.length; ++i) {
                stringBuffer.append('[');
                stringBuffer.append(i);
                stringBuffer.append("] ");
                stringBuffer.append(ePGShortInfoArray[i]);
                stringBuffer.append('\n');
            }
            this.logger.dsi.log(100000000, 132066, (Object)stringBuffer.toString());
        }
        if (this.contentListener != null) {
            this.contentListener.updateEPGListData(ePGShortInfoArray);
        }
    }

    public void updateEPGMode(int n, int n2) {
        if (!this.isValid(n2, "updateEPGMode")) {
            return;
        }
        this.logger.dsi.log(10000000, 132067, (long)n);
    }

    public void updatePresetKeyPanel(int n, int n2) {
        if (!this.isValid(n2, "updatePresetKeyPanel")) {
            return;
        }
        this.logger.dsi.log(10000000, 132068, (long)n);
    }

    public void updateEPGProgress(byte by, int n) {
        if (!this.isValid(n, "updateEPGProgress")) {
            return;
        }
        this.logger.dsi.log(10000000, 132069, (long)by);
        if (this.contentListener != null) {
            this.contentListener.updateEPGProgress(by);
        }
    }

    public void updateMuteState(int n, int n2) {
        if (!this.isValid(n2, "updateMuteState")) {
            return;
        }
        if (this.logger.dsi.getCurrentLogThreshold() < 100000000) {
            this.logger.dsi.log(10000000, 132070, (long)n);
        } else {
            this.logger.dsi.log(100000000, 132070, (Object)TVUtil.getMuteLabel(n));
        }
        if (this.contentListener != null) {
            this.contentListener.updateMuteState(n);
        }
    }

    public void updateTVNormList(int[] nArray, int n) {
        if (!this.isValid(n, "updateTVNormList")) {
            return;
        }
        if (nArray == null) {
            this.logger.dsi.log(10000, 132071);
            return;
        }
        if (this.logger.dsi.getCurrentLogThreshold() != 100000000) {
            this.logger.dsi.log(10000000, 132072, (long)nArray.length);
        } else {
            this.logger.dsi.log(100000000, 132073, (Object)TVUtil.toString(nArray));
        }
        if (this.contentListener != null) {
            this.contentListener.updateTVNormList(nArray);
        }
    }

    public void startAutostore(int n) {
        this.logger.dsi.log(10000000, "DSITVTunerListener.startAutostore( %1 )", (long)n);
    }

    public void stopAutostore(int n) {
        this.logger.dsi.log(10000000, "DSITVTunerListener.stopAutostore( %1 )", (long)n);
    }

    public void updateAutostoreProgress(byte by, int n) {
        this.logger.dsi.log(10000000, "DSITVTunerListener.updateAutostoreProgress(%1, %2)", (long)by, (long)n);
    }

    public void updateAutostoreRunning(boolean bl, int n) {
        this.logger.dsi.log(10000000, "DSITVTunerListener.updateAutostoreRunning(%1, %2)", bl, (long)n);
        if (!this.isValid(n, "updateAutostoreRunning")) {
            return;
        }
        this.contentListener.updateAutostoreRunning(bl);
    }

    public void updateEWSInfoList(EWSInfo[] eWSInfoArray, int n) {
        if (this.logger.dsi.getCurrentLogThreshold() != 100000000) {
            this.logger.dsi.log(10000000, "DSITVTunerListener.updateEWSInfoList() valid:%1 length:%2", (long)n, (long)eWSInfoArray.length);
        } else {
            this.logger.dsi.log(100000000, "DSITVTunerListener.updateEWSInfoList() valid:%2 %1", (Object)TVUtil.toString(eWSInfoArray), (long)n);
        }
        if (!this.isValid(n, "updateEWSInfoList")) {
            return;
        }
        this.contentListener.updateEWSInfoList(eWSInfoArray);
    }

    public void updateTypeDescr(String string, int n) {
        this.logger.dsi.log(10000000, "DSITVTunerListener.updateTypeDescr(%1, %2)", (Object)string, (long)n);
    }

    public void asyncException(int n, String string, int n2) {
        this.logger.dsi.log(10000, 132074, (Object)string, (long)n, (long)n2);
    }

    private boolean isValid(int n, String string) {
        switch (n) {
            case 1: {
                return true;
            }
            case 2: {
                this.logger.dsi.log(100000, 132075, (Object)string);
                return false;
            }
            case 0: {
                this.logger.dsi.log(100000, 132076, (Object)string);
                return false;
            }
        }
        this.logger.dsi.log(100000, 132077, (Object)string, (long)n);
        return false;
    }
}

