/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.content;

import de.audi.atip.log.LogChannel;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.media.app.AudioManager;
import de.audi.tghu.media.app.Logger;
import de.audi.tghu.media.app.MediaContent;
import de.audi.tghu.media.app.MediaModelBank;
import de.audi.tghu.media.app.MediaPlayer;
import de.audi.tghu.media.app.MediaSource;
import de.audi.tghu.media.app.MediaStorage;
import de.audi.tghu.media.app.SourceController;
import de.audi.tghu.media.app.VMOptions;
import java.io.PrintStream;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.media.AudioStream;
import org.dsi.ifc.media.Capabilities;
import org.dsi.ifc.media.DSIMedia;
import org.dsi.ifc.media.DSIMediaListener;
import org.dsi.ifc.media.DeviceInfo;
import org.dsi.ifc.media.EntryInfo;
import org.dsi.ifc.media.ListEntry;
import org.dsi.ifc.media.MediaInfo;
import org.dsi.ifc.media.PlaybackMode;
import org.dsi.ifc.base.DSIListener;

public abstract class AbstractMultiMediaContent
implements MediaContent {
    protected static final boolean AUDIO_INDEPENDENT = System.getProperty("media.workaround.audioindependent", "false").equalsIgnoreCase("true");
    private static final int SEEK_MODE_NORMAL = 0;
    private static final int SEEK_MODE_SLOWMO = 1;
    private static final int MAX_AUTO_PLAY_RETRIES = 5;
    public static final int REPEAT_SCOPE_UNDEFINED = -1;
    public static final int REPEAT_SCOPE_DEVICE = 0;
    public static final int REPEAT_SCOPE_MEDIA = 1;
    public static final int REPEAT_SCOPE_SUBFOLDER = 2;
    public static final int REPEAT_SCOPE_FOLDER = 3;
    public static final int REPEAT_SCOPE_TRACK = 4;
    public static final int SCAN_PLAY_TIME = 10;
    public static final long SEEK_INC_SPEED_TIME = 4000L;
    protected static final long HK_SEEK_LP_TIME = 500L;
    public static final long ENTRY_ID_INVALID = 0L;
    public static final long LS_SIZE_MASK = 0xFFFFFFFL;
    public static final long LS_FLAG_MASK = -268435456L;
    public static final long LS_FLAG_FIRSTPASS_UPDATE = Integer.MIN_VALUE;
    public static final long LS_FLAG_METADATA_UPDATE = 0x40000000L;
    public static final long LS_FLAG_ENTRY_ID_ANCHORS_UNSUPPORTED = 0x20000000L;
    protected final int CONTENT_TYPE;
    public final String CONTENT_NAME;
    private final boolean seekSpeedFixed;
    protected MediaModelBank modelBank;
    public final Logger logger;
    protected AudioManager audioMgr;
    protected MediaStorage storage;
    protected DSIMediaListener sourceListener;
    protected int source = -1;
    protected MediaSource mediaSrc = null;
    protected DSIMedia sourceDSI;
    protected boolean visible = false;
    protected boolean combiVisible = false;
    protected boolean controlsEnabled = false;
    protected PlaybackMode[] playbackModes = new PlaybackMode[0];
    private int autoPlayRetries = 0;
    private long autoPlayRetryTimestamp = -1L;
    protected static boolean readyToPlay = false;
    protected boolean playing = false;
    protected boolean scanning = false;
    private Timer scanTimer;
    private Timer seekTimer;
    private TimerEventListener timerListener = new TimerEventListener();
    protected boolean mixing = false;
    private int seekDirection = 1;
    private int seekSpeed = 1;
    private int seekMode = 0;
    private int currentPlaybackState = 0;
    protected long currentTrackID = 0L;
    protected int currentTrackNo = -1;
    protected int currentPlayTime = 0;
    public final MediaPlayer mediaPlayer;

    public AbstractMultiMediaContent(MediaPlayer mediaPlayer, int n, String string) {
        this(mediaPlayer, n, string, false);
    }

    public AbstractMultiMediaContent(MediaPlayer mediaPlayer, int n, String string, boolean bl) {
        this.CONTENT_TYPE = n;
        this.CONTENT_NAME = string;
        this.seekSpeedFixed = bl;
        this.mediaPlayer = mediaPlayer;
        this.modelBank = mediaPlayer.getModelBank();
        this.logger = mediaPlayer.getLogger();
        this.audioMgr = mediaPlayer.getAudioManager();
        this.storage = mediaPlayer.getStorage();
    }

    public int getContentType() {
        return this.CONTENT_TYPE;
    }

    public String getContentName() {
        return this.CONTENT_NAME;
    }

    public Logger getLogger() {
        return this.logger;
    }

    public MediaModelBank getModelBank() {
        return this.modelBank;
    }

    public MediaStorage getStorage() {
        return this.storage;
    }

    public void activateAudio(MediaSource mediaSource) {
        this.logger.main.log(1000000, 131589, (Object)this.CONTENT_NAME);
        this.activate(mediaSource);
    }

    public void activate(MediaSource mediaSource) {
        this.logger.main.log(1000000, 131590, (Object)this.CONTENT_NAME);
        if (this.source != mediaSource.getSource()) {
            this.source = mediaSource.getSource();
            this.mediaSrc = mediaSource;
            this.sourceDSI = (DSIMedia)mediaSource.getSourceDSI();
            this.autoPlayRetries = 0;
            this.autoPlayRetryTimestamp = -1L;
            mediaSource.setSourceListener(this.sourceListener);
        }
        this.modelBank.mixChoice.setValue(this.mixing ? 1 : 0);
        this.modelBank.controlsEnabledChoice.setValue(this.controlsEnabled ? 1 : 0);
    }

    public void deactivate() {
        this.logger.main.log(1000000, 131591, (Object)this.CONTENT_NAME);
        this.modelBank.fullscreenEnabledChoice.setValue(0);
        this.disableControls();
        this.source = -1;
        this.sourceDSI = null;
    }

    public void setHMIVisible(int n, boolean bl) {
        switch (n) {
            case 0: {
                this.visible = bl;
                break;
            }
            case 1: {
                this.combiVisible = bl;
            }
        }
    }

    public void updateVolumelock() {
        if (this.getContentType() == 7) {
            this.logger.audio.log(10000000, 131592, (Object)this.CONTENT_NAME);
            this.mediaPlayer.getAudioManager().releaseVolumelock();
        } else {
            this.logger.audio.log(10000000, 131593, (Object)this.CONTENT_NAME);
            this.mediaPlayer.getAudioManager().requestVolumelock();
        }
    }

    public boolean isHMIVisible(int n) {
        switch (n) {
            case 0: {
                return this.visible;
            }
            case 1: {
                return this.combiVisible;
            }
        }
        return false;
    }

    public void joinListCursors(int n) {
    }

    public void languageChanged(int n, String string) {
    }

    public void enableControls() {
        this.logger.main.log(1000000, 131594, (Object)this.CONTENT_NAME);
        if (!this.isActive()) {
            this.logger.main.log(1000000, 131595, (Object)this.CONTENT_NAME);
            return;
        }
        if (this.mediaSrc.isEmpty()) {
            this.logger.main.log(1000000, 131596, (Object)this.CONTENT_NAME);
            return;
        }
        if (!this.controlsEnabled) {
            this.controlsEnabled = true;
            this.modelBank.controlsEnabledChoice.setValue(1);
            if (this.audioMgr.isAudioAudible(this.source) && !this.playing) {
                this.play();
            }
        }
    }

    public void disableControls() {
        this.logger.main.log(1000000, 131597, (Object)this.CONTENT_NAME);
        this.controlsEnabled = false;
        this.modelBank.controlsEnabledChoice.setValue(0);
    }

    public boolean isActive() {
        if (this.sourceDSI == null) {
            return false;
        }
        return true;
    }

    protected boolean controlsEnabled() {
        if (!this.controlsEnabled) {
            this.logger.main.log(1000000, 131598, (Object)this.CONTENT_NAME);
        }
        return this.controlsEnabled;
    }

    protected boolean isReadyToPlay() {
        return readyToPlay;
    }

    public static boolean ready() {
        return readyToPlay;
    }

    protected boolean isAutoPlay() {
        return true;
    }

    public void play() {
        this.logger.main.log(1000000, 131599, (Object)this.CONTENT_NAME);
        if (!this.isActive()) {
            this.logger.main.log(10000000, 131600, (Object)this.CONTENT_NAME);
            return;
        }
        if (!this.controlsEnabled()) {
            return;
        }
        if (!this.isReadyToPlay()) {
            this.logger.main.log(1000000, 131601, (Object)this.CONTENT_NAME);
            return;
        }
        this.stopSeeking();
        if (!(this.audioMgr.isAudioEstablished(this.source) && !this.audioMgr.isAudioSuspended(this.source) || AUDIO_INDEPENDENT || SourceController.playsAhead(this.source))) {
            this.logger.main.log(10000000, 131602, (Object)this.CONTENT_NAME);
            return;
        }
        try {
            this.logger.dsi.log(10000000, 131603, (Object)this.CONTENT_NAME);
            this.sourceDSI.resume();
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logger.dsi.log(10000, 131604, (Object)this.CONTENT_NAME, (Throwable)dSINonFatalException);
        }
        catch (DSIFatalException dSIFatalException) {
            this.logger.dsi.log(10000, 131605, (Object)this.CONTENT_NAME, (Throwable)dSIFatalException);
        }
    }

    public void pause() {
        this.logger.main.log(1000000, 131606, (Object)this.CONTENT_NAME);
        if (!this.isActive()) {
            this.logger.main.log(10000000, 131600, (Object)this.CONTENT_NAME);
            return;
        }
        if (!this.controlsEnabled()) {
            return;
        }
        this.stopSeeking();
        try {
            this.logger.dsi.log(10000000, 131607, (Object)this.CONTENT_NAME);
            this.sourceDSI.pause();
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logger.dsi.log(10000, 131608, (Object)this.CONTENT_NAME, (Throwable)dSINonFatalException);
        }
        catch (DSIFatalException dSIFatalException) {
            this.logger.dsi.log(10000, 131609, (Object)this.CONTENT_NAME, (Throwable)dSIFatalException);
        }
    }

    public void stop() {
        this.logger.main.log(1000000, 131610, (Object)this.CONTENT_NAME);
        if (!this.isActive()) {
            this.logger.main.log(10000000, 131600, (Object)this.CONTENT_NAME);
            return;
        }
        if (!this.controlsEnabled()) {
            return;
        }
        this.stopSeeking();
        this.stopScan();
        try {
            this.logger.dsi.log(10000000, 131611, (Object)this.CONTENT_NAME);
            this.sourceDSI.stop();
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logger.dsi.log(10000, 131612, (Object)this.CONTENT_NAME, (Throwable)dSINonFatalException);
        }
        catch (DSIFatalException dSIFatalException) {
            this.logger.dsi.log(10000, 131613, (Object)this.CONTENT_NAME, (Throwable)dSIFatalException);
        }
    }

    public abstract boolean hasTrack(int var1);

    public boolean setTrackNo(int n) {
        return false;
    }

    public boolean setTrack(long l) {
        if (!this.isActive()) {
            this.logger.main.log(10000000, 131600, (Object)this.CONTENT_NAME);
            return false;
        }
        if (!this.audioMgr.isAudioEstablished(this.source)) {
            this.logger.main.log(10000000, 131602, (Object)this.CONTENT_NAME);
            return false;
        }
        this.logger.main.log(1000000, 131614, (Object)this.CONTENT_NAME, l);
        if (!this.controlsEnabled()) {
            return false;
        }
        this.stopSeeking();
        try {
            this.logger.dsi.log(10000000, 131615, (Object)this.CONTENT_NAME, l);
            this.sourceDSI.setEntry(l, 0);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logger.dsi.log(10000, 131616, (Object)this.CONTENT_NAME, (Throwable)dSINonFatalException);
            return false;
        }
        catch (DSIFatalException dSIFatalException) {
            this.logger.dsi.log(10000, 131617, (Object)this.CONTENT_NAME, (Throwable)dSIFatalException);
            return false;
        }
        this.audioMgr.releaseTA();
        return true;
    }

    public boolean nextFolder() {
        if (!this.isActive()) {
            this.logger.main.log(10000000, 131600, (Object)this.CONTENT_NAME);
            return false;
        }
        if (!this.audioMgr.isAudioEstablished(this.source)) {
            this.logger.main.log(10000000, 131602, (Object)this.CONTENT_NAME);
            return false;
        }
        this.logger.main.log(1000000, 131618, (Object)this.CONTENT_NAME);
        if (!this.controlsEnabled()) {
            return false;
        }
        this.stopScan();
        this.stopSeeking();
        try {
            this.logger.dsi.log(10000000, 131619, (Object)this.CONTENT_NAME);
            this.sourceDSI.skip(3);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logger.dsi.log(10000, 131620, (Object)this.CONTENT_NAME, (Throwable)dSINonFatalException);
            return false;
        }
        catch (DSIFatalException dSIFatalException) {
            this.logger.dsi.log(10000, 131621, (Object)this.CONTENT_NAME, (Throwable)dSIFatalException);
            return false;
        }
        this.audioMgr.releaseTA();
        return true;
    }

    public boolean prevFolder() {
        if (!this.isActive()) {
            this.logger.main.log(10000000, 131600, (Object)this.CONTENT_NAME);
            return false;
        }
        if (!this.audioMgr.isAudioEstablished(this.source)) {
            this.logger.main.log(10000000, 131602, (Object)this.CONTENT_NAME);
            return false;
        }
        this.logger.main.log(1000000, 131622, (Object)this.CONTENT_NAME);
        if (!this.controlsEnabled()) {
            return false;
        }
        this.stopScan();
        this.stopSeeking();
        try {
            this.logger.dsi.log(10000000, 131623);
            this.sourceDSI.skip(4);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logger.dsi.log(10000, 131624, (Object)this.CONTENT_NAME, (Throwable)dSINonFatalException);
            return false;
        }
        catch (DSIFatalException dSIFatalException) {
            this.logger.dsi.log(10000, 131625, (Object)this.CONTENT_NAME, (Throwable)dSIFatalException);
            return false;
        }
        this.audioMgr.releaseTA();
        return true;
    }

    public boolean nextTrack() {
        if (!this.isActive()) {
            this.logger.main.log(10000000, 131600, (Object)this.CONTENT_NAME);
            return false;
        }
        if (!this.audioMgr.isAudioEstablished(this.source)) {
            this.logger.main.log(10000000, 131602, (Object)this.CONTENT_NAME);
            return false;
        }
        this.logger.main.log(1000000, 131626, (Object)this.CONTENT_NAME);
        if (!this.controlsEnabled()) {
            return false;
        }
        this.stopScan();
        this.stopSeeking();
        try {
            this.logger.dsi.log(10000000, 131627, (Object)this.CONTENT_NAME);
            this.sourceDSI.skip(0);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logger.dsi.log(10000, 131628, (Object)this.CONTENT_NAME, (Throwable)dSINonFatalException);
            return false;
        }
        catch (DSIFatalException dSIFatalException) {
            this.logger.dsi.log(10000, 131629, (Object)this.CONTENT_NAME, (Throwable)dSIFatalException);
            return false;
        }
        this.audioMgr.releaseTA();
        return true;
    }

    public boolean prevTrack() {
        if (!this.isActive()) {
            this.logger.main.log(10000000, 131600, (Object)this.CONTENT_NAME);
            return false;
        }
        if (!this.audioMgr.isAudioEstablished(this.source)) {
            this.logger.main.log(10000000, 131602, (Object)this.CONTENT_NAME);
            return false;
        }
        this.logger.main.log(1000000, 131630, (Object)this.CONTENT_NAME);
        if (!this.controlsEnabled()) {
            return false;
        }
        this.stopScan();
        this.stopSeeking();
        try {
            this.logger.dsi.log(10000000, 131631);
            this.sourceDSI.skip(1);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logger.dsi.log(10000, 131632, (Object)this.CONTENT_NAME, (Throwable)dSINonFatalException);
            return false;
        }
        catch (DSIFatalException dSIFatalException) {
            this.logger.dsi.log(10000, 131633, (Object)this.CONTENT_NAME, (Throwable)dSIFatalException);
            return false;
        }
        this.audioMgr.releaseTA();
        return true;
    }

    public boolean skipFwd() {
        if (!this.isActive()) {
            this.logger.main.log(10000000, 131600, (Object)this.CONTENT_NAME);
            return false;
        }
        if (!this.audioMgr.isAudioEstablished(this.source)) {
            this.logger.main.log(10000000, 131602, (Object)this.CONTENT_NAME);
            return false;
        }
        this.logger.main.log(1000000, 131634, (Object)this.CONTENT_NAME);
        if (!this.controlsEnabled()) {
            return false;
        }
        this.stopScan();
        this.stopSeeking();
        try {
            this.logger.dsi.log(10000000, 131627, (Object)this.CONTENT_NAME);
            this.sourceDSI.skip(0);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logger.dsi.log(10000, 131628, (Throwable)dSINonFatalException);
            return false;
        }
        catch (DSIFatalException dSIFatalException) {
            this.logger.dsi.log(10000, 131629, (Throwable)dSIFatalException);
            return false;
        }
        this.audioMgr.releaseTA();
        return true;
    }

    public boolean skipBwd() {
        if (!this.isActive()) {
            this.logger.main.log(10000000, 131600, (Object)this.CONTENT_NAME);
            return false;
        }
        if (!this.audioMgr.isAudioEstablished(this.source)) {
            this.logger.main.log(10000000, 131602, (Object)this.CONTENT_NAME);
            return false;
        }
        this.logger.main.log(1000000, 131635, (Object)this.CONTENT_NAME);
        if (!this.controlsEnabled()) {
            return false;
        }
        this.stopScan();
        this.stopSeeking();
        if (this.currentPlayTime / 1000 > 10) {
            try {
                this.logger.dsi.log(10000000, 131636, (Object)this.CONTENT_NAME);
                this.sourceDSI.skip(2);
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.logger.dsi.log(10000, 131637, (Object)this.CONTENT_NAME, (Throwable)dSINonFatalException);
                return false;
            }
            catch (DSIFatalException dSIFatalException) {
                this.logger.dsi.log(10000, 131638, (Object)this.CONTENT_NAME, (Throwable)dSIFatalException);
                return false;
            }
        } else {
            try {
                this.logger.dsi.log(10000000, 131631, (Object)this.CONTENT_NAME);
                this.sourceDSI.skip(1);
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.logger.dsi.log(10000, 131632, (Object)this.CONTENT_NAME, (Throwable)dSINonFatalException);
                return false;
            }
            catch (DSIFatalException dSIFatalException) {
                this.logger.dsi.log(10000, 131633, (Object)this.CONTENT_NAME, (Throwable)dSIFatalException);
                return false;
            }
        }
        this.audioMgr.releaseTA();
        return true;
    }

    public boolean nextStillImage() {
        if (!this.isActive()) {
            this.logger.main.log(10000000, 131600, (Object)this.CONTENT_NAME);
            return false;
        }
        if (!this.audioMgr.isAudioEstablished(this.source)) {
            this.logger.main.log(10000000, 131602, (Object)this.CONTENT_NAME);
            return false;
        }
        this.logger.main.log(1000000, 131639, (Object)this.CONTENT_NAME);
        if (!this.controlsEnabled()) {
            return false;
        }
        this.stopScan();
        this.stopSeeking();
        try {
            this.logger.dsi.log(10000000, 131640, (Object)this.CONTENT_NAME);
            this.sourceDSI.requestStillSkip(0);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logger.dsi.log(10000, 131641, (Object)this.CONTENT_NAME, (Throwable)dSINonFatalException);
            return false;
        }
        catch (DSIFatalException dSIFatalException) {
            this.logger.dsi.log(10000, 131642, (Object)this.CONTENT_NAME, (Throwable)dSIFatalException);
            return false;
        }
        this.audioMgr.releaseTA();
        return true;
    }

    public boolean prevStillImage() {
        if (!this.isActive()) {
            this.logger.main.log(10000000, 131600, (Object)this.CONTENT_NAME);
            return false;
        }
        if (!this.audioMgr.isAudioEstablished(this.source)) {
            this.logger.main.log(10000000, 131602, (Object)this.CONTENT_NAME);
            return false;
        }
        this.logger.main.log(1000000, 131643, (Object)this.CONTENT_NAME);
        if (!this.controlsEnabled()) {
            return false;
        }
        this.stopScan();
        this.stopSeeking();
        try {
            this.logger.dsi.log(10000000, 131644);
            this.sourceDSI.requestStillSkip(1);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logger.dsi.log(10000, 131645, (Object)this.CONTENT_NAME, (Throwable)dSINonFatalException);
            return false;
        }
        catch (DSIFatalException dSIFatalException) {
            this.logger.dsi.log(10000, 131646, (Object)this.CONTENT_NAME, (Throwable)dSIFatalException);
            return false;
        }
        this.audioMgr.releaseTA();
        return true;
    }

    public void fastFwd() {
        if (!this.isActive()) {
            this.logger.main.log(10000000, 131600, (Object)this.CONTENT_NAME);
            return;
        }
        if (!this.audioMgr.isAudioEstablished(this.source)) {
            this.logger.main.log(10000000, 131602, (Object)this.CONTENT_NAME);
            return;
        }
        this.logger.main.log(1000000, 131647, (Object)this.CONTENT_NAME);
        if (!this.controlsEnabled()) {
            return;
        }
        this.stopScan();
        this.setFastBwButtonPressed(false);
        this.setFastFwButtonPressed(true);
        this.seekMode = 0;
        this.seekDirection = 1;
        if (this.seekSpeedFixed) {
            this.seekSpeed = 8;
            this.doubleSeekSpeed();
        } else {
            this.seekSpeed = 1;
            this.doubleSeekSpeed();
            if (this.seekTimer == null) {
                this.seekTimer = new Timer("mediaSeekTimer", 5, null, this.timerListener, 4000L, false);
            }
            this.seekTimer.restart();
        }
        this.audioMgr.releaseTA();
    }

    public void fastBwd() {
        if (!this.isActive()) {
            this.logger.main.log(10000000, 131600, (Object)this.CONTENT_NAME);
            return;
        }
        if (!this.audioMgr.isAudioEstablished(this.source)) {
            this.logger.main.log(10000000, 131602, (Object)this.CONTENT_NAME);
            return;
        }
        this.logger.main.log(1000000, 131648, (Object)this.CONTENT_NAME);
        if (!this.controlsEnabled()) {
            return;
        }
        this.stopScan();
        this.setFastBwButtonPressed(true);
        this.setFastFwButtonPressed(false);
        this.seekMode = 0;
        this.seekDirection = -1;
        if (this.seekSpeedFixed) {
            this.seekSpeed = 8;
            this.doubleSeekSpeed();
        } else {
            this.seekSpeed = 1;
            this.doubleSeekSpeed();
            if (this.seekTimer == null) {
                this.seekTimer = new Timer("mediaSeekTimer", 5, null, this.timerListener, 4000L, false);
            }
            this.seekTimer.restart();
        }
        this.audioMgr.releaseTA();
    }

    public void slowFwd() {
        if (!this.isActive()) {
            this.logger.main.log(10000000, 131600, (Object)this.CONTENT_NAME);
            return;
        }
        if (!this.audioMgr.isAudioEstablished(this.source)) {
            this.logger.main.log(10000000, 131602, (Object)this.CONTENT_NAME);
            return;
        }
        this.logger.main.log(1000000, 131649, (Object)this.CONTENT_NAME);
        if (!this.controlsEnabled()) {
            return;
        }
        this.stopScan();
        this.setFastBwButtonPressed(false);
        this.setFastFwButtonPressed(true);
        this.seekMode = 1;
        this.seekDirection = 1;
        if (this.seekSpeedFixed) {
            this.seekSpeed = 8;
            this.doubleSeekSpeed();
        } else {
            this.seekSpeed = 1;
            this.doubleSeekSpeed();
            if (this.seekTimer == null) {
                this.seekTimer = new Timer("mediaSeekTimer", 5, null, this.timerListener, 4000L, false);
            }
            this.seekTimer.restart();
        }
        this.audioMgr.releaseTA();
    }

    public void slowBwd() {
        if (!this.isActive()) {
            this.logger.main.log(10000000, 131600, (Object)this.CONTENT_NAME);
            return;
        }
        if (!this.audioMgr.isAudioEstablished(this.source)) {
            this.logger.main.log(10000000, 131602, (Object)this.CONTENT_NAME);
            return;
        }
        this.logger.main.log(1000000, 131650, (Object)this.CONTENT_NAME);
        if (!this.controlsEnabled()) {
            return;
        }
        this.stopScan();
        this.setFastBwButtonPressed(true);
        this.setFastFwButtonPressed(false);
        this.seekMode = 1;
        this.seekDirection = -1;
        if (this.seekSpeedFixed) {
            this.seekSpeed = 8;
            this.doubleSeekSpeed();
        } else {
            this.seekSpeed = 1;
            this.doubleSeekSpeed();
            if (this.seekTimer == null) {
                this.seekTimer = new Timer("mediaSeekTimer", 5, null, this.timerListener, 4000L, false);
            }
            this.seekTimer.restart();
        }
        this.audioMgr.releaseTA();
    }

    public boolean seeking() {
        return this.seekDirection != 0;
    }

    public boolean seekingFwd() {
        return this.seekDirection > 0;
    }

    public boolean seekingBwd() {
        return this.seekDirection < 0;
    }

    private void stopSeeking() {
        this.seekMode = 0;
        this.seekSpeed = 1;
        this.seekDirection = 0;
        this.setFastBwButtonPressed(false);
        this.setFastFwButtonPressed(false);
        if (this.seekTimer != null) {
            this.seekTimer.cancel();
        }
    }

    private void doubleSeekSpeed() {
        int n2;
        int n;
        String string;
        if (!this.seeking()) {
            this.stopSeeking();
            return;
        }
        if (this.seekSpeed >= 32) {
            this.seekTimer.cancel();
            return;
        }
        this.seekSpeed <<= 1;
        if (this.seekDirection > 0) {
            string = "fwd";
            n2 = 0;
        } else {
            string = "bwd";
            n2 = 1;
        }
        switch (this.seekSpeed) {
            case 2: {
                n = this.seekMode == 1 ? 14 : 1;
                break;
            }
            case 4: {
                n = this.seekMode == 1 ? 13 : 2;
                break;
            }
            case 8: {
                n = this.seekMode == 1 ? 11 : 4;
                break;
            }
            case 16: {
                n = this.seekMode == 1 ? 9 : 6;
                break;
            }
            case 32: {
                n = this.seekMode == 1 ? 8 : 7;
                break;
            }
            default: {
                this.logger.main.log(1000, 131651, (Object)this.CONTENT_NAME, (Object)string, (long)this.seekSpeed);
                return;
            }
        }
        try {
            this.logger.dsi.log(10000000, 131652, (Object)this.CONTENT_NAME, (Object)string, (long)this.seekSpeed);
            this.sourceDSI.seek(n2, n);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logger.dsi.log(10000, 131653, (Object)this.CONTENT_NAME, (Object)string, (Throwable)dSINonFatalException);
        }
        catch (DSIFatalException dSIFatalException) {
            this.logger.dsi.log(10000, 131654, (Object)this.CONTENT_NAME, (Object)string, (Throwable)dSIFatalException);
        }
    }

    public boolean startScan() {
        if (!this.isActive()) {
            this.logger.main.log(10000000, 131600, (Object)this.CONTENT_NAME);
            return false;
        }
        if (this.scanning) {
            return true;
        }
        this.logger.main.log(1000000, 131655, (Object)this.CONTENT_NAME);
        if (!this.controlsEnabled()) {
            return false;
        }
        this.stopMix();
        this.scanning = true;
        this.setScanButtonPressed(this.scanning);
        if (this.scanTimer == null) {
            this.scanTimer = new Timer("mediaScanTimer", 5, null, this.timerListener, 10000L, true);
        }
        this.timerListener.fireTimer(this.scanTimer);
        return true;
    }

    protected void continueScan() {
        if (this.scanning) {
            this.scanTimer.restart();
        }
    }

    public boolean stopScan() {
        if (!this.scanning) {
            return true;
        }
        this.logger.main.log(1000000, 131656, (Object)this.CONTENT_NAME);
        if (!this.controlsEnabled()) {
            if (this.scanTimer != null) {
                this.scanTimer.cancel();
            }
            return false;
        }
        this.scanning = false;
        this.setScanButtonPressed(this.scanning);
        this.scanTimer.cancel();
        return true;
    }

    public boolean startMix() {
        if (!this.isActive()) {
            this.logger.main.log(10000000, 131600, (Object)this.CONTENT_NAME);
            return false;
        }
        if (this.mixing) {
            return true;
        }
        this.logger.main.log(1000000, 131657, (Object)this.CONTENT_NAME);
        if (!this.controlsEnabled()) {
            return false;
        }
        this.stopScan();
        int n = this.getPlaybackModeID(this.getRepeatMode(), true);
        if (n == -1) {
            this.logger.main.log(10000, 131540, (Object)this.CONTENT_NAME);
            return false;
        }
        boolean bl = this.setPlaybackMode(n);
        if (bl) {
            this.setMixState(true);
        }
        return bl;
    }

    public boolean stopMix() {
        if (!this.isActive()) {
            this.logger.main.log(10000000, 131600, (Object)this.CONTENT_NAME);
            return true;
        }
        if (!this.mixing) {
            return true;
        }
        this.logger.main.log(1000000, 131658, (Object)this.CONTENT_NAME);
        if (!this.controlsEnabled()) {
            return false;
        }
        int n = this.getPlaybackModeID(this.getRepeatMode(), false);
        if (n == -1) {
            this.logger.main.log(10000, 131540, (Object)this.CONTENT_NAME);
            return false;
        }
        boolean bl = this.setPlaybackMode(n);
        if (bl) {
            this.setMixState(false);
        }
        return bl;
    }

    public void setMixState(boolean bl) {
        if (this.mixing != bl) {
            this.mixing = bl;
            if (this.mixing) {
                this.stopScan();
            }
            this.setMixButtonPressed(this.mixing);
            if (this.isActive()) {
                this.modelBank.mixChoice.setValue(this.mixing ? 1 : 0);
                this.mediaSrc.playbackModeChanged();
            }
        }
    }

    public abstract boolean setRepeatMode(int var1);

    public abstract int getRepeatMode();

    protected int getPlaybackModeID(int n, boolean bl) {
        int n2 = bl ? 2 : 1;
        int n3 = 2;
        switch (n) {
            case 0: {
                n3 = 2;
                break;
            }
            case 1: {
                n3 = 3;
                break;
            }
            case 2: {
                n3 = 5;
                break;
            }
            case 3: {
                n3 = 4;
                break;
            }
            case 4: {
                n3 = 1;
                n2 = 1;
                break;
            }
            default: {
                this.logger.main.log(10000, 131659, (Object)this.CONTENT_NAME, (long)n);
                return -1;
            }
        }
        for (int i = 0; i < this.playbackModes.length; ++i) {
            if (!(this.playbackModes[i].getModeFlag() != n2 || this.playbackModes[i].getScope() != n3)) {
                return this.playbackModes[i].getModeID();
            }
        }
        return -1;
    }

    public void audioEstablished(int n) {
        if (n == this.source) {
            SourceController.audioUp(n);
        }
        if (n == this.source && this.isActive()) {
            this.play();
        }
    }

    public void audioReleased(int n) {
        if (n == this.source && this.isActive()) {
            this.pause();
        }
    }

    public void audioSuspended(int n) {
        if (n == this.source && this.isActive()) {
            this.pause();
        }
    }

    public void audioResumed(int n) {
        if (n == this.source && this.isActive()) {
            if (this.isFastFwButtonPressed()) {
                this.fastFwd();
            } else if (this.isFastBwButtonPressed()) {
                this.fastBwd();
            } else {
                this.play();
            }
        }
    }

    public void audioAudible(int n) {
        if (n == this.source && this.isActive()) {
            if (this.isFastFwButtonPressed()) {
                this.fastFwd();
            } else if (this.isFastBwButtonPressed()) {
                this.fastBwd();
            } else {
                this.play();
            }
        }
    }

    public static String toTimeString(long l) {
        long l2 = l / 1000L / 60L;
        long l3 = l / 1000L % 60L;
        return String.valueOf(l2) + ":" + (l3 < 10L ? "0" + String.valueOf(l3) : String.valueOf(l3));
    }

    protected abstract void setFastFwButtonPressed(boolean var1);

    protected abstract boolean isFastFwButtonPressed();

    protected abstract void setFastBwButtonPressed(boolean var1);

    protected abstract boolean isFastBwButtonPressed();

    protected abstract void setMixButtonPressed(boolean var1);

    protected abstract void setScanButtonPressed(boolean var1);

    public int[] getScopeList() {
        final int[] array = new int[this.playbackModes.length];
        if (array.length == 0) {
            return array;
        }
        for (int i = 0; i < this.playbackModes.length; ++i) {
            final int scope = this.playbackModes[i].getScope();
            switch (scope) {
                case 2: {
                    array[i] = 0;
                    break;
                }
                case 3: {
                    array[i] = 1;
                    break;
                }
                case 5: {
                    array[i] = 2;
                    break;
                }
                case 4: {
                    array[i] = 3;
                    break;
                }
                case 1: {
                    array[i] = 4;
                    break;
                }
                default: {
                    this.logger.dsi.log(10000, 131659, this.CONTENT_NAME, scope);
                    array[i] = -1;
                    break;
                }
            }
        }
        for (int j = 0; j < array.length; ++j) {
            for (int k = j + 1; k < array.length; ++k) {
                if (array[j] == array[k]) {
                    array[k] = -1;
                }
            }
        }
        for (int l = 0; l < array.length; ++l) {
            int n = array[l];
            if (n == -1) continue;
            for (int n2 = l + 1; n2 < array.length; ++n2) {
                if (array[n2] < n) {
                    array[l] = array[n2];
                    array[n2] = n;
                    n = array[l];
                }
            }
        }
        int length;
        for (length = array.length; array[array.length - length] == -1 && length > 0; --length) {}
        final int[] array2 = new int[length];
        for (int n3 = 0; n3 < length; ++n3) {
            array2[n3] = array[array.length - length + n3];
        }
        return array2;
    }

    public boolean isSourceScope(int n) {
        if (n == 1 && this.source != 1 && this.source != 1 && this.source != -1) {
            return false;
        }
        return n != 2;
    }

    protected boolean setPlaybackMode(int n) {
        try {
            if (this.mediaPlayer.factorySettings.isResetRunning()) {
                this.logger.dsi.log(1000000, 131660, (Object)this.CONTENT_NAME, (long)n);
            } else {
                this.logger.dsi.log(10000000, 131661, (Object)this.CONTENT_NAME, (long)n);
                this.sourceDSI.setPlaybackMode(n);
            }
            return true;
        }
        catch (Exception exception) {
            this.logger.dsi.log(10000, 131662, (Object)this.CONTENT_NAME, (long)n, (Throwable)exception);
            return false;
        }
    }

    protected void logDSIEvent(String string, boolean bl) {
        LogChannel logChannel = this.logger.dsi;
        if (bl) {
            logChannel = this.logger.dsiPeriodic;
        }
        logChannel.log(10000000, 131663, (Object)this.CONTENT_NAME, (Object)string);
    }

    private class TimerEventListener
    implements TimerListener {
        private TimerEventListener() {
        }

        public void cancelTimer(Timer timer) {
            if (timer == AbstractMultiMediaContent.this.scanTimer) {
                AbstractMultiMediaContent.this.stopScan();
            }
        }

        public void fireTimer(Timer timer) {
            if (timer == AbstractMultiMediaContent.this.scanTimer) {
                AbstractMultiMediaContent.this.logger.main.log(1000000, 131664, (Object)AbstractMultiMediaContent.this.CONTENT_NAME);
                if (!AbstractMultiMediaContent.this.controlsEnabled()) {
                    return;
                }
                try {
                    AbstractMultiMediaContent.this.logger.dsi.log(10000000, 131665);
                    AbstractMultiMediaContent.this.sourceDSI.skip(0);
                }
                catch (DSINonFatalException dSINonFatalException) {
                    AbstractMultiMediaContent.this.logger.dsi.log(10000, 131666, (Throwable)dSINonFatalException);
                }
                catch (DSIFatalException dSIFatalException) {
                    AbstractMultiMediaContent.this.logger.dsi.log(10000, 131667, (Throwable)dSIFatalException);
                }
            } else if (timer == AbstractMultiMediaContent.this.seekTimer) {
                AbstractMultiMediaContent.this.logger.hmi.log(1000000, 131668);
                AbstractMultiMediaContent.this.doubleSeekSpeed();
            }
        }
    }

    protected abstract class MultiMediaDSIListener
    implements DSIMediaListener {
        protected MultiMediaDSIListener() {
        }

        public void updateDeviceList(DeviceInfo[] deviceInfoArray, int n) {
        }

        public void updateMediaList(MediaInfo[] mediaInfoArray, int n) {
        }

        public void updateCapabilities(Capabilities capabilities, int n) {
        }

        public void updateBrowseMode(int n, int n2) {
        }

        public void updateContentFilter(boolean bl, int n) {
        }

        public void updateActiveMedia(long l, long l2, int n) {
            AbstractMultiMediaContent.this.autoPlayRetries = 0;
            AbstractMultiMediaContent.this.autoPlayRetryTimestamp = -1L;
        }

        public void updatePlaybackFolder(ListEntry[] listEntryArray, int n) {
        }

        public void updateBrowseFolder(ListEntry[] listEntryArray, int n) {
        }

        public void responseDetailInfo(EntryInfo entryInfo) {
        }

        public void responseRating(long l, long l2) {
        }

        public void responseFullyQualifiedName(long l, String string) {
        }

        public void updatePlaybackState(final int n, final int n2) {
            AbstractMultiMediaContent.this.logDSIEvent("playback state update", false);
            AbstractMultiMediaContent.this.logger.dsi.log(100000000, 131669, AbstractMultiMediaContent.this.CONTENT_NAME, n);
            AbstractMultiMediaContent.this.currentPlaybackState = n;
            switch (n) {
                case 3:
                case 10: {
                    AbstractMultiMediaContent.this.stopSeeking();
                }
                case 8:
                case 9: {
                    AbstractMultiMediaContent.this.playing = true;
                    AbstractMultiMediaContent.readyToPlay = true;
                    if (AbstractMultiMediaContent.this.autoPlayRetries > 0 && AbstractMultiMediaContent.this.autoPlayRetryTimestamp + 5000L < System.currentTimeMillis()) {
                        AbstractMultiMediaContent.this.logger.main.log(1000000, "[MC %1] reset auto-play retry counter (1)", AbstractMultiMediaContent.this.CONTENT_NAME);
                        AbstractMultiMediaContent.this.autoPlayRetries = 0;
                        AbstractMultiMediaContent.this.autoPlayRetryTimestamp = -1L;
                        break;
                    }
                    break;
                }
                case 1: {
                    AbstractMultiMediaContent.this.playing = false;
                    AbstractMultiMediaContent.readyToPlay = true;
                    if (AbstractMultiMediaContent.this.isActive()) {
                        SourceController.sourceReady();
                    }
                    AbstractMultiMediaContent.this.play();
                    break;
                }
                case 4:
                case 5:
                case 6:
                case 7: {
                    AbstractMultiMediaContent.this.playing = false;
                    AbstractMultiMediaContent.readyToPlay = true;
                    final boolean b = AbstractMultiMediaContent.this.audioMgr.isAudioAudible(AbstractMultiMediaContent.this.source) || AbstractMultiMediaContent.AUDIO_INDEPENDENT;
                    final boolean b2 = AbstractMultiMediaContent.this.autoPlayRetries < 5;
                    if (b && b2 && AbstractMultiMediaContent.this.isAutoPlay()) {
                        final boolean b3 = AbstractMultiMediaContent.this.CONTENT_TYPE == 4;
                        final boolean b4 = AbstractMultiMediaContent.this.mediaSrc.getError() == 2;
                        if (b3 && b4) {
                            AbstractMultiMediaContent.this.logger.main.log(1000000, "[MC %1] ignore auto-play (DVD-V blocked by PM)", AbstractMultiMediaContent.this.CONTENT_NAME, AbstractMultiMediaContent.this.autoPlayRetries);
                        }
                        else {
                            AbstractMultiMediaContent.this.autoPlayRetryTimestamp = System.currentTimeMillis();
                            AbstractMultiMediaContent.this.autoPlayRetries++;
                            AbstractMultiMediaContent.this.logger.main.log(1000000, "[MC %1] auto-play (%2. try)", AbstractMultiMediaContent.this.CONTENT_NAME, AbstractMultiMediaContent.this.autoPlayRetries);
                            AbstractMultiMediaContent.this.play();
                        }
                    }
                    break;
                }
                case 11: {
                    AbstractMultiMediaContent.this.playing = false;
                    AbstractMultiMediaContent.readyToPlay = true;
                    AbstractMultiMediaContent.this.logger.main.log(1000000, "[MC %1] reset auto-play retry counter (2)", AbstractMultiMediaContent.this.CONTENT_NAME);
                    AbstractMultiMediaContent.this.autoPlayRetries = 0;
                    AbstractMultiMediaContent.this.autoPlayRetryTimestamp = -1L;
                    break;
                }
                case 0: 
                default: {
                    AbstractMultiMediaContent.this.playing = false;
                    AbstractMultiMediaContent.readyToPlay = false;
                    break;
                }
            }
        }

        public void updateLoaderState(int n, int n2) {
        }

        /*
         * WARNING - Removed try catching itself - possible behaviour change.
         */
        public void updatePlaybackModeList(PlaybackMode[] playbackModeArray, int n) {
            AbstractMultiMediaContent.this.logDSIEvent("playback-mode list update", false);
            AbstractMultiMediaContent.this.logger.dsi.log(100000000, 131670, (long)playbackModeArray.length);
            if (VMOptions.isContentDebugOutputEnabled()) {
                synchronized (System.err) {
                    System.err.println();
                    System.err.println("playback-mode list (l" + playbackModeArray.length + "):");
                    for (int i = 0; i < playbackModeArray.length; ++i) {
                        System.err.println("m" + playbackModeArray[i].getModeID() + " s" + playbackModeArray[i].getScope() + " f" + playbackModeArray[i].getModeFlag() + " x" + playbackModeArray[i].getExtraTag());
                    }
                    System.err.println();
                }
            }
            AbstractMultiMediaContent.this.playbackModes = playbackModeArray;
        }

        public void updatePlaybackMode(int n, int n2) {
        }

        public void updatePreferredLanguage(String string, int n) {
        }

        public void updateAudioStreamList(AudioStream[] audioStreamArray, int n) {
        }

        public void updateActiveAudioStream(long l, int n) {
        }

        public void updateVideoFormat(long l, int n) {
        }

        public void updateVideoNorm(int n, int n2) {
        }

        public void updateSubtitleList(long[] lArray, int n) {
        }

        public void updateActiveSubtitle(long l, int n) {
        }

        public void updateNumVideoAngles(long l, int n) {
        }

        public void updateActiveVideoAngle(long l, int n) {
        }

        public void updateCmdBlockingMask(int n, int n2) {
        }

        public void responseCmdBlocked(int n) {
        }

        public void updateParentalML(long l, int n) {
        }

        public void responseTempPMLRequest(long l) {
        }

        public void responseResetFactorySettings(int n, boolean bl) {
        }

        public void responseDvdEvent(int n) {
        }

        public void updateSyncedFilesSinceActivation(long l, int n) {
        }

        public void asyncException(int n, String string, int n2) {
        }
    }
}

