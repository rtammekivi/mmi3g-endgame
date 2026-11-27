/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.info.app;

import de.audi.atip.base.Framework;
import de.audi.atip.log.LogChannel;
import de.audi.atip.log.LogChannelFactory;
import de.audi.atip.sds.GCFConst;
import de.audi.atip.sds.GCFContainer;
import de.audi.atip.sds.SDSApplication;
import de.audi.atip.sds.SDSCallContainer;
import de.audi.atip.sds.SDSService;
import de.audi.tghu.info.app.InfoModelBank;
import de.audi.tghu.info.app.ModelAccess;
import de.audi.tghu.info.app.tim.AppTIMTuner;
import de.audi.tghu.info.app.tmc.AppTMC;

public class SDSHandler
implements SDSApplication {
    private LogChannel logger;
    private AppTIMTuner timTuner;
    private AppTMC tmcApp;
    private SDSService sds;
    StringBuffer value = new StringBuffer();
    private int[] commands;
    private boolean tmcReadOutActive;
    private boolean timReadOutActive;

    public SDSHandler(LogChannelFactory logChannelFactory, AppTIMTuner appTIMTuner, AppTMC appTMC) {
        this.commands = new int[]{SDSCallContainer.NAVI_TMCREADOUT.id, SDSCallContainer.TUNER_TRAFFICPROGRAMREADOUT.id, SDSCallContainer.SYSTEM_VIDEOSET.id};
        this.tmcReadOutActive = false;
        this.timReadOutActive = false;
        this.timTuner = appTIMTuner;
        this.tmcApp = appTMC;
        this.logger = logChannelFactory.getLogChannel("App.Info.SDS");
        this.logger.log(10000000, 327704);
    }

    public int[] getCommands() {
        return this.commands;
    }

    public void setSDSService(SDSService sDSService) {
        this.sds = sDSService;
    }

    public boolean isPTTBlocked() {
        return false;
    }

    public String getStatus(int n) {
        return null;
    }

    public void processCommand(int n, String string, String string2) {
        this.logger.log(10000000, 327705);
        if (n == SDSCallContainer.NAVI_TMCREADOUT.id) {
            this.logger.log(10000000, 327706);
            this.tmcReadOutActive = true;
            this.sendSDSOk(SDSCallContainer.NAVI_TMCREADOUT.id, string);
        } else if (n == SDSCallContainer.TUNER_TRAFFICPROGRAMREADOUT.id) {
            this.logger.log(10000000, 327707);
            this.timReadOutActive = true;
            this.sendSDSOk(SDSCallContainer.TUNER_TRAFFICPROGRAMREADOUT.id, string);
        } else if (n == SDSCallContainer.SYSTEM_VIDEOSET.id) {
            this.logger.log(10000000, 327708);
            this.processVideoSet(string, string2);
        } else {
            this.logger.log(10000, 327709, (long)n);
        }
    }

    private void processVideoSet(String string, String string2) {
        int n = SDSCallContainer.SYSTEM_VIDEOSET.id;
        int n2 = GCFContainer.SYSTEM_VIDEO_APPLICATION.getValue((String)string2).id;
        this.logger.log(10000000, 327710, (long)n2);
        if (n2 != GCFContainer.SYSTEM_VIDEO_NAVI_TMC.id) {
            this.logger.log(10000, 327711, (long)n2);
            this.sds.sendResult(n, string, GCFContainer.SDS_ERROR.id);
            return;
        }
        Framework.getHMIService().fireSMEvent(0, 223);
        this.logger.log(10000000, 327712);
        if (ModelAccess.getModels().tmcInfoAvailableChoice.getValue() == 1) {
            this.sendSDSOk(n, string);
            return;
        }
        this.logger.log(10000000, 327713);
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.SYSTEM_VIDEO_SET_RESULT.appendObject(stringBuffer, GCFContainer.SYSTEM_RESULT_DISABLED);
        this.sds.sendResult(n, string, stringBuffer.toString());
    }

    private void sendSDSOk(int n, String string) {
        this.sds.sendResult(n, string, GCFContainer.SDS_OK.id);
        this.logger.log(10000000, 327714);
    }

    SDSService getSDSService() {
        return this.sds;
    }

    public void sendPauseEvent() {
        if (this.sds == null) {
            this.logger.log(10000, 327715);
            return;
        }
        GCFConst gCFConst = GCFContainer.PAUSE;
        int n = gCFConst.id;
        this.logger.log(10000000, 327716, (Object)gCFConst.name, (long)n);
        this.sds.sendSDSEvent(n, GCFContainer.SYSTEM_VIDEO_TUNER.id);
    }

    public void sendResumeEvent(boolean bl) {
        if (this.sds == null) {
            this.logger.log(10000, 327717);
            return;
        }
        this.logger.log(10000000, 327718, bl);
        this.sds.sendSDSResumeEvent(GCFContainer.SYSTEM_VIDEO_TUNER.id, bl);
    }

    public void sessionEnded() {
        this.logger.log(10000000, 327719);
        if (this.tmcReadOutActive) {
            this.logger.log(10000000, 327720);
            InfoModelBank infoModelBank = ModelAccess.getModels();
            if (infoModelBank.tmcInfoAvailableChoice.getValue() == 1) {
                this.logger.log(10000000, 327721);
                Framework.getHMIService().fireSMEvent(0, 50012);
            } else {
                this.logger.log(10000000, 327722);
                this.tmcApp.speakNoTmcMessages();
            }
            this.tmcReadOutActive = false;
        } else if (this.timReadOutActive) {
            this.logger.log(10000000, 327723);
            InfoModelBank infoModelBank = ModelAccess.getModels();
            if (infoModelBank.tpInfoAvailableChoice.getValue() == 1) {
                this.logger.log(10000000, 327724);
                Framework.getHMIService().fireSMEvent(0, 50013);
            } else {
                this.logger.log(10000000, 327725);
                this.timTuner.speakNoTIMAvailable();
            }
            this.timReadOutActive = false;
        }
    }

    public void pttTyped() {
        this.logger.log(10000000, 327726);
    }
}

