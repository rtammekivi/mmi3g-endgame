/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.info.app.tim;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.info.app.InfoModelBank;
import de.audi.tghu.info.app.ModelAccess;
import de.audi.tghu.info.app.tim.AbstractButtonEventHandler;
import de.audi.tghu.info.app.tim.AppTIMTuner;
import de.audi.tghu.info.app.tim.cmd.HKNextCmd;

public class NextButtonHandler
extends AbstractButtonEventHandler {
    public NextButtonHandler(AppTIMTuner appTIMTuner, LogChannel logChannel) {
        super(appTIMTuner, logChannel);
    }

    protected void longPressedFinished() {
        this.logCh.log(10000000, 327749);
        if (this.appTim.isTIMEntered()) {
            this.logCh.log(10000000, 327750);
            this.appTim.checkStopPlayingTIMMessageFast();
        }
    }

    protected void longPressedStarted() {
        this.logCh.log(10000000, 327751);
        if (this.appTim.isTIMEntered()) {
            this.logCh.log(10000000, 327752);
            this.appTim.checkPlayingTIMMessageFastForward();
        }
    }

    protected void shortPressed() {
        this.logCh.log(10000000, 327753);
        if (this.appTim.isTIMEntered()) {
            InfoModelBank infoModelBank = ModelAccess.getModels();
            HKNextCmd.createHKNextCmd(this.appTim, this.logCh, 3000L);
        }
    }
}

