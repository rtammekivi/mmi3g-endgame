// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.atip.sysapp;

import de.audi.atip.hmi.modelaccess.LabelModelApp;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.timer.Timer;
import de.audi.atip.log.LogChannel;
import de.audi.atip.timer.TimerListener;

public class ProgressMonitor implements TimerListener
{
    private static final int PROGRESSBAR_VISIBLE = 0;
    private static final int PROGRESSBAR_INVISIBLE = 1;
    private LogChannel logChannel;
    private Timer progressTimer;
    private ChoiceModelApp progressModel;
    private LabelModelApp progressLabel;
    private ProgressMap progressMap;
    private int tasksCompleted;
    private int ticks;
    private int ticksPerTask;
    
    public ProgressMonitor(final LogChannel logChannel, final ChoiceModelApp progressModel, final LabelModelApp progressLabel, final ProgressMap progressMap, final long n) {
        this.logChannel = logChannel;
        this.progressModel = progressModel;
        this.progressLabel = progressLabel;
        this.progressMap = progressMap;
        this.progressTimer = new Timer("ProgressTimer", n, false, this);
        this.tasksCompleted = 0;
        this.ticks = 0;
        this.ticksPerTask = 100 / progressMap.getTaskCount();
        this.refreshProgress();
    }
    
    public void start() {
        this.logChannel.log(10000000, "ProgressMonitor#start()");
        synchronized (this) {
            this.tasksCompleted = 0;
            this.ticks = 0;
            this.setVisible(true);
            this.refreshProgress();
            this.progressTimer.restart();
        }
    }
    
    public void stop() {
        this.logChannel.log(10000000, "ProgressMonitor#stop()");
        synchronized (this) {
            this.progressTimer.cancel();
        }
    }
    
    private void pause() {
        this.logChannel.log(10000000, "ProgressMonitor#pause()");
        this.progressTimer.cancel();
    }
    
    private void resume() {
        this.logChannel.log(10000000, "ProgressMonitor#resume()");
        if (!this.progressTimer.isRunning()) {
            this.progressTimer.restart();
        }
    }
    
    public void taskCompleted(final int n) {
        this.logChannel.log(10000000, "ProgressMonitor#taskCompleted( %1 )", this.progressMap.taskIDToString(n));
        synchronized (this) {
            final int taskCompleted = this.progressMap.taskCompleted(n);
            if (taskCompleted != this.tasksCompleted) {
                this.tasksCompleted = taskCompleted;
                if (this.tasksCompleted < this.progressMap.getTaskCount()) {
                    this.ticks = 0;
                    this.resume();
                }
                else {
                    this.stop();
                }
                this.refreshProgress();
            }
        }
    }
    
    private void refreshProgress() {
        final boolean done = this.tasksCompleted == this.progressMap.getTaskCount();
        final int value = done ? 100 : (this.tasksCompleted * this.ticksPerTask + this.ticks);
        if (this.progressModel != null) {
            this.progressModel.setValue(value);
        }
        else {
            this.logChannel.log(10000000, "ProgressMonitor#refreshProgress() - progress: %1 %", value);
        }
        if (this.progressLabel != null) {
            this.progressLabel.setText(value + " %");
        }
    }
    
    public void setVisible(final boolean b) {
        if (this.progressModel != null) {
            this.progressModel.setStatus(b ? 0 : 1);
        }
    }
    
    public void fireTimer(final Timer timer) {
        synchronized (this) {
            if (this.ticks < this.ticksPerTask) {
                ++this.ticks;
                this.refreshProgress();
            }
            else {
                this.pause();
            }
        }
    }
    
    public void cancelTimer(final Timer timer) {
    }
    
    public interface ProgressMap
    {
        int getTaskCount();
        
        int taskCompleted(final int p0);
        
        String taskIDToString(final int p0);
    }
}
