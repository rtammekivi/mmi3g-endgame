/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.info.app.tim;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.info.app.InfoModelBank;
import de.audi.tghu.info.app.ModelAccess;
import de.audi.tghu.info.app.tim.AbstractButtonEventHandler;
import de.audi.tghu.info.app.tim.AppTIMTuner;
import de.audi.tghu.info.app.tim.cmd.HKPreviousCmd;

public class PreviousButtonHandler
extends AbstractButtonEventHandler {
    public PreviousButtonHandler(AppTIMTuner appTIMTuner, LogChannel logChannel) {
        super(appTIMTuner, logChannel);
    }

    protected void longPressedFinished() {
        this.logCh.log(10000000, 327761);
        if (this.appTim.isTIMEntered()) {
            this.logCh.log(10000000, 327762);
            this.appTim.checkStopPlayingTIMMessageFast();
        }
    }

    protected void longPressedStarted() {
        this.logCh.log(10000000, 327763);
        if (this.appTim.isTIMEntered()) {
            this.logCh.log(10000000, 327764);
            this.appTim.checkPlayingTIMMessageFastBackward();
        }
    }

    protected void shortPressed() {
        this.logCh.log(10000000, 327765);
        if (this.appTim.isTIMEntered()) {
            InfoModelBank infoModelBank = ModelAccess.getModels();
            HKPreviousCmd.createHKPreviousCmd(this.appTim, this.logCh, 3000L);
        }
    }
}

