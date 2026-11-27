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

public class HKPreviousCmd
extends TIMTunerCmd {
    public static final long TIMER_VALUE = 3000L;
    private int timStatus = -1;

    private HKPreviousCmd(AppTIMTuner appTIMTuner, LogChannel logChannel, long l) {
        super(appTIMTuner, logChannel, l);
    }

    public void execute() {
        this.logger.log(10000000, 328520);
        this.timApp.playPreviousMessage();
        this.startTimer();
    }

    public String toString() {
        return this.getClass().getName();
    }

    public void updateTIMStatus(TIMStatus tIMStatus, int n) {
        if (n == 1) {
            this.logger.log(10000000, 328521, (long)tIMStatus.getStatus());
            if (tIMStatus.getStatus() == 2 && this.timStatus == 1) {
                this.logger.log(10000000, 328522);
                this.finishCommand();
            } else if (tIMStatus.getStatus() == 1) {
                this.timStatus = 1;
                this.logger.log(10000000, 328523);
            } else {
                this.logger.log(10000000, 328524);
            }
        } else {
            this.logger.log(1000000, 328525);
        }
    }

    public static void createHKPreviousCmd(AppTIMTuner appTIMTuner, LogChannel logChannel, long l) {
        HKPreviousCmd hKPreviousCmd = new HKPreviousCmd(appTIMTuner, logChannel, l);
        CommandListManager commandListManager = appTIMTuner.getCmdListManager();
        CommandList commandList = new CommandList(commandListManager);
        commandList.add(hKPreviousCmd);
        commandListManager.setActiveCommandList(commandList);
    }

    public void updateTIMRecordingSettings(TIMRecordingSettings tIMRecordingSettings, int n) {
        if (n == 1) {
            this.logger.log(10000000, "HKPreviousCmd#updateTIMRecordingSettings: %1", (Object)tIMRecordingSettings);
        }
    }
}

