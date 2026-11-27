// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.media.app;

import org.dsi.ifc.audiomanagement.DSIAudioManagementListener;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import de.audi.atip.interapp.HMIAudioManagementListener;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.audiomanagement.DSIAudioManagement;
import de.audi.tghu.media.app.ATIPServices;
import de.audi.tghu.media.app.Logger;
import de.audi.tghu.media.app.MediaContent;
import de.audi.tghu.media.app.MediaPlayer;
import de.audi.tghu.media.app.MediaSource;
import de.audi.tghu.jdsi.JDSIManager;

public class AudioManager
{
    private static final int VOLUMELOCK_UNDEF = -1;
    private static final int VOLUMELOCK_RELEASED = 0;
    private static final int VOLUMELOCK_REQUESTED = 1;
    private MediaPlayer mediaPlayer;
    private Logger logger;
    private DSIAudioManagement audioMgrDSI;
    private boolean audioMgrReady;
    private ConnectionState[] connStateList;
    private AudioManagementListener amListener;
    private boolean hasAudioFocus;
    private boolean standbyMuted;
    private boolean muted;
    private int activeTAConnection;
    private int volumelockState;
    private boolean validPlayPosition;
    private boolean validPlaybackstate;
    
    AudioManager() {
        this.audioMgrReady = false;
        this.connStateList = new ConnectionState[12];
        this.amListener = new AudioManagementListener();
        this.hasAudioFocus = false;
        this.standbyMuted = false;
        this.muted = false;
        this.activeTAConnection = 0;
        this.volumelockState = -1;
        this.validPlayPosition = false;
        this.validPlaybackstate = false;
    }
    
    public AudioManager(final MediaPlayer mediaPlayer) {
        this();
        this.mediaPlayer = mediaPlayer;
        this.logger = mediaPlayer.logger;
        this.mediaPlayer.serviceMgr.registerDSIListener(DSIAudioManagementListener.class.getName(), 0, this.amListener);
        this.mediaPlayer.serviceMgr.registerHMIAudioManagementListener(this.amListener);
        ATIPServices.getJDSIAdmin().startDSIService(DSIAudioManagement.class.getName(), 0);
    }
    
    public void setAudioFocus(final boolean hasAudioFocus) {
        final MediaContent activeContent = this.mediaPlayer.contentMgr.getActiveContent();
        this.hasAudioFocus = hasAudioFocus;
        this.volumelockState = -1;
        if (hasAudioFocus) {
            this.logger.audio.log(10000000, 131276, hasAudioFocus, activeContent.getContentName());
            activeContent.updateVolumelock();
        }
    }
    
    public boolean hasAudioFocus() {
        return this.hasAudioFocus;
    }
    
    boolean registerAudioManager(final DSIAudioManagement audioMgrDSI) {
        this.audioMgrDSI = audioMgrDSI;
        this.logger.audio.log(10000000, 131278);
        if (this.hasAudioFocus) {
            final MediaSource activeSource = this.mediaPlayer.sourceCtrl.getActiveSource();
            if (activeSource != null) {
                activeSource.establishAudio();
            }
        }
        return true;
    }
    
    void deregisterAudioManager(final DSIAudioManagement dsiAudioManagement) {
        if (this.audioMgrDSI != dsiAudioManagement) {
            return;
        }
        this.audioMgrDSI = null;
        this.audioMgrReady = false;
        this.logger.audio.log(10000000, 131279);
    }
    
    public void registerConnection(final int n, final int n2) {
        synchronized (this.connStateList) {
            ConnectionState connectionState = this.connStateList[n];
            if (connectionState == null) {
                connectionState = new ConnectionState(n, n2);
                this.connStateList[n] = connectionState;
            }
            else if (connectionState.getConnection() != n2) {
                this.logger.audio.log(1000000, 131280, n2, n);
                connectionState = new ConnectionState(n, n2);
                this.connStateList[n] = connectionState;
            }
            this.logger.audio.log(1000000, 131281, n2, n);
        }
    }
    
    public void establishAudio(final int n, final int value) {
        if (!this.initialised()) {
            this.logger.audio.log(1000000, 131282, n, value);
            return;
        }
        if (!this.hasAudioFocus) {
            this.logger.audio.log(1000000, 131283, n, value);
            return;
        }
        final int activeSourceType = this.mediaPlayer.sourceCtrl.getActiveSourceType();
        if (n != activeSourceType) {
            this.logger.audio.log(1000000, 131284, n, value, activeSourceType);
            return;
        }
        synchronized (this.connStateList) {
            ConnectionState connectionState = this.connStateList[n];
            if (connectionState == null) {
                this.logger.audio.log(100000, 131285, n, value);
                connectionState = new ConnectionState(n, value);
                this.connStateList[n] = connectionState;
            }
            else if (connectionState.getConnection() != value) {
                this.logger.audio.log(1000000, 131286, n, value);
                connectionState = new ConnectionState(n, value);
                this.connStateList[n] = connectionState;
            }
            try {
                this.logger.audio.log(1000000, 131287, n, value);
                this.audioMgrDSI.requestConnection(value);
                ATIPServices.getSystemApp().getModelBank().activeEntertainmentConnectionChoice.setValue(value);
            }
            catch (final Exception ex) {
                this.logger.audio.log(10000, 131288, n, value, ex);
            }
        }
    }
    
    public void fadeIn(final int n, final int n2) {
        if (!this.initialised()) {
            this.logger.audio.log(1000000, 131289, n, n2);
            return;
        }
        synchronized (this.connStateList) {
            ConnectionState connectionState = this.connStateList[n];
            if (connectionState == null) {
                this.logger.audio.log(100000, 131290, n, n2);
                connectionState = new ConnectionState(n, n2);
                this.connStateList[n] = connectionState;
            }
            else if (connectionState.getConnection() != n2) {
                this.logger.audio.log(1000000, 131291, n, n2);
                connectionState = new ConnectionState(n, n2);
                this.connStateList[n] = connectionState;
            }
            try {
                this.logger.audio.log(1000000, 131292, n, n2);
                this.audioMgrDSI.fadeToConnection(n2);
            }
            catch (final Exception ex) {
                this.logger.audio.log(10000, 131293, n, n2, ex);
            }
        }
    }
    
    public void releaseAudio(final int n, final int n2) {
        this.logger.audio.log(1000000, 131294);
        if (!this.initialised()) {
            return;
        }
        synchronized (this.connStateList) {
            try {
                this.logger.audio.log(10000000, 131295, n, n2);
                this.audioMgrDSI.releaseConnection(n2);
            }
            catch (final DSINonFatalException ex) {
                this.logger.audio.log(10000, 131296, ex);
            }
            catch (final DSIFatalException ex2) {
                this.logger.audio.log(10000, 131297, ex2);
            }
        }
    }
    
    public void releaseAudio(final int n) {
        this.logger.audio.log(1000000, 131298, n);
        if (!this.initialised()) {
            return;
        }
        synchronized (this.connStateList) {
            final ConnectionState connectionState = this.connStateList[n];
            if (connectionState != null && connectionState.isEstablished()) {
                this.releaseAudio(connectionState.getSource(), connectionState.getConnection());
            }
        }
    }
    
    public void releaseAudio() {
        this.logger.audio.log(1000000, 131299);
        if (!this.initialised()) {
            return;
        }
        synchronized (this.connStateList) {
            for (int length = this.connStateList.length, i = 0; i < length; ++i) {
                final ConnectionState connectionState = this.connStateList[i];
                if (connectionState != null && connectionState.isEstablished()) {
                    this.releaseAudio(connectionState.getSource(), connectionState.getConnection());
                }
            }
        }
    }
    
    public void releaseTA() {
        if (this.activeTAConnection != 0) {
            this.logger.audio.log(1000000, 131300, this.activeTAConnection);
            if (!this.initialised()) {
                return;
            }
            try {
                this.logger.audio.log(10000000, 131301, this.activeTAConnection);
                this.audioMgrDSI.releaseConnection(this.activeTAConnection);
            }
            catch (final DSINonFatalException ex) {
                this.logger.audio.log(10000, 131296, ex);
            }
            catch (final DSIFatalException ex2) {
                this.logger.audio.log(10000, 131297, ex2);
            }
        }
    }
    
    public void mute() {
        this.logger.audio.log(1000000, 131302, 8L);
        if (!this.initialised()) {
            return;
        }
        if (!this.hasAudioFocus) {
            this.logger.audio.log(10000000, 131303);
            return;
        }
        try {
            this.logger.audio.log(10000000, 131304, 8L);
            this.audioMgrDSI.requestConnection(8);
        }
        catch (final Exception ex) {
            this.logger.audio.log(10000, 131305, ex);
        }
    }
    
    public void demute() {
        this.logger.audio.log(1000000, 131306, 8L);
        if (!this.initialised()) {
            return;
        }
        if (!this.hasAudioFocus) {
            this.logger.audio.log(10000000, 131307);
            return;
        }
        try {
            this.logger.audio.log(10000000, 131308, 8L);
            this.audioMgrDSI.releaseConnection(8);
        }
        catch (final Exception ex) {
            this.logger.audio.log(10000, 131309, ex);
        }
    }
    
    public boolean isStandbyMuted() {
        return this.standbyMuted;
    }
    
    public boolean isMuted() {
        return this.muted;
    }
    
    public void updateVolumelockPlayState(int n, int n2) {
        boolean bl;
        if (!this.initialised()) {
            return;
        }
        switch (n) {
            case 3: 
            case 5: 
            case 8: 
            case 9: 
            case 10: {
                bl = n2 == 1;
                break;
            }
            default: {
                bl = false;
            }
        }
        if (this.validPlaybackstate != bl) {
            this.logger.audio.log(10000000, "AudioManager.updateVolumelockPlayState(%2, %3) --> validPlaybackstate = %1", (Object)String.valueOf(bl), (long)n, (long)n2);
        }
        this.validPlaybackstate = bl;
        if (!bl) {
            this.validPlayPosition = false;
        }
        this.updateVolumelock();
    }
    
    public void updateVolumelockTimePos(final int n, final int n2) {
        if (!this.initialised()) {
            return;
        }
        final boolean validPlayPosition = n >= 0 && n2 == 1;
        if (this.validPlayPosition != validPlayPosition) {
            this.logger.audio.log(10000000, "AudioManager.updateVolumelockTimePos(%2, %3) --> validPlayPosition = %1", String.valueOf(validPlayPosition), n, n2);
        }
        this.validPlayPosition = validPlayPosition;
        this.updateVolumelock();
    }
    
    private void updateVolumelock() {
        if (!this.initialised()) {
            return;
        }
        switch (this.mediaPlayer.contentMgr.getActiveContentType()) {
            case -1:
            case 5:
            case 6:
            case 7: {
                this.logger.audio.log(10000000, 131311);
                return;
            }
            default: {
                if (this.validPlaybackstate && this.validPlayPosition) {
                    if (this.volumelockState != 0) {
                        this.logger.audio.log(10000000, 131312);
                        this.releaseVolumelock();
                    }
                }
                else if (this.volumelockState != 1) {
                    this.logger.audio.log(10000000, 131313);
                    this.requestVolumelock();
                }
            }
        }
    }
    
    public void requestVolumelock() {
        if (!this.initialised()) {
            return;
        }
        final String contentName = this.mediaPlayer.contentMgr.getActiveContent().getContentName();
        if (!this.hasAudioFocus) {
            this.logger.audio.log(1000000, 131314, contentName);
            return;
        }
        if (this.volumelockState == 1) {
            this.logger.audio.log(10000000, 131315, contentName);
            return;
        }
        try {
            this.logger.audio.log(10000000, 131316, contentName);
            this.audioMgrDSI.requestConnection(5);
            this.volumelockState = 1;
        }
        catch (final Exception ex) {
            this.logger.audio.log(10000, 131317, contentName, ex);
        }
    }
    
    public void releaseVolumelock() {
        if (!this.initialised()) {
            return;
        }
        final String contentName = this.mediaPlayer.contentMgr.getActiveContent().getContentName();
        if (!this.hasAudioFocus) {
            this.logger.audio.log(1000000, 131318, contentName);
            return;
        }
        if (this.volumelockState == 0) {
            this.logger.audio.log(10000000, 131319, contentName);
            return;
        }
        try {
            this.logger.audio.log(10000000, 131320, contentName);
            this.audioMgrDSI.releaseConnection(5);
            this.volumelockState = 0;
        }
        catch (final Exception ex) {
            this.logger.audio.log(10000, 131321, contentName, ex);
        }
    }
    
    private void acknowledgeStopAudio(final int n) {
        try {
            this.logger.audio.log(10000000, 131322, n);
            this.audioMgrDSI.stopAudioDone(n);
        }
        catch (final DSINonFatalException ex) {
            this.logger.audio.log(10000, 131323, ex);
        }
        catch (final DSIFatalException ex2) {
            this.logger.audio.log(10000, 131324, ex2);
        }
    }
    
    public boolean isAudioEstablished(int i) {
        boolean zIsEstablished = false;
        if (i == -1) {
            synchronized (this.connStateList) {
                for (int i2 = 0; i2 < this.connStateList.length; i2++) {
                    ConnectionState connectionState = this.connStateList[i2];
                    if (connectionState != null && connectionState.isEstablished()) {
                        zIsEstablished = true;
                        break;
                    }
                }
            }
        } else {
            ConnectionState connectionState2 = this.connStateList[i];
            if (connectionState2 != null) {
                zIsEstablished = connectionState2.isEstablished();
            }
        }
        return zIsEstablished;
    }
    
    public boolean isAudioSuspended(int i) {
        boolean zIsSuspended = false;
        if (i == -1) {
            synchronized (this.connStateList) {
                for (int i2 = 0; i2 < this.connStateList.length; i2++) {
                    ConnectionState connectionState = this.connStateList[i2];
                    if (connectionState != null && connectionState.isSuspended()) {
                        zIsSuspended = true;
                        break;
                    }
                }
            }
        } else {
            ConnectionState connectionState2 = this.connStateList[i];
            if (connectionState2 != null) {
                zIsSuspended = connectionState2.isSuspended();
            }
        }
        return zIsSuspended;
    }
    
    public boolean isAudioAudible(int i) {
        boolean zIsAudible = false;
        if (i == -1) {
            synchronized (this.connStateList) {
                for (int i2 = 0; i2 < this.connStateList.length; i2++) {
                    ConnectionState connectionState = this.connStateList[i2];
                    if (connectionState != null && connectionState.isAudible()) {
                        zIsAudible = true;
                        break;
                    }
                }
            }
        } else {
            ConnectionState connectionState2 = this.connStateList[i];
            if (connectionState2 != null) {
                zIsAudible = connectionState2.isAudible();
            }
        }
        return zIsAudible;
    }
    
    boolean initialised() {
        if (this.audioMgrDSI == null) {
            this.logger.audio.log(100000, 131325);
            return false;
        }
        if (!this.audioMgrReady) {
            this.logger.audio.log(100000, "Audio Manager unavailable");
            return false;
        }
        return true;
    }
    
    private class AudioManagementListener implements DSIAudioManagementListener, HMIAudioManagementListener
    {
        public void updateAMAvailable(final boolean b) {
            AudioManager.this.logger.audio.log(1000000, 131326, b);
            AudioManager.this.audioMgrReady = b;
            if (AudioManager.this.audioMgrReady && AudioManager.this.hasAudioFocus) {
                final MediaSource activeSource = AudioManager.this.mediaPlayer.sourceCtrl.getActiveSource();
                if (activeSource != null && activeSource.isReadyForAudio()) {
                    activeSource.establishAudio();
                }
            }
        }
        
        public void updateAMAvailable(final boolean b, final int n) {
        }
        
        public void startConnection(final int n) {
            switch (n) {
                case 0: {
                    AudioManager.this.logger.audio.log(1000000, 131327, n);
                    return;
                }
                case 3: {
                    AudioManager.this.standbyMuted = true;
                    return;
                }
                case 8: {
                    AudioManager.this.muted = true;
                    return;
                }
                case 5: {
                    AudioManager.this.logger.audio.log(1000000, 131328);
                    return;
                }
                case 31:
                case 32:
                case 33:
                case 34: {
                    AudioManager.this.activeTAConnection = n;
                    return;
                }
                default: {
                    synchronized (AudioManager.this.connStateList) {
                        for (int i = 0; i < AudioManager.this.connStateList.length; ++i) {
                            final ConnectionState connectionState = AudioManager.this.connStateList[i];
                            if (connectionState != null && connectionState.getConnection() == n) {
                                final int source = connectionState.getSource();
                                AudioManager.this.logger.audio.log(10000000, 131329, n, source);
                                connectionState.start();
                                if (AudioManager.this.mediaPlayer.sourceCtrl.getActiveSourceType() == source) {
                                    if (AudioManager.this.mediaPlayer.sourceCtrl.getActiveSource().isReadyToFadeIn()) {
                                        try {
                                            AudioManager.this.logger.audio.log(10000000, 131330, source, n);
                                            AudioManager.this.audioMgrDSI.fadeToConnection(n);
                                        }
                                        catch (final DSINonFatalException ex) {
                                            AudioManager.this.logger.audio.log(10000, 131331, ex);
                                        }
                                        catch (final DSIFatalException ex2) {
                                            AudioManager.this.logger.audio.log(10000, 131332, ex2);
                                        }
                                    }
                                    else if (!AudioManager.this.mediaPlayer.sourceCtrl.getActiveSource().isReadyForAudio()) {
                                        AudioManager.this.releaseAudio(source, n);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        
        public void pauseConnection(final int n) {
            switch (n) {
                case 0: {
                    AudioManager.this.logger.audio.log(1000000, 131333, n);
                    return;
                }
                default: {
                    synchronized (AudioManager.this.connStateList) {
                        int n2 = 0;
                        for (int i = 0; i < AudioManager.this.connStateList.length; ++i) {
                            final ConnectionState connectionState = AudioManager.this.connStateList[i];
                            if (connectionState != null && connectionState.getConnection() == n) {
                                final int source = connectionState.getSource();
                                AudioManager.this.logger.audio.log(10000000, 131334, n, source);
                                connectionState.pause();
                                if (n2 == 0) {
                                    AudioManager.this.acknowledgeStopAudio(n);
                                    n2 = 1;
                                }
                                if (AudioManager.this.mediaPlayer.sourceCtrl.getActiveSourceType() == source) {
                                    if (!AudioManager.this.mediaPlayer.isOn() && AudioManager.this.mediaPlayer.sourceCtrl.getActiveSource().isReadyToFadeIn()) {
                                        AudioManager.this.logger.benchmark.log(100000, "[Startup] send audio-ready event for media (audio suspended)");
                                        ATIPServices.audioReady();
                                    }
                                    if (!AudioManager.this.mediaPlayer.sourceCtrl.getActiveSource().isReadyForAudio()) {
                                        AudioManager.this.releaseAudio(source, n);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        
        public void stopConnection(final int n) {
            switch (n) {
                case 0: {
                    AudioManager.this.logger.audio.log(1000000, 131335, n);
                    return;
                }
                case 3: {
                    AudioManager.this.standbyMuted = false;
                    return;
                }
                case 8: {
                    AudioManager.this.muted = false;
                    return;
                }
                case 5: {
                    AudioManager.this.logger.audio.log(1000000, 131336);
                    return;
                }
                case 31:
                case 32:
                case 33:
                case 34: {
                    AudioManager.this.activeTAConnection = 0;
                    return;
                }
                default: {
                    synchronized (AudioManager.this.connStateList) {
                        int n2 = 0;
                        for (int i = 0; i < AudioManager.this.connStateList.length; ++i) {
                            final ConnectionState connectionState = AudioManager.this.connStateList[i];
                            if (connectionState != null && connectionState.getConnection() == n) {
                                final int source131337 = connectionState.getSource();
                                AudioManager.this.logger.audio.log(10000000, 131337, n, source131337);
                                connectionState.stop();
                                if (n2 == 0) {
                                    AudioManager.this.acknowledgeStopAudio(n);
                                    n2 = 1;
                                }
                            }
                        }
                    }
                }
            }
        }
        
        public void errorConnection(final int n, final int n2) {
            switch (n) {
                case 0: {
                    AudioManager.this.logger.audio.log(1000000, 131338, n);
                    return;
                }
                case 3: {
                    AudioManager.this.standbyMuted = false;
                    return;
                }
                case 8: {
                    AudioManager.this.muted = false;
                    return;
                }
                case 5: {
                    AudioManager.this.logger.audio.log(1000000, "received volume-lock error (e%1) (reset volumelock state)", n2);
                    AudioManager.this.volumelockState = -1;
                    return;
                }
                case 31:
                case 32:
                case 33:
                case 34: {
                    AudioManager.this.activeTAConnection = 0;
                    return;
                }
                default: {
                    synchronized (AudioManager.this.connStateList) {
                        int n3 = 0;
                        for (int i = 0; i < AudioManager.this.connStateList.length; ++i) {
                            final ConnectionState connectionState = AudioManager.this.connStateList[i];
                            if (connectionState != null && connectionState.getConnection() == n) {
                                final int source = connectionState.getSource();
                                AudioManager.this.logger.audio.log(10000000, 131340, n, n2, source);
                                connectionState.stop();
                                if (n3 == 0) {
                                    AudioManager.this.acknowledgeStopAudio(n);
                                    n3 = 1;
                                }
                                if (n2 == 2 && AudioManager.this.mediaPlayer.sourceCtrl.getActiveSourceType() == source) {
                                    MediaSource mediaSource;
                                    (mediaSource = AudioManager.this.mediaPlayer.sourceCtrl.getSource(source)).establishAudio();
                                }
                            }
                        }
                    }
                }
            }
        }
        
        public void fadedIn(final int n) {
            if (n == 0) {
                AudioManager.this.logger.audio.log(1000000, 131341, n);
                return;
            }
            if (n == 5) {
                AudioManager.this.logger.audio.log(1000000, 131328);
                return;
            }
            boolean b = false;
            synchronized (AudioManager.this.connStateList) {
                for (int i = 0; i < AudioManager.this.connStateList.length; ++i) {
                    final ConnectionState connectionState = AudioManager.this.connStateList[i];
                    if (connectionState != null && connectionState.getConnection() == n) {
                        final int source131342 = connectionState.getSource();
                        AudioManager.this.logger.audio.log(10000000, 131342, n, source131342);
                        connectionState.fadedIn();
                        b = true;
                    }
                }
            }
            if (b) {
                AudioManager.this.logger.benchmark.log(100000, "[Startup] send audio-ready event for media");
                ATIPServices.audioReady();
            }
        }
        
        public void responseActiveConnection(final int n, final int n2) {
        }
        
        public void responseActiveEntertainmentConnection(final int n, final int n2) {
        }
        
        public void asyncException(final int n, final String s, final int n2) {
        }
    }
    
    private class ConnectionState
    {
        private int source;
        private int connection;
        private boolean established;
        private boolean suspended;
        private boolean audible;
        
        public ConnectionState(final int source, final int connection) {
            this.source = -1;
            this.connection = -1;
            this.established = false;
            this.suspended = false;
            this.audible = false;
            this.source = source;
            this.connection = connection;
        }
        
        public int getSource() {
            return this.source;
        }
        
        public int getConnection() {
            return this.connection;
        }
        
        public boolean isEstablished() {
            return this.established;
        }
        
        public boolean isSuspended() {
            return this.suspended;
        }
        
        public boolean isAudible() {
            return this.audible;
        }
        
        public void start() {
            final boolean suspended = this.suspended;
            this.established = true;
            this.suspended = false;
            this.audible = false;
            if (suspended) {
                AudioManager.this.logger.audio.log(1000000, 131343, this.source);
                final MediaContent activeContent = AudioManager.this.mediaPlayer.contentMgr.getActiveContent();
                if (activeContent != null) {
                    activeContent.audioResumed(this.source);
                }
            }
            else {
                AudioManager.this.logger.audio.log(1000000, 131344, this.source);
                final MediaContent activeContent2 = AudioManager.this.mediaPlayer.contentMgr.getActiveContent();
                if (activeContent2 != null) {
                    activeContent2.audioEstablished(this.source);
                }
            }
        }
        
        public void pause() {
            this.established = true;
            this.suspended = true;
            this.audible = false;
            AudioManager.this.logger.audio.log(1000000, 131345, this.source);
            final MediaContent activeContent = AudioManager.this.mediaPlayer.contentMgr.getActiveContent();
            if (activeContent != null) {
                activeContent.audioSuspended(this.source);
            }
        }
        
        public void stop() {
            this.established = false;
            this.suspended = false;
            this.audible = false;
            AudioManager.this.logger.audio.log(1000000, 131346, this.source);
            final MediaContent activeContent = AudioManager.this.mediaPlayer.contentMgr.getActiveContent();
            if (activeContent != null) {
                activeContent.audioReleased(this.source);
            }
        }
        
        public void fadedIn() {
            this.established = true;
            this.suspended = false;
            this.audible = true;
            AudioManager.this.logger.audio.log(1000000, 131347, this.source);
            final MediaContent activeContent = AudioManager.this.mediaPlayer.contentMgr.getActiveContent();
            if (activeContent != null) {
                activeContent.audioAudible(this.source);
            }
        }
        
        public String toString() {
            return "[MS-" + this.source + " ConnState] " + (this.established ? "established, " : "not established, ") + (this.suspended ? "suspended, " : "not suspended, ") + (this.audible ? "audible" : "not audible");
        }
    }
}
