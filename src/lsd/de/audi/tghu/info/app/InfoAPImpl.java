/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.info.app;

import de.audi.atip.log.LogChannel;
import de.audi.atip.statemachine.ap.InfoActionProxy;
import de.audi.atip.sysapp.SysApp;
import de.audi.tghu.info.app.tim.AppTIMTuner;
import de.audi.tghu.info.app.tmc.AppTMC;

public class InfoAPImpl
implements InfoActionProxy {
    private AppTIMTuner timTunerApp;
    private AppTMC tmcApp;
    private LogChannel logger;

    public InfoAPImpl(AppTIMTuner appTIMTuner, AppTMC appTMC, LogChannel logChannel) {
        this.timTunerApp = appTIMTuner;
        this.tmcApp = appTMC;
        this.logger = logChannel;
    }

    public void tpMemoListEntered() {
        this.logger.log(10000000, 327727);
        this.timTunerApp.tpMemoListEntered();
    }

    public void tpMemoListLeft() {
        this.logger.log(10000000, 327728);
        this.timTunerApp.tpMemoListLeft();
    }

    public void tpMemoListReset() {
        this.logger.log(10000000, 327729);
        this.timTunerApp.tpMemoListReset();
    }

    public void tpMemoAppEntered() {
        this.logger.log(10000000, 327730);
        SysApp.getInstance().getModelBank().combiTPMemoActiveChoice.setValue(1);
    }

    public void tpMemoAppLeft() {
        this.logger.log(10000000, 327731);
        SysApp.getInstance().getModelBank().combiTPMemoActiveChoice.setValue(0);
    }

    public void hmiActivated() {
        this.logger.log(10000000, 327732);
        this.timTunerApp.hmiActivated();
        this.tmcApp.hmiActivated();
    }

    public void hmiDeactivated() {
        this.logger.log(10000000, 327733);
        this.timTunerApp.hmiDeactivated();
        this.tmcApp.hmiDeactivated();
    }

    public void tpMemoTimerLeft() {
        this.logger.log(10000000, 327734);
    }

    public void tmcOverviewListEntered() {
        this.logger.log(10000000, 327735);
        this.tmcApp.tmcOverviewListEntered();
    }

    public void tmcOverviewListLeft() {
        this.logger.log(10000000, 327736);
        this.tmcApp.tmcOverviewListLeft();
    }

    public void tmcDetailViewEntered() {
        this.logger.log(10000000, 327737);
        this.tmcApp.tmcDetailViewEntered();
    }

    public void tmcDetailViewLeft() {
        this.logger.log(10000000, 327738);
        this.tmcApp.tmcDetailViewLeft();
    }

    public void tmcMapEntered() {
        this.logger.log(10000000, 327739);
        this.tmcApp.tmcMapEntered();
    }

    public void tmcMapLeft() {
        this.logger.log(10000000, 327740);
        this.tmcApp.tmcMapLeft();
    }

    public void tmcReadoutOverviewListEntered() {
        this.logger.log(10000000, 327741);
        this.tmcApp.tmcReadOutOverviewListEntered();
    }

    public void tmcReadoutOverviewListLeft() {
        this.logger.log(10000000, 327742);
        this.tmcApp.tmcReadOutOverviewListLeft();
    }

    public void tmcReadoutDetailViewEntered() {
        this.logger.log(10000000, 327743);
        this.tmcApp.tmcReadoutDetailViewEntered();
    }

    public void tmcReadoutDetailViewLeft() {
        this.logger.log(10000000, 327744);
        this.tmcApp.tmcReadoutDetailViewLeft();
    }

    public void tmcReadoutMapEntered() {
        this.logger.log(10000000, 327745);
        this.tmcApp.tmcReadoutMapEntered();
    }

    public void tmcReadoutMapLeft() {
        this.logger.log(10000000, 327746);
        this.tmcApp.tmcReadoutMapLeft();
    }

    public void tmcBreakfastMapEntered() {
        this.logger.log(10000000, 327747);
        this.tmcApp.tmcBreakfastMapEntered();
    }

    public void tmcBreakfastMapLeft() {
        this.logger.log(10000000, 327748);
        this.tmcApp.tmcBreakfastMapLeft();
    }
}

