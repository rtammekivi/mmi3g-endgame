/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.info.app.tim;

import de.audi.atip.log.LogChannel;
import de.audi.atip.log.LogChannelFactory;
import de.audi.tghu.commandlist.CommandListManager;
import org.dsi.ifc.timtuner.DSITIMTunerListener;
import org.dsi.ifc.timtuner.TIMMemoUsage;
import org.dsi.ifc.timtuner.TIMMessage;
import org.dsi.ifc.timtuner.TIMRecordingSettings;
import org.dsi.ifc.timtuner.TIMStatus;
import org.dsi.ifc.timtuner.TIMTimer;

public class TIMTunerListener
implements DSITIMTunerListener {
    private CommandListManager cmdListManager;
    private LogChannel log;

    public TIMTunerListener(CommandListManager commandListManager, LogChannelFactory logChannelFactory) {
        this.cmdListManager = commandListManager;
        this.log = logChannelFactory.getLogChannel("App.TIM.DSI");
    }

    public void playback(int n) {
        this.log.log(10000000, 327754);
        ((DSITIMTunerListener)this.cmdListManager.getCurrentDSIListener()).playback(n);
    }

    public void updateTIMAvailable(int n, int n2) {
        this.log.log(10000000, 327755);
        ((DSITIMTunerListener)this.cmdListManager.getCurrentDSIListener()).updateTIMAvailable(n, n2);
    }

    public void updateTIMMemoUsage(TIMMemoUsage tIMMemoUsage, int n) {
        this.log.log(10000000, 327756);
        ((DSITIMTunerListener)this.cmdListManager.getCurrentDSIListener()).updateTIMMemoUsage(tIMMemoUsage, n);
    }

    public void updateTIMMessageList(TIMMessage[] tIMMessageArray, int n) {
        this.log.log(10000000, 327757);
        ((DSITIMTunerListener)this.cmdListManager.getCurrentDSIListener()).updateTIMMessageList(tIMMessageArray, n);
    }

    public void updateTIMStatus(TIMStatus tIMStatus, int n) {
        this.log.log(10000000, 327758);
        ((DSITIMTunerListener)this.cmdListManager.getCurrentDSIListener()).updateTIMStatus(tIMStatus, n);
    }

    public void updateTIMTimerList(TIMTimer[] tIMTimerArray, int n) {
        this.log.log(10000000, 327759);
        ((DSITIMTunerListener)this.cmdListManager.getCurrentDSIListener()).updateTIMTimerList(tIMTimerArray, n);
    }

    public void asyncException(int n, String string, int n2) {
        this.log.log(10000000, 327760);
        ((DSITIMTunerListener)this.cmdListManager.getCurrentDSIListener()).asyncException(n, string, n2);
    }

    public void updateTIMRecordingSettings(TIMRecordingSettings tIMRecordingSettings, int n) {
        if (n == 1) {
            this.log.log(10000000, "TIMTunerListener#updateTIMRecordingSettings: %1", (Object)tIMRecordingSettings);
        }
    }
}

