/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.info.app.tim.cmd;

import de.audi.atip.log.LogChannel;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.commandlist.Command;
import de.audi.tghu.info.app.tim.AppTIMTuner;
import org.dsi.ifc.timtuner.DSITIMTunerListener;
import org.dsi.ifc.timtuner.TIMMemoUsage;
import org.dsi.ifc.timtuner.TIMMessage;
import org.dsi.ifc.timtuner.TIMStatus;
import org.dsi.ifc.timtuner.TIMTimer;

public abstract class TIMTunerCmd
extends Command
implements DSITIMTunerListener,
TimerListener {
    protected AppTIMTuner timApp;
    protected DSITIMTunerListener defaultListener;
    protected Timer timer;
    protected long timerValue;
    private boolean isCommandFinished = false;

    public TIMTunerCmd(AppTIMTuner appTIMTuner, LogChannel logChannel, long l) {
        super(logChannel);
        this.timApp = appTIMTuner;
        this.timerValue = l;
        this.defaultListener = this.timApp.getTIMTunerDefaultListener();
    }

    protected void startTimer() {
        this.logger.log(1000000, 328526);
        this.timer = new Timer(this.timerValue, true, this);
        this.timer.start();
    }

    public void cancelTimer(Timer timer) {
        this.logger.log(1000000, 328527);
    }

    public void fireTimer(Timer timer) {
        this.logger.log(1000000, 328528);
        this.finishCommand();
    }

    protected synchronized void finishCommand() {
        this.logger.log(1000000, 328529);
        if (this.isCommandFinished) {
            this.logger.log(1000000, 328530);
        } else {
            this.logger.log(1000000, 328531);
            this.isCommandFinished = true;
            this.commandList.commandFinished();
        }
    }

    public abstract String toString();

    public abstract void execute();

    public void playback(int n) {
        this.defaultListener.playback(n);
    }

    public void updateTIMAvailable(int n, int n2) {
        this.defaultListener.updateTIMAvailable(n, n2);
    }

    public void updateTIMMemoUsage(TIMMemoUsage tIMMemoUsage, int n) {
        this.defaultListener.updateTIMMemoUsage(tIMMemoUsage, n);
    }

    public void updateTIMMessageList(TIMMessage[] tIMMessageArray, int n) {
        this.defaultListener.updateTIMMessageList(tIMMessageArray, n);
    }

    public void updateTIMStatus(TIMStatus tIMStatus, int n) {
        this.defaultListener.updateTIMStatus(tIMStatus, n);
    }

    public void updateTIMTimerList(TIMTimer[] tIMTimerArray, int n) {
        this.defaultListener.updateTIMTimerList(tIMTimerArray, n);
    }
}

