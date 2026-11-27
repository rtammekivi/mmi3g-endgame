/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.info.app.tim.cmd;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.commandlist.CommandList;
import de.audi.tghu.commandlist.CommandListManager;
import de.audi.tghu.info.app.tim.AppTIMTuner;
import de.audi.tghu.info.app.tim.cmd.TIMTunerCmd;
import org.dsi.ifc.timtuner.TIMRecordingSettings;
import org.dsi.ifc.timtuner.TIMStatus;

public class HKNextCmd
extends TIMTunerCmd {
    public static final long TIMER_VALUE = 3000L;
    private int timStatus = -1;

    private HKNextCmd(AppTIMTuner appTIMTuner, LogChannel logChannel, long l) {
        super(appTIMTuner, logChannel, l);
    }

    public void execute() {
        this.logger.log(10000000, 328514);
        this.timApp.playNextMessage();
        this.startTimer();
    }

    public String toString() {
        return this.getClass().getName();
    }

    public void updateTIMStatus(TIMStatus tIMStatus, int n) {
        if (n == 1) {
            this.logger.log(10000000, 328515, (long)tIMStatus.getStatus());
            if (tIMStatus.getStatus() == 2 && this.timStatus == 1) {
                this.logger.log(10000000, 328516);
                this.finishCommand();
            } else if (tIMStatus.getStatus() == 1) {
                this.timStatus = 1;
                this.logger.log(10000000, 328517);
            } else {
                this.logger.log(10000000, 328518);
            }
        } else {
            this.logger.log(1000000, 328519);
        }
    }

    public static void createHKNextCmd(AppTIMTuner appTIMTuner, LogChannel logChannel, long l) {
        HKNextCmd hKNextCmd = new HKNextCmd(appTIMTuner, logChannel, l);
        CommandListManager commandListManager = appTIMTuner.getCmdListManager();
        CommandList commandList = new CommandList(commandListManager);
        commandList.add(hKNextCmd);
        commandListManager.setActiveCommandList(commandList);
    }

    public void updateTIMRecordingSettings(TIMRecordingSettings tIMRecordingSettings, int n) {
        if (n == 1) {
            this.logger.log(10000000, "HKNextCmd#updateTIMRecordingSettings: %1", (Object)tIMRecordingSettings);
        }
    }
}

