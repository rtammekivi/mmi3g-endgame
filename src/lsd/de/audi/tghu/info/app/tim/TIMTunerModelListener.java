/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.info.app.tim;

import de.audi.atip.hmi.model.ChoiceListener;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.model.MetricsListener;
import de.audi.atip.log.LogChannel;
import de.audi.atip.log.LogChannelFactory;
import de.audi.tghu.info.app.InfoHMIApplication;
import de.audi.tghu.info.app.InfoModelBank;
import de.audi.tghu.info.app.ModelAccess;
import de.audi.tghu.info.app.tim.AppTIMTuner;
import de.audi.tghu.info.app.tim.NextButtonHandler;
import de.audi.tghu.info.app.tim.PreviousButtonHandler;

public class TIMTunerModelListener
implements ListListener,
ChoiceListener,
MetricsListener {
    private LogChannel logHmi;
    private AppTIMTuner timTunerApp;
    private NextButtonHandler nextHandler;
    private PreviousButtonHandler previousHandler;

    public TIMTunerModelListener(AppTIMTuner appTIMTuner, InfoHMIApplication infoHMIApplication, LogChannelFactory logChannelFactory) {
        this.timTunerApp = appTIMTuner;
        this.logHmi = logChannelFactory.getLogChannel("App.TIM.HMI");
        InfoModelBank infoModelBank = ModelAccess.getModels();
        infoModelBank.tmcTimerstatusChoice.setChoiceListener(this);
        infoModelBank.tpMemoList.setMaxColumns(2);
        infoModelBank.tpMemoList.setMaxRows(20);
        infoModelBank.tpMemoList.setListListener(this);
        this.nextHandler = new NextButtonHandler(this.timTunerApp, this.logHmi);
        this.previousHandler = new PreviousButtonHandler(this.timTunerApp, this.logHmi);
        infoHMIApplication.addHkNextButtonListener(this.nextHandler);
        infoHMIApplication.addHkPreviousButtonListener(this.previousHandler);
        infoModelBank.tpInfoAvailableChoice.setValue(0);
        infoModelBank.tpMemoList.setSelected(-1);
        infoModelBank.setupTimer1Metrics.setMetricsListener(this);
        infoModelBank.setupTimer2Metrics.setMetricsListener(this);
    }

    public void stop() {
        this.timTunerApp = null;
        this.logHmi = null;
    }

    NextButtonHandler getNextButtonHandler() {
        return this.nextHandler;
    }

    PreviousButtonHandler getPreviousButtonHandler() {
        return this.previousHandler;
    }

    public void itemSelected(int n, int n2, int n3) {
        InfoModelBank infoModelBank = ModelAccess.getModels();
        switch (n) {
            case 50032: {
                this.logHmi.log(10000000, 327918, (long)n2);
                infoModelBank.tmcTimerstatusChoice.setValue(n2);
                this.timTunerApp.setTimer(infoModelBank.setupTimer1Metrics, 1, this.timTunerApp.getTimerId1());
                this.timTunerApp.setTimer(infoModelBank.setupTimer2Metrics, 2, this.timTunerApp.getTimerId2());
                break;
            }
            case 50034: {
                this.logHmi.log(10000000, 327919, (long)n2);
                if (this.timTunerApp.getAudioListener().isAudioActive()) {
                    this.logHmi.log(10000000, 327920);
                    this.timTunerApp.checkTIMStateTriggeredByHMI(n2);
                    break;
                }
                this.logHmi.log(10000000, 327921);
                break;
            }
            default:
        }
    }

    public void itemReleased(int n, int n2, int n3) {
    }

    public void itemFocused(int n, int n2, int n3) {
    }

    public void keyPressed(int n) {
        this.logHmi.log(10000000, 327922, (long)n);
    }

    public void keyReleased(int n) {
        this.logHmi.log(10000000, 327923, (long)n);
    }

    public void keyTyped(int n) {
    }

    public void metricsUpdated(int n) {
        InfoModelBank infoModelBank = ModelAccess.getModels();
        switch (n) {
            case 50009: {
                this.logHmi.log(10000000, 327924);
                this.timTunerApp.setTimer(infoModelBank.setupTimer1Metrics, 1, this.timTunerApp.getTimerId1());
                break;
            }
            case 50010: {
                this.logHmi.log(10000000, 327925);
                this.timTunerApp.setTimer(infoModelBank.setupTimer2Metrics, 2, this.timTunerApp.getTimerId2());
                break;
            }
            default: {
                this.logHmi.log(10000000, 327926, (long)n);
            }
        }
    }
}

