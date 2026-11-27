// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.info.app.tim;

import org.dsi.ifc.timtuner.TIMRecordingSettings;
import org.dsi.ifc.timtuner.TIMMemoUsage;
import de.audi.atip.metrics.Metrics;
import de.audi.atip.metrics.DateMetric;
import de.audi.atip.hmi.modelaccess.MetricsModelApp;
import org.dsi.ifc.timtuner.TIMTimer;
import org.dsi.ifc.timtuner.TIMMessage;
import de.audi.tghu.info.app.InfoModelBank;
import de.audi.tghu.info.app.ModelAccess;
import de.audi.atip.log.LogChannelFactory;
import java.util.Calendar;
import de.audi.atip.log.LogChannel;
import org.dsi.ifc.timtuner.TIMStatus;
import org.dsi.ifc.timtuner.DSITIMTunerListener;

public class TIMTunerDefaultListener implements DSITIMTunerListener
{
    protected TIMStatus timState;
    private AppTIMTuner timTunerApp;
    private LogChannel logDsi;
    Calendar cal;
    private int playTimeInSec;
    
    public TIMTunerDefaultListener(final AppTIMTuner timTunerApp, final LogChannelFactory logChannelFactory) {
        this.cal = Calendar.getInstance();
        this.playTimeInSec = -1;
        final InfoModelBank models = ModelAccess.getModels();
        this.logDsi = logChannelFactory.getLogChannel("App.TIM.DSI");
        models.tpMemoList.setMaxRows(9);
        models.tpMemoList.setMaxColumns(6);
        this.timState = new TIMStatus(0, -1);
        this.timTunerApp = timTunerApp;
    }
    
    public void stop() {
        this.timTunerApp = null;
        this.cal = null;
        this.logDsi = null;
        this.timState = null;
    }
    
    public TIMStatus getTIMState() {
        return this.timState;
    }
    
    public void setTIMStatus(final TIMStatus timState) {
        this.timState = timState;
    }
    
    void checkTIMAvailable() {
        final InfoModelBank models = ModelAccess.getModels();
        if (this.timState.getStatus() == 6) {
            this.logDsi.log(10000000, 327875);
            models.tpInfoAvailableChoice.setValue(2);
        }
        else if (models.tpMemoList.getLength() > 0) {
            this.logDsi.log(10000000, 327876);
            models.tpInfoAvailableChoice.setValue(1);
        }
        else {
            this.logDsi.log(10000000, 327877);
            models.tpInfoAvailableChoice.setValue(0);
        }
    }
    
    public void updateTIMAvailable(final int n, final int n2) {
        if (n2 == 1) {
            this.logDsi.log(10000000, 327878, n);
            if (n == 3 && this.timTunerApp.isTIMEntered()) {
                this.logDsi.log(10000000, 327879);
                this.timTunerApp.getAudioListener().requestAudioConnection();
            }
        }
        else {
            this.logDsi.log(100000, 327880, n2);
        }
    }
    
    public void asyncException(final int n, final String s, final int n2) {
        this.logDsi.log(10000, 327881, s, n, n2);
    }
    
    public void updateTIMMessageList(final TIMMessage[] array, final int n) {
        if (n == 1) {
            this.logDsi.log(10000000, 327882);
            final InfoModelBank models = ModelAccess.getModels();
            models.tpMemoList.clear();
            this.logDsi.log(10000000, 327883);
            this.logDsi.log(10000000, 327884);
            this.timTunerApp.fillMessageList(array);
            this.checkTIMAvailable();
            final int length = models.tpMemoList.getLength();
            this.logDsi.log(10000000, 327887, length);
            if (length > 0) {
                this.logDsi.log(10000000, 327888);
                models.tpMemoList.setSelected(0);
                if (this.timTunerApp.isTIMEntered()) {
                    this.logDsi.log(10000000, 327889);
                    this.timTunerApp.playFirstMessage();
                }
            }
        }
        else {
            this.logDsi.log(100000, 327890, n);
        }
    }
    
    public void updateTIMTimerList(final TIMTimer[] array, final int n) {
        if (n == 1) {
            this.logDsi.log(10000000, 327891, array.length);
            final InfoModelBank models = ModelAccess.getModels();
            int n2 = 0;
            if (array == null || array.length == 0) {
                this.logDsi.log(10000000, 327892);
                return;
            }
            for (int i = 0; i < array.length; ++i) {
                this.logDsi.log(10000000, 327893, array[i].getTimerID(), array[i].getTimerHour(), array[i].getTimerMinutes());
                this.cal.set(2000, 5, 30, array[i].getTimerHour(), array[i].getTimerMinutes());
                if (this.timTunerApp.getTimerId1() == array[i].getTimerID()) {
                    this.logDsi.log(10000000, 327894);
                    this.setTimer(array[i], models.setupTimer1Metrics);
                    if (array[i].isTimerActive()) {
                        n2 |= 0x1;
                    }
                }
                else if (this.timTunerApp.getTimerId2() == array[i].getTimerID()) {
                    this.logDsi.log(10000000, 327895);
                    this.setTimer(array[i], models.setupTimer2Metrics);
                    if (array[i].isTimerActive()) {
                        n2 |= 0x2;
                    }
                }
                else if (this.timTunerApp.getTimerId1() == -1) {
                    this.logDsi.log(10000000, 327896);
                    this.setTimer(array[i], models.setupTimer1Metrics);
                    this.timTunerApp.setTimerId1(array[i].getTimerID());
                    if (array[i].isTimerActive()) {
                        n2 |= 0x1;
                    }
                }
                else if (this.timTunerApp.getTimerId2() == -1) {
                    this.logDsi.log(10000000, 327897);
                    this.setTimer(array[i], models.setupTimer2Metrics);
                    this.timTunerApp.setTimerId2(array[i].getTimerID());
                    if (array[i].isTimerActive()) {
                        n2 |= 0x2;
                    }
                }
                else {
                    this.logDsi.log(100000, 327898);
                }
            }
            switch (n2) {
                case 3: {
                    models.tmcTimerstatusChoice.setValue(0);
                    break;
                }
                case 1: {
                    models.tmcTimerstatusChoice.setValue(1);
                    break;
                }
                case 2: {
                    models.tmcTimerstatusChoice.setValue(2);
                    break;
                }
                case 0: {
                    models.tmcTimerstatusChoice.setValue(3);
                    break;
                }
                default:
            }
        }
        else {
            this.logDsi.log(100000, 327899, n);
        }
    }
    
    private void setTimer(final TIMTimer timTimer, final MetricsModelApp metricsModelApp) {
        this.cal.set(2000, 5, 30, timTimer.getTimerHour(), timTimer.getTimerMinutes());
        final DateMetric metric = (DateMetric)metricsModelApp.getMetric();
        metric.setDate(this.cal.getTime());
        metricsModelApp.setMetric(metric);
    }
    
    public void updateTIMStatus(final TIMStatus timState, final int n) {
        if (n == 1) {
            final TIMStatus timState2 = this.timState;
            this.timState = timState;
            this.logDsi.log(10000000, 327900, timState);
            final InfoModelBank models = ModelAccess.getModels();
            if (this.timState.getStatus() == 2 || this.timState.getStatus() == 4) {
                this.playTimeInSec = timState.getTimePosition();
            }
            this.checkTIMAvailable();
            if (this.timState.getStatus() == 1) {
                this.logDsi.log(10000000, 327901);
            }
            else if (this.timState.getStatus() == 2) {
                this.logDsi.log(10000000, 327902);
                this.timTunerApp.timStateChangedToPlay();
            }
            if ((timState2.getStatus() == 2 || timState2.getStatus() == 4) && this.timState.getStatus() == 1) {
                this.logDsi.log(10000000, 327903);
                final TIMMessageRow timMessageRow = new TIMMessageRow();
                models.tpMemoList.getRow(models.tpMemoList.getSelected(), timMessageRow.getCells());
                this.logDsi.log(10000000, 327904, timMessageRow, this.playTimeInSec);
                if (this.playTimeInSec >= timMessageRow.getMessageLength() - 1 && this.playTimeInSec < timMessageRow.getMessageLength() + 1) {
                    this.logDsi.log(10000000, 327905);
                    this.timTunerApp.playNextMessage();
                }
            }
            else if (timState2.getStatus() == 5 && this.timState.getStatus() == 1) {
                this.logDsi.log(10000000, 327906);
                this.timTunerApp.playCurrentMsgFromStart();
            }
        }
        else {
            this.logDsi.log(100000, 327907, n);
        }
    }
    
    public void updateTIMMemoUsage(final TIMMemoUsage timMemoUsage, final int n) {
        if (n == 1) {
            this.logDsi.log(10000000, 327908, timMemoUsage.memoUsage);
        }
        else {
            this.logDsi.log(100000, 327909, n);
        }
    }
    
    public void playback(final int n) {
        this.logDsi.log(10000000, 327910, n);
    }
    
    public void updateTIMRecordingSettings(final TIMRecordingSettings timRecordingSettings, final int n) {
        if (n == 1) {
            this.logDsi.log(10000000, "TIMTunerDefaultListener#updateTIMRecordingSettings: %1", timRecordingSettings);
        }
    }
}
