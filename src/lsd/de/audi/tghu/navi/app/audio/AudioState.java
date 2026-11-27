/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.audio;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.navi.app.HMIListenerManager;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.audio.AudioManagement;
import de.audi.tghu.navi.app.audio.AudioStateMachine;
import org.dsi.ifc.audiomanagement.DSIAudioManagement;

public abstract class AudioState
implements AudioManagement {
    protected static LogChannel logChannel = Navigation.getAudioLogChannel();
    protected static DSIAudioManagement audioManagement = null;
    protected static AudioStateMachine stateMachine;
    protected static boolean requestAudio;
    protected static int currentConnection;

    public static void initilize(AudioStateMachine audioStateMachine) {
        stateMachine = audioStateMachine;
        currentConnection = 0;
        audioStateMachine.goTo(0);
    }

    protected int getConnectionType() {
        return HMIListenerManager.getInstance().getSetupListener().announcementOnCall() ? 116 : 117;
    }

    protected boolean isNaviAudioConnection(int n) {
        return n == 116 || n == 117;
    }

    protected void requestConnection() {
        int n = this.getConnectionType();
        logChannel.log(10000000, 263991, (long)n);
        try {
            audioManagement.requestConnection(n);
            currentConnection = n;
            stateMachine.goTo(1);
        }
        catch (Exception exception) {
            Navigation.handleDSIException(exception);
            currentConnection = 0;
            stateMachine.goTo(0);
        }
    }

    protected void fadeToConnection(int n) {
        logChannel.log(10000000, 263992, (long)n);
        try {
            audioManagement.fadeToConnection(n);
            stateMachine.goTo(2);
        }
        catch (Exception exception) {
            Navigation.handleDSIException(exception);
            this.releaseConnection(n);
        }
    }

    protected void releaseConnection(int n) {
        logChannel.log(10000000, 263993, (long)n);
        try {
            audioManagement.releaseConnection(n);
            stateMachine.goTo(4);
        }
        catch (Exception exception) {
            Navigation.handleDSIException(exception);
            stateMachine.goTo(0);
        }
    }

    protected void acknowledgeStopAudio(int n) {
        logChannel.log(10000000, 263994, (long)n);
        try {
            audioManagement.stopAudioDone(n);
        }
        catch (Exception exception) {
            Navigation.getAudioLogChannel().log(100000, 263995, (long)n, (Throwable)exception);
        }
        AudioState.initilize(stateMachine);
    }

    protected boolean abortAudioRequest() {
        boolean bl = false;
        try {
            Navigation.getInstance().getDSINav().afaAbort();
            bl = true;
        }
        catch (Exception exception) {
            Navigation.handleDSIException(exception);
        }
        logChannel.log(10000000, "AudioState#abortAudioRequest() - success: %1", bl);
        return bl;
    }

    protected boolean audioTrigger() {
        boolean bl = false;
        try {
            Navigation.getInstance().getDSINav().audioTrigger();
            bl = true;
        }
        catch (Exception exception) {
            Navigation.handleDSIException(exception);
        }
        logChannel.log(10000000, "AudioState#audioTrigger() - success: %1", bl);
        return bl;
    }

    public void updateAfaRequestAudio(boolean bl) {
        logChannel.log(10000000, 263996, bl);
        requestAudio = bl;
    }

    public void fadedIn(int n) {
        if (this.isNaviAudioConnection(n)) {
            logChannel.log(100000, 263997, (Object)this, (long)n);
        }
    }

    public void startConnection(int n) {
        if (this.isNaviAudioConnection(n)) {
            logChannel.log(100000, 263998, (Object)this, (long)n);
        }
    }

    public void stopConnection(int n) {
        if (this.isNaviAudioConnection(n)) {
            logChannel.log(10000000, 263999, (Object)this, (long)n);
            this.handleStopOrErrorConnection(n);
        }
    }

    public final void pauseConnection(int n) {
        if (this.isNaviAudioConnection(n)) {
            logChannel.log(100000, 264000, (Object)this, (long)n);
            this.releaseConnection(n);
        }
    }

    public final void errorConnection(int n, int n2) {
        if (this.isNaviAudioConnection(n)) {
            logChannel.log(100000, 264001, (Object)this, (long)n, (long)n2);
            this.handleStopOrErrorConnection(n);
        }
    }

    private void handleStopOrErrorConnection(int n) {
        logChannel.log(10000000, 264002, (Object)this, (long)n);
        if (requestAudio) {
            logChannel.log(100000, 264003, (Object)this);
            this.abortAudioRequest();
        }
        this.acknowledgeStopAudio(n);
    }

    static {
        requestAudio = false;
    }
}

