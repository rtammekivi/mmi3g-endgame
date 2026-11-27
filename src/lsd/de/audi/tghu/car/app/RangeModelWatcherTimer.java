// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.car.app;

import de.audi.atip.timer.Timer;
import de.audi.atip.hmi.modelaccess.RangeModelApp;
import de.audi.atip.timer.TimerListener;

class RangeModelWatcherTimer implements TimerListener
{
    private RangeModelApp watchedRangeModel;
    private int lastValidValue;
    private Timer timer;
    
    RangeModelWatcherTimer() {
        this.timer = null;
        this.timer = new Timer("RangeModelWatcher", 1000L, true, this);
    }
    
    synchronized void start(final RangeModelApp watchedRangeModel, final int value) {
        if (this.watchedRangeModel != watchedRangeModel) {
            this.watchedRangeModel = watchedRangeModel;
            this.lastValidValue = watchedRangeModel.getValue();
        }
        watchedRangeModel.setValue(value);
        this.timer.restart();
    }
    
    synchronized void updateWatchedRangeModel(final RangeModelApp rangeModelApp, final int n) {
        if (this.watchedRangeModel == rangeModelApp) {
            this.lastValidValue = n;
        }
        else {
            rangeModelApp.setValue(n);
        }
    }
    
    public void cancelTimer(final Timer timer) {
    }
    
    public synchronized void fireTimer(final Timer timer) {
        this.watchedRangeModel.setValue(this.lastValidValue);
        this.watchedRangeModel = null;
    }
}
