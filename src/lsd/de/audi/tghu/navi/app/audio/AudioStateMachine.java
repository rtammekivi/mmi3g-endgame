// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.navi.app.audio;

import org.dsi.ifc.audiomanagement.DSIAudioManagement;
import de.audi.tghu.navi.app.Navigation;
import de.audi.atip.log.LogChannel;
import de.audi.atip.interapp.ToneService;
import org.dsi.ifc.audiomanagement.DSIAudioManagementListener;

public class AudioStateMachine implements AudioManagement, DSIAudioManagementListener, ToneService
{
    public static final int STATE_CONNECTION_STOPPED = 0;
    public static final int STATE_WAIT_FOR_CONNECTION_STARTED = 1;
    public static final int STATE_WAIT_FOR_CONNECTION_FADEDIN = 2;
    public static final int STATE_CONNECTION_FADEDIN = 3;
    public static final int STATE_WAIT_FOR_CONNECTION_STOPPED = 4;
    private static final int STATE_COUNT = 5;
    private static AudioStateMachine instance;
    private LogChannel logChannel;
    private AudioState[] audioStates;
    private int currentState;
    private boolean naviInUseByTone;
    private long lastAnnouncementTimestamp;
    
    private AudioStateMachine() {
        this.lastAnnouncementTimestamp = 0L;
        this.logChannel = Navigation.getAudioLogChannel();
        this.audioStates = new AudioState[5];
        this.audioStates[0] = new ConnectionStopped();
        this.audioStates[1] = new WaitForConnectionStarted();
        this.audioStates[2] = new WaitForConnectionFadedIn();
        this.audioStates[3] = new ConnectionFadedIn();
        this.audioStates[4] = new WaitForConnectionStopped();
        this.currentState = 0;
        this.naviInUseByTone = false;
        AudioState.initilize(this);
    }
    
    public static AudioStateMachine getInstance() {
        if (AudioStateMachine.instance == null) {
            AudioStateMachine.instance = new AudioStateMachine();
        }
        return AudioStateMachine.instance;
    }
    
    public void setAudioManagement(final DSIAudioManagement audioManagement) {
        AudioState.audioManagement = audioManagement;
    }
    
    public long getLastAnnouncementTimestamp() {
        return this.lastAnnouncementTimestamp;
    }
    
    public void goTo(final int currentState) {
        this.logChannel.log(10000000, 263988, this.audioStates[this.currentState], this.audioStates[currentState]);
        this.currentState = currentState;
    }
    
    public void updateAfaRequestAudio(final boolean b) {
        if (!this.naviInUseByTone) {
            if (b) {
                this.lastAnnouncementTimestamp = System.currentTimeMillis();
            }
            synchronized (this) {
                this.audioStates[this.currentState].updateAfaRequestAudio(b);
            }
        } else {
            this.logChannel.log(10000000, 263989);
        }
    }
    
    public void fadedIn(final int n) {
        synchronized (this) {
            this.audioStates[this.currentState].fadedIn(n);
        }
    }
    
    public void pauseConnection(final int n) {
        synchronized (this) {
            this.audioStates[this.currentState].pauseConnection(n);
        }
    }
    
    public void startConnection(final int n) {
        synchronized (this) {
            this.audioStates[this.currentState].startConnection(n);
        }
    }
    
    public void stopConnection(final int n) {
        synchronized (this) {
            this.audioStates[this.currentState].stopConnection(n);
        }
    }
    
    public void errorConnection(final int n, final int n2) {
        synchronized (this) {
            this.audioStates[this.currentState].errorConnection(n, n2);
        }
    }
    
    public void responseActiveConnection(final int n, final int n2) {
    }
    
    public void responseActiveEntertainmentConnection(final int n, final int n2) {
    }
    
    public void updateAMAvailable(final boolean b, final int n) {
    }
    
    public void asyncException(final int n, final String s, final int n2) {
        this.logChannel.log(10000, 263990, s, n, n2);
        AudioState.initilize(this);
    }
    
    public void activeVolumeSetting(final int n) {
    }
    
    public void naviInUse(final boolean naviInUseByTone) {
        this.naviInUseByTone = naviInUseByTone;
    }
    
    public void setRangeLimits(final int n, final int n2, final int n3) {
    }
    
    public void setRangeValue(final int n, final int n2) {
    }
}
