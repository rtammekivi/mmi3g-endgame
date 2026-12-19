/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.source;

import de.audi.atip.log.LogChannel;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.media.app.AbstractMediaSource;
import de.audi.tghu.media.app.DSIServiceManager;
import de.audi.tghu.media.app.Logger;
import de.audi.tghu.media.app.MediaConfiguration;
import de.audi.tghu.media.app.MediaPlayer;
import de.audi.tghu.media.app.MediaSlot;
import de.audi.tghu.media.app.VMOptions;
import java.io.PrintStream;
import java.util.ArrayList;
import java.util.List;
import org.dsi.ifc.base.DSIBase;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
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
import de.audi.tghu.media.app.AudioManager;

public abstract class AbstractMultiMediaSource
extends AbstractMediaSource {
    protected static final boolean AUDIO_INDEPENDENT = System.getProperty("media.workaround.audioindependent", "false").equalsIgnoreCase("true");
    protected static final long STARTUP_WAIT_TIME = 8000L;
    private static final int MULTI_MEDIA_SOURCES = 11;
    private static final int MMS_CD_DRIVE = 0;
    private static final int MMS_CD_CHANGER = 1;
    private static final int MMS_DVD_DRIVE = 2;
    private static final int MMS_DVD_CHANGER = 3;
    private static final int MMS_MD_CHANGER = 4;
    private static final int MMS_HDD = 5;
    private static final int MMS_SD_CARD = 6;
    private static final int MMS_USB = 7;
    private static final int MMS_AUX_IN = 8;
    private static final int MMS_BT = 9;
    private static final int MMS_AA = 10;
    protected static final long ENTRY_ID_INVALID = 0L;
    private static MediaConfiguration configuration;
    private static AbstractMultiMediaSource[] multiMediaSource;
    private static List[] devices;
    private static List[] medias;
    protected static long activeMedia;
    protected static boolean changingMedia;
    protected static int currentPlaybackState;
    protected static PlaybackMode[] playbackModes;
    private static DSIMediaListener dsiEventDispatcher;
    private static boolean notificationsInitialised;
    private final int mmSource;
    private TimerEventListener timerListener = new TimerEventListener();
    protected Timer startupLoadingTimer = new Timer("sdStartupLoadingTimer", 5, null, this.timerListener, 8000L, true);
    protected DSIMedia srcDSI = null;
    protected DSIMediaListener srcDSIListener;
    protected DSIMediaListener srcListener = null;
    protected long activeDevice = -1L;
    protected boolean activeDeviceAvailable = true;
    protected long playingTrackID = 0L;
    protected int playingTrackTime = 0;
    protected long trackListLength = -1L;

    public static DSIMediaListener getDSIEventDispatcher() {
        return dsiEventDispatcher;
    }

    public AbstractMultiMediaSource(MediaPlayer mediaPlayer, int n) {
        this(mediaPlayer, n, "MS-" + n);
    }

    public AbstractMultiMediaSource(MediaPlayer mediaPlayer, int n, String string) {
        super(mediaPlayer, n, string);
        if (configuration == null) {
            configuration = mediaPlayer.getConfiguration();
        }
        switch (n) {
            case 0: {
                this.mmSource = 0;
                break;
            }
            case 1: {
                this.mmSource = 1;
                break;
            }
            case 2: {
                this.mmSource = 2;
                break;
            }
            case 3: {
                this.mmSource = 3;
                break;
            }
            case 4: {
                this.mmSource = 4;
                break;
            }
            case 6: {
                this.mmSource = 5;
                break;
            }
            case 5: {
                this.mmSource = 6;
                break;
            }
            case 10: {
                this.mmSource = 7;
                break;
            }
            case 9: {
                this.mmSource = 8;
                break;
            }
            case 11: {
                this.mmSource = 9;
                break;
            }
            case 12: {
                this.mmSource = 10;
                break;
            }
            default: {
                throw new IllegalArgumentException("[MME MS] MS-" + this.source + " " + this.srcName + " is no valid multi-media source");
            }
        }
        this.initSourceDSIListener();
        AbstractMultiMediaSource.multiMediaSource[this.mmSource] = this;
    }

    protected abstract void initSourceDSIListener();

    public void registerSourceDSI(DSIBase dSIBase) throws IllegalArgumentException {
        try {
            this.srcDSI = (DSIMedia)dSIBase;
        }
        catch (ClassCastException classCastException) {
            throw new IllegalArgumentException("only supports DSIMediaPlayer as source DSI");
        }
        if (!notificationsInitialised) {
            this.initDSINotifications(this.srcDSI, dsiEventDispatcher, new short[]{19, 17, 18, 14, 16, 15, 21, 12, 13, 20, 8, 9, 6, 3, 4, 5, 2, 10, 18});
            notificationsInitialised = true;
        }
    }

    public void deregisterSourceDSI(DSIBase dSIBase) throws IllegalArgumentException {
        if (dSIBase == this.srcDSI) {
            this.deinitDSINotifications(this.srcDSI, this.srcDSIListener);
            this.srcDSI = null;
            this.setInitialised();
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void initDSIListeners(DSIServiceManager dSIServiceManager) {
        synchronized (de.audi.tghu.media.app.source.AbstractMultiMediaSource.class) {
            if (dsiEventDispatcher == null) {
                dsiEventDispatcher = new DSIEventDispatcher(this.mediaPlayer);
                dSIServiceManager.registerDSIListener((org.dsi.ifc.media.DSIMediaListener.class).getName(), 0, dsiEventDispatcher);
            }
        }
    }

    public DSIBase getSourceDSI() {
        return this.srcDSI;
    }

    public void setSourceListener(DSIListener dSIListener) {
        try {
            this.srcListener = (DSIMediaListener)dSIListener;
        }
        catch (ClassCastException classCastException) {
            throw new IllegalArgumentException("DSIMediaListener required");
        }
        if (changingMedia) {
            this.srcListener.updatePlaybackState(2, 1);
        } else {
            this.srcListener.updatePlaybackState(currentPlaybackState, 1);
        }
        if (this.trackListLength > -1L) {
            this.srcListener.updateListSize(this.trackListLength, 1);
        }
        this.srcListener.updatePlaybackModeList(playbackModes, 1);
        if (this.playingTrackID != 0L) {
            this.srcListener.updatePlayPosition(this.playingTrackID, this.playingTrackTime, 1);
        }
    }

    public void deactivate() {
        super.deactivate();
        this.trackListLength = -1L;
        this.playingTrackID = 0L;
        this.playingTrackTime = 0;
        this.srcListener = null;
        if (this.srcDSI != null) {
            try {
                this.logger.dsi.log(10000000, 131856, (Object)this.srcName);
                this.srcDSI.pause();
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.logger.dsi.log(10000000, 131857, (Object)this.srcName, (Throwable)dSINonFatalException);
            }
            catch (DSIFatalException dSIFatalException) {
                this.logger.dsi.log(10000000, 131858, (Object)this.srcName, (Throwable)dSIFatalException);
            }
        }
    }

    public boolean isInitialised() {
        if (this.srcDSI == null) {
            this.logger.main.log(100000, 131832, (Object)this.srcName);
            return false;
        }
        List list = this.getDeviceList();
        if (list.isEmpty()) {
            this.logger.main.log(100000, 131859, (Object)this.srcName);
            return false;
        }
        return true;
    }

    protected boolean audioIndependent() {
        return AUDIO_INDEPENDENT;
    }

    private static int getMultiMediaSource(long l) {
        for (int i = 0; i < 11; ++i) {
            List list = devices[i];
            int n = list.size();
            for (int j = 0; j < n; ++j) {
                DeviceInfo deviceInfo = (DeviceInfo)list.get(j);
                if (deviceInfo.getDeviceID() == l) {
                    return i;
                }
            }
        }
        return -1;
    }

    protected List getDeviceList() {
        return devices[this.mmSource];
    }

    protected List getMediaList() {
        return medias[this.mmSource];
    }

    protected boolean isDeviceEnabled() {
        final List deviceList = this.getDeviceList();
        for (int size = deviceList.size(), i = 0; i < size; ++i) {
            if (((DeviceInfo)deviceList.get(i)).getDeviceID() == this.activeDevice) {
                return true;
            }
        }
        return false;
    }

    protected boolean isSourceDevice(final long n) {
        final List deviceList = this.getDeviceList();
        for (int size = deviceList.size(), i = 0; i < size; ++i) {
            if (((DeviceInfo)deviceList.get(i)).getDeviceID() == n) {
                return true;
            }
        }
        return false;
    }

    protected int getDeviceIdx(final long n) {
        final List deviceList = this.getDeviceList();
        for (int size = deviceList.size(), i = 0; i < size; ++i) {
            if (((DeviceInfo)deviceList.get(i)).getDeviceID() == n) {
                return i;
            }
        }
        return -1;
    }

    protected DeviceInfo getDeviceInfo(final long n) {
        final List deviceList = this.getDeviceList();
        for (int size = deviceList.size(), i = 0; i < size; ++i) {
            final DeviceInfo deviceInfo = (DeviceInfo)deviceList.get(i);
            if (deviceInfo.getDeviceID() == n) {
                return deviceInfo;
            }
        }
        return null;
    }

    protected int getDeviceSlots(final long n) {
        final List deviceList = this.getDeviceList();
        for (int size = deviceList.size(), i = 0; i < size; ++i) {
            final DeviceInfo deviceInfo = (DeviceInfo)deviceList.get(i);
            if (deviceInfo.getDeviceID() == n) {
                return deviceInfo.getNumSlots();
            }
        }
        return -1;
    }

    protected boolean requestSetActiveMedia(long l, long l2, int n) {
        try {
            this.logger.dsi.log(10000000, 131856, (Object)this.srcName);
            this.srcDSI.pause();
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logger.dsi.log(10000, 131860, (Throwable)dSINonFatalException);
            return false;
        }
        catch (DSIFatalException dSIFatalException) {
            this.logger.dsi.log(10000, 131861, (Throwable)dSIFatalException);
            return false;
        }
        this.setEntryListFilters(n);
        try {
            this.logger.dsi.log(10000000, 131862, (Object)this.srcName, l, l2);
            this.srcDSI.setActiveMedia(l, l2);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logger.dsi.log(10000, 131863, (Throwable)dSINonFatalException);
            return false;
        }
        catch (DSIFatalException dSIFatalException) {
            this.logger.dsi.log(10000, 131864, (Throwable)dSIFatalException);
            return false;
        }
        changingMedia = true;
        this.modelBank.activeMediaChangingChoice.setStatus(0);
        if (this.srcListener != null) {
            this.srcListener.updatePlaybackState(2, 1);
        }
        this.trackListLength = -1L;
        this.playingTrackID = 0L;
        playbackModes = new PlaybackMode[0];
        return true;
    }

    protected void setEntryListFilters(final int n) {
        boolean b = false;
        boolean b2 = true;
        if (n == 1) {
            if (super.source == 6) {
                b2 = false;
                b = false;
            }
            else if (super.source == 9) {
                b2 = true;
                b = false;
            }
            else if (super.source == 1) {
                b2 = true;
                b = false;
            }
            else {
                b2 = true;
                b = (!AbstractMultiMediaSource.configuration.isBasicVariant() && VMOptions.isContentFilterOn());
                if (VMOptions.isContentFilter4BasicOn()) {
                    b = true;
                }
            }
        }
        this.enableContentFilter(b);
        this.enableBrowseMode(b2);
    }

    private void enableBrowseMode(boolean bl) {
        try {
            this.logger.dsi.log(10000000, 131865, (Object)this.srcName, (Object)(bl ? "enable" : "disable"));
            this.srcDSI.setBrowseMode(bl ? 0 : 1);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logger.dsi.log(10000, 131866, (Object)this.srcName, (Object)(bl ? "enable" : "disable"));
        }
        catch (DSIFatalException dSIFatalException) {
            this.logger.dsi.log(10000, 131867, (Object)this.srcName, (Object)(bl ? "enable" : "disable"));
        }
    }

    private void enableContentFilter(boolean bl) {
        try {
            this.logger.dsi.log(10000000, 131868, (Object)this.srcName, (Object)(bl ? "enable" : "disable"));
            this.srcDSI.enableContentFilter(bl);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logger.dsi.log(10000, 131869, (Object)this.srcName, (Object)(bl ? "enable" : "disable"));
        }
        catch (DSIFatalException dSIFatalException) {
            this.logger.dsi.log(10000, 131870, (Object)this.srcName, (Object)(bl ? "enable" : "disable"));
        }
    }

    protected void pause() {
        if (this.isActive()) {
            try {
                this.logger.dsi.log(10000000, 131856, (Object)this.srcName);
                this.srcDSI.pause();
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.logger.dsi.log(10000, 131860, (Object)this.srcName, (Throwable)dSINonFatalException);
            }
            catch (DSIFatalException dSIFatalException) {
                this.logger.dsi.log(10000, 131861, (Object)this.srcName, (Throwable)dSIFatalException);
            }
        }
    }

    protected void stop() {
        if (this.isActive()) {
            try {
                this.logger.dsi.log(10000000, 131871, (Object)this.srcName);
                this.srcDSI.stop();
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.logger.dsi.log(10000, 131860, (Object)this.srcName, (Throwable)dSINonFatalException);
            }
            catch (DSIFatalException dSIFatalException) {
                this.logger.dsi.log(10000, 131861, (Object)this.srcName, (Throwable)dSIFatalException);
            }
        }
    }

    protected boolean isDSIEventRelevant(String string, boolean bl) {
        this.logDSIEvent(string, bl);
        if (this.isInitialised()) {
            return true;
        }
        return false;
    }

    protected boolean isDSIUpdateRelevant(String string, boolean bl, int n, int n2) {
        if (this.isDSIEventRelevant(string, bl)) {
            return this.isUpdateValid(n, n2);
        }
        return false;
    }

    protected void logDSIEvent(String string, boolean bl) {
        LogChannel logChannel = this.logger.dsi;
        if (bl) {
            logChannel = this.logger.dsiPeriodic;
        }
        logChannel.log(10000000, 131872, (Object)this.srcName, (Object)string);
    }

    static {
        multiMediaSource = new AbstractMultiMediaSource[11];
        devices = new List[11];
        medias = new List[11];
        activeMedia = -1L;
        changingMedia = false;
        currentPlaybackState = 0;
        playbackModes = new PlaybackMode[0];
        notificationsInitialised = false;
        AbstractMultiMediaSource.devices[0] = new ArrayList(1);
        AbstractMultiMediaSource.devices[1] = new ArrayList(4);
        AbstractMultiMediaSource.devices[2] = new ArrayList(1);
        AbstractMultiMediaSource.devices[3] = new ArrayList(4);
        AbstractMultiMediaSource.devices[4] = new ArrayList(1);
        AbstractMultiMediaSource.devices[5] = new ArrayList(1);
        AbstractMultiMediaSource.devices[6] = new ArrayList(2);
        AbstractMultiMediaSource.devices[7] = new ArrayList(4);
        AbstractMultiMediaSource.devices[8] = new ArrayList(4);
        AbstractMultiMediaSource.devices[9] = new ArrayList(4);
        AbstractMultiMediaSource.devices[10] = new ArrayList(1);
        AbstractMultiMediaSource.medias[0] = new ArrayList(1);
        AbstractMultiMediaSource.medias[1] = new ArrayList(12);
        AbstractMultiMediaSource.medias[2] = new ArrayList(1);
        AbstractMultiMediaSource.medias[3] = new ArrayList(12);
        AbstractMultiMediaSource.medias[4] = new ArrayList(4);
        AbstractMultiMediaSource.medias[5] = new ArrayList(1);
        AbstractMultiMediaSource.medias[6] = new ArrayList(2);
        AbstractMultiMediaSource.medias[7] = new ArrayList(4);
        AbstractMultiMediaSource.medias[8] = new ArrayList(4);
        AbstractMultiMediaSource.medias[9] = new ArrayList(4);
        AbstractMultiMediaSource.medias[10] = new ArrayList(1);
    }

    private class TimerEventListener
    implements TimerListener {
        private TimerEventListener() {
        }

        public void cancelTimer(Timer timer) {
            if (timer == AbstractMultiMediaSource.this.startupLoadingTimer) {
                ((AbstractMultiMediaSource)AbstractMultiMediaSource.this).logger.main.log(1000000, 131847, (Object)AbstractMultiMediaSource.this.srcName);
            } else {
                ((AbstractMultiMediaSource)AbstractMultiMediaSource.this).logger.main.log(1000, 131848, (Object)AbstractMultiMediaSource.this.srcName, (Object)timer.getName());
            }
        }

        public void fireTimer(Timer timer) {
            if (timer == AbstractMultiMediaSource.this.startupLoadingTimer) {
                ((AbstractMultiMediaSource)AbstractMultiMediaSource.this).logger.main.log(1000000, 131849, (Object)AbstractMultiMediaSource.this.srcName);
                AbstractMultiMediaSource.this.setStartUpFinished();
            } else {
                ((AbstractMultiMediaSource)AbstractMultiMediaSource.this).logger.main.log(1000, 131850, (Object)AbstractMultiMediaSource.this.srcName, (Object)timer.getName());
            }
        }
    }

    protected abstract class MultiMediaDSIListener
    implements DSIMediaListener {
        protected boolean devListChanged = false;

        protected MultiMediaDSIListener() {
        }

        public void updateDeviceList(DeviceInfo[] deviceInfoArray, int n) {
            AbstractMultiMediaSource.this.logDSIEvent("device list update", false);
            if (AbstractMultiMediaSource.this.isUpdateValid(19, n)) {
                this.devListChanged = true;
                DeviceInfo deviceInfo = AbstractMultiMediaSource.this.getDeviceInfo(AbstractMultiMediaSource.this.activeDevice);
                if (deviceInfo != null) {
                    int n2 = deviceInfo.getFlags();
                    boolean bl = (n2 & 8) != 8;
                    if (AbstractMultiMediaSource.this.activeDeviceAvailable != bl) {
                        AbstractMultiMediaSource.this.activeDeviceAvailable = bl;
                        if (AbstractMultiMediaSource.this.isActive() && AbstractMultiMediaSource.this.activeDeviceAvailable) {
                            AbstractMultiMediaSource.this.establishAudio();
                        }
                    }
                }
            }
        }

        public void updateCapabilities(Capabilities capabilities, int n) {
            if (AbstractMultiMediaSource.this.isDSIUpdateRelevant("capabilities update", false, 18, n) && AbstractMultiMediaSource.this.srcListener != null) {
                AbstractMultiMediaSource.this.srcListener.updateCapabilities(capabilities, n);
            }
        }

        public void updateBrowseMode(int n, int n2) {
            if (AbstractMultiMediaSource.this.isDSIUpdateRelevant("browse-mode update", false, 10, n2)) {
                boolean bl = n == 1;
                ((AbstractMultiMediaSource)AbstractMultiMediaSource.this).logger.dsi.log(100000000, 131873, (Object)AbstractMultiMediaSource.this.srcName, (Object)(bl ? "enabled" : "disabled"));
            }
        }

        public void updateContentFilter(boolean bl, int n) {
            if (AbstractMultiMediaSource.this.isDSIUpdateRelevant("content filter update", false, 11, n)) {
                ((AbstractMultiMediaSource)AbstractMultiMediaSource.this).logger.dsi.log(100000000, 131874, (Object)AbstractMultiMediaSource.this.srcName, (Object)(bl ? "enabled" : "disabled"));
            }
        }

        /*
         * WARNING - Removed try catching itself - possible behaviour change.
         */
        public void updateActiveMedia(long l, long l2, int n) {
            synchronized (AbstractMultiMediaSource.this.activateMutex) {
                AbstractMultiMediaSource.this.logDSIEvent("active media update", false);
                if (!AbstractMultiMediaSource.this.isInitialised()) {
                    return;
                }
                if (AbstractMultiMediaSource.this.isUpdateValid(17, n)) {
                    ((AbstractMultiMediaSource)AbstractMultiMediaSource.this).logger.dsi.log(100000000, 131838, (Object)AbstractMultiMediaSource.this.srcName, l, l2);
                    if (AbstractMultiMediaSource.this.activeDevice != l || activeMedia != l2) {
                        AbstractMultiMediaSource.this.trackListLength = -1L;
                        AbstractMultiMediaSource.this.playingTrackID = 0L;
                        AbstractMultiMediaSource.this.playingTrackTime = 0;
                        AbstractMultiMediaSource.this.activeDevice = l;
                        activeMedia = l2;
                    }
                    DeviceInfo deviceInfo = AbstractMultiMediaSource.this.getDeviceInfo(AbstractMultiMediaSource.this.activeDevice);
                    if (deviceInfo != null) {
                        int n2 = deviceInfo.getFlags();
                        AbstractMultiMediaSource.this.activeDeviceAvailable = (n2 & 8) != 8;
                    }
                    if (AbstractMultiMediaSource.this.srcListener != null) {
                        AbstractMultiMediaSource.this.srcListener.updateActiveMedia(l, l2, n);
                    }
                }
            }
        }

        public void updateListSize(long l, int n) {
            long l2 = l & 0xFFFFFFFL;
            long l3 = l & 0xFFFFFFFFF0000000L;
            this.updateListSize(l2, (int)l3, n);
        }

        public void updateListSize(long l, int n, int n2) {
            if (AbstractMultiMediaSource.this.isDSIUpdateRelevant("track list size update", false, 21, n2)) {
                if (AbstractMultiMediaSource.this.isEmpty()) {
                    ((AbstractMultiMediaSource)AbstractMultiMediaSource.this).logger.dsi.log(10000000, 131875, (Object)AbstractMultiMediaSource.this.srcName);
                } else {
                    AbstractMultiMediaSource.this.trackListLength = l & 0xFFFFFFFL;
                    if (AbstractMultiMediaSource.this.srcListener != null) {
                        AbstractMultiMediaSource.this.srcListener.updateListSize(l, n2);
                    }
                }
            }
        }

        public void responseList(ListEntry[] listEntryArray, int n) {
            if (AbstractMultiMediaSource.this.isDSIEventRelevant("track list update", false)) {
                if (AbstractMultiMediaSource.this.isEmpty()) {
                    ((AbstractMultiMediaSource)AbstractMultiMediaSource.this).logger.dsi.log(10000000, 131876, (Object)AbstractMultiMediaSource.this.srcName);
                } else if (AbstractMultiMediaSource.this.srcListener != null) {
                    AbstractMultiMediaSource.this.srcListener.responseList(listEntryArray, n);
                }
            }
        }

        public void updateBrowseFolder(ListEntry[] listEntryArray, int n) {
            if (AbstractMultiMediaSource.this.isDSIUpdateRelevant("active browsing-folder update", false, 16, n) && AbstractMultiMediaSource.this.srcListener != null) {
                AbstractMultiMediaSource.this.srcListener.updateBrowseFolder(listEntryArray, n);
            }
        }

        public void updatePlaybackFolder(ListEntry[] listEntryArray, int n) {
            if (AbstractMultiMediaSource.this.isDSIUpdateRelevant("active playback-folder update", false, 16, n) && AbstractMultiMediaSource.this.srcListener != null) {
                AbstractMultiMediaSource.this.srcListener.updatePlaybackFolder(listEntryArray, n);
            }
        }

        public void responseDetailInfo(EntryInfo entryInfo) {
            if (AbstractMultiMediaSource.this.isDSIEventRelevant("detailInfo update", false) && AbstractMultiMediaSource.this.srcListener != null) {
                AbstractMultiMediaSource.this.srcListener.responseDetailInfo(entryInfo);
            }
        }

        public void responseRating(long l, long l2) {
            if (AbstractMultiMediaSource.this.isDSIEventRelevant("rating update", false) && AbstractMultiMediaSource.this.srcListener != null) {
                AbstractMultiMediaSource.this.srcListener.responseRating(l, l2);
            }
        }

        public void responseFullyQualifiedName(long l, String string) {
            if (AbstractMultiMediaSource.this.isDSIEventRelevant("full-qualified path update", false) && AbstractMultiMediaSource.this.srcListener != null) {
                AbstractMultiMediaSource.this.srcListener.responseFullyQualifiedName(l, string);
            }
        }

        public void updateLoaderState(int n, int n2) {
            if (AbstractMultiMediaSource.this.isDSIUpdateRelevant("loader state update", false, 12, n2)) {
                ((AbstractMultiMediaSource)AbstractMultiMediaSource.this).logger.dsi.log(100000000, 131841, (Object)AbstractMultiMediaSource.this.srcName, (long)n);
            }
        }

        public void updatePlaybackState(int n, int n2) {
            if (AbstractMultiMediaSource.this.isDSIUpdateRelevant("playback state update", false, 13, n2)) {
                this.evaluatePlaybackState(n);
                if (AbstractMultiMediaSource.this.srcListener != null) {
                    AbstractMultiMediaSource.this.srcListener.updatePlaybackState(n, n2);
                }
            }
        }

        protected void evaluatePlaybackState(int n) {
            ((AbstractMultiMediaSource)AbstractMultiMediaSource.this).logger.dsi.log(100000000, 131877, (Object)AbstractMultiMediaSource.this.srcName, (long)n);
            switch (n) {
                case 0: {
                    break;
                }
                case 1: 
                case 2: 
                case 4: 
                case 5: 
                case 11: {
                    break;
                }
                case 3: 
                case 6: 
                case 7: 
                case 8: 
                case 9: 
                case 10: {
                    if (!(AbstractMultiMediaSource.this.audioMgr.isAudioEstablished(AbstractMultiMediaSource.this.source) && !AbstractMultiMediaSource.this.audioMgr.isAudioSuspended(AbstractMultiMediaSource.this.source) || AbstractMultiMediaSource.this.audioIndependent())) {
                        ((AbstractMultiMediaSource)AbstractMultiMediaSource.this).logger.main.log(1000000, 131878, (Object)AbstractMultiMediaSource.this.srcName);
                        AbstractMultiMediaSource.this.pause();
                    }
                    break;
                }
                default: {
                    ((AbstractMultiMediaSource)AbstractMultiMediaSource.this).logger.dsi.log(10000, 131879, (Object)AbstractMultiMediaSource.this.srcName, (long)n);
                    return;
                }
            }
        }

        public void updatePlayPosition(long l, int n, int n2, int n3) {
            this.updatePlayPosition(l, n, n3);
        }

        public void updatePlayPosition(long l, int n, int n2) {
            if (AbstractMultiMediaSource.this.isDSIUpdateRelevant("play position update", true, 20, n2)) {
                if (AbstractMultiMediaSource.this.isEmpty()) {
                    ((AbstractMultiMediaSource)AbstractMultiMediaSource.this).logger.dsi.log(10000000, 131880, (Object)AbstractMultiMediaSource.this.srcName);
                } else {
                    AbstractMultiMediaSource.this.playingTrackID = l;
                    AbstractMultiMediaSource.this.playingTrackTime = n;
                    if (AbstractMultiMediaSource.this.srcListener != null) {
                        AbstractMultiMediaSource.this.srcListener.updatePlayPosition(l, n, n2);
                    }
                }
            }
        }

        public void updatePlaybackModeList(PlaybackMode[] playbackModeArray, int n) {
            if (AbstractMultiMediaSource.this.isDSIEventRelevant("playback-mode list update", false) && AbstractMultiMediaSource.this.srcListener != null) {
                AbstractMultiMediaSource.this.srcListener.updatePlaybackModeList(playbackModes, 1);
            }
        }

        public void updatePlaybackMode(int n, int n2) {
            if (AbstractMultiMediaSource.this.isDSIUpdateRelevant("playback-mode update", false, 9, n2)) {
                ((AbstractMultiMediaSource)AbstractMultiMediaSource.this).logger.dsi.log(100000000, 131881, (Object)AbstractMultiMediaSource.this.srcName, (long)n);
                if (AbstractMultiMediaSource.this.srcListener != null) {
                    AbstractMultiMediaSource.this.srcListener.updatePlaybackMode(n, n2);
                    AbstractMultiMediaSource.this.updateActiveMediaModel();
                    AbstractMultiMediaSource.this.flushActiveMediaGroup();
                }
            }
        }

        public void updatePreferredLanguage(String string, int n) {
            if (AbstractMultiMediaSource.this.isDSIUpdateRelevant("preferred-language update", false, 6, n) && AbstractMultiMediaSource.this.srcListener != null) {
                AbstractMultiMediaSource.this.srcListener.updatePreferredLanguage(string, n);
            }
        }

        public void updateAudioStreamList(AudioStream[] audioStreamArray, int n) {
            if (AbstractMultiMediaSource.this.isDSIUpdateRelevant("audio-stream list update", false, 23, n) && AbstractMultiMediaSource.this.srcListener != null) {
                AbstractMultiMediaSource.this.srcListener.updateAudioStreamList(audioStreamArray, n);
            }
        }

        public void updateActiveAudioStream(long l, int n) {
            if (AbstractMultiMediaSource.this.isDSIUpdateRelevant("active audio-stream update", false, 24, n) && AbstractMultiMediaSource.this.srcListener != null) {
                AbstractMultiMediaSource.this.srcListener.updateActiveAudioStream(l, n);
            }
        }

        public void updateVideoFormat(long l, int n) {
            if (AbstractMultiMediaSource.this.isDSIUpdateRelevant("video-format update", false, 3, n) && AbstractMultiMediaSource.this.srcListener != null) {
                AbstractMultiMediaSource.this.srcListener.updateVideoFormat(l, n);
            }
        }

        public void updateVideoNorm(int n, int n2) {
            if (AbstractMultiMediaSource.this.isDSIUpdateRelevant("video-norm update", false, 4, n2) && AbstractMultiMediaSource.this.srcListener != null) {
                AbstractMultiMediaSource.this.srcListener.updateVideoNorm(n, n2);
            }
        }

        public void updateSubtitleList(long[] lArray, int n) {
            if (AbstractMultiMediaSource.this.isDSIUpdateRelevant("subtitle list update", false, 25, n) && AbstractMultiMediaSource.this.srcListener != null) {
                AbstractMultiMediaSource.this.srcListener.updateSubtitleList(lArray, n);
            }
        }

        public void updateActiveSubtitle(long l, int n) {
            if (AbstractMultiMediaSource.this.isDSIUpdateRelevant("active subtitle update", false, 25, n) && AbstractMultiMediaSource.this.srcListener != null) {
                AbstractMultiMediaSource.this.srcListener.updateActiveSubtitle(l, n);
            }
        }

        public void updateNumVideoAngles(long l, int n) {
            if (AbstractMultiMediaSource.this.isDSIUpdateRelevant("video-angles update", false, 7, n) && AbstractMultiMediaSource.this.srcListener != null) {
                AbstractMultiMediaSource.this.srcListener.updateNumVideoAngles(l, n);
            }
        }

        public void updateActiveVideoAngle(long l, int n) {
            if (AbstractMultiMediaSource.this.isDSIUpdateRelevant("active video-angle update", false, 22, n) && AbstractMultiMediaSource.this.srcListener != null) {
                AbstractMultiMediaSource.this.srcListener.updateActiveVideoAngle(l, n);
            }
        }

        public void updateCmdBlockingMask(int n, int n2) {
            if (AbstractMultiMediaSource.this.isDSIUpdateRelevant("command blocking mask update", false, 5, n2) && AbstractMultiMediaSource.this.srcListener != null) {
                AbstractMultiMediaSource.this.srcListener.updateCmdBlockingMask(n, n2);
            }
        }

        public void responseCmdBlocked(int n) {
            if (AbstractMultiMediaSource.this.isDSIEventRelevant("command-blocked indication", false) && AbstractMultiMediaSource.this.srcListener != null) {
                AbstractMultiMediaSource.this.srcListener.responseCmdBlocked(n);
            }
        }

        public void updateParentalML(long l, int n) {
            if (AbstractMultiMediaSource.this.isDSIUpdateRelevant("parental ML update", false, 2, n) && AbstractMultiMediaSource.this.srcListener != null) {
                AbstractMultiMediaSource.this.srcListener.updateParentalML(l, n);
            }
        }

        public void responseTempPMLRequest(long l) {
            if (AbstractMultiMediaSource.this.isDSIEventRelevant("temporary PML request", false) && AbstractMultiMediaSource.this.srcListener != null) {
                AbstractMultiMediaSource.this.srcListener.responseTempPMLRequest(l);
            }
        }

        public void responseResetFactorySettings(int n, boolean bl) {
        }

        public void responseDvdEvent(int n) {
            if (AbstractMultiMediaSource.this.isDSIEventRelevant("DVD event", false) && AbstractMultiMediaSource.this.srcListener != null) {
                AbstractMultiMediaSource.this.srcListener.responseDvdEvent(n);
            }
        }

        public void updateSyncedFilesSinceActivation(long l, int n) {
            if (!AbstractMultiMediaSource.this.isDSIUpdateRelevant("synced-files-since-activation update", false, -1, n) || AbstractMultiMediaSource.this.srcListener != null) {
                // empty if block
            }
        }

        public void asyncException(int n, String string, int n2) {
            ((AbstractMultiMediaSource)AbstractMultiMediaSource.this).logger.dsi.log(10000, "[MS %1] received asynchronous exception (e%3: %2) for r" + n2, (Object)AbstractMultiMediaSource.this.srcName, (Object)string, (long)n);
            if (AbstractMultiMediaSource.this.srcListener != null) {
                AbstractMultiMediaSource.this.srcListener.asyncException(n, string, n2);
            }
        }
    }

    private static class DSIEventDispatcher
    implements DSIMediaListener {
        private final MediaPlayer mp;
        private final Logger logger;
        private int activeMMSource = -1;
        private DeviceInfo[] tempDeviceList;
        private MediaInfo[] tempMediaList;

        public DSIEventDispatcher(MediaPlayer mediaPlayer) {
            this.mp = mediaPlayer;
            this.logger = mediaPlayer.getLogger();
        }

        /*
         * WARNING - Removed try catching itself - possible behaviour change.
         */
        public void updateDeviceList(DeviceInfo[] deviceInfoArray, int n) {
            this.logDSIEvent("device list update");
            if (this.isUpdateValid(19, n)) {
                this.logger.dsi.log(100000000, 131882, (long)deviceInfoArray.length);
                if (VMOptions.isSourceDebugOutputEnabled()) {
                    synchronized (System.err) {
                        System.err.println();
                        System.err.println("device list (l" + deviceInfoArray.length + "):");
                        for (int i = 0; i < deviceInfoArray.length; ++i) {
                            System.err.println("d" + deviceInfoArray[i].getDeviceID() + " t" + deviceInfoArray[i].getDeviceType() + " s" + deviceInfoArray[i].getNumSlots() + " f" + deviceInfoArray[i].getFlags());
                        }
                        System.err.println();
                    }
                }
                if (this.isBlockedByReset() && deviceInfoArray.length > 0) {
                    this.tempDeviceList = deviceInfoArray;
                } else {
                    this.processDeviceListUpdate(deviceInfoArray);
                }
            }
        }

        private void processDeviceListUpdate(DeviceInfo[] deviceInfoArray) {
            int n;
            for (n = 0; n < devices.length; ++n) {
                devices[n].clear();
            }
            block14: for (n = 0; n < deviceInfoArray.length; ++n) {
                DeviceInfo deviceInfo = deviceInfoArray[n];
                switch (deviceInfo.getDeviceType()) {
                    case 4: {
                        devices[0].add(deviceInfo);
                        continue block14;
                    }
                    case 5: {
                        devices[1].add(deviceInfo);
                        continue block14;
                    }
                    case 3: {
                        if (configuration.isSourceInstalled(2)) {
                            devices[2].add(deviceInfo);
                            continue block14;
                        }
                        devices[0].add(deviceInfo);
                        continue block14;
                    }
                    case 6: {
                        devices[3].add(deviceInfo);
                        continue block14;
                    }
                    case 7: {
                        devices[4].add(deviceInfo);
                        continue block14;
                    }
                    case 0: {
                        devices[5].add(deviceInfo);
                        continue block14;
                    }
                    case 1: {
                        devices[6].add(deviceInfo);
                        continue block14;
                    }
                    case 2: {
                        devices[7].add(deviceInfo);
                        continue block14;
                    }
                    case 8: 
                    case 11: {
                        devices[8].add(deviceInfo);
                        continue block14;
                    }
                    case 10: {
                        devices[9].add(deviceInfo);
                        continue block14;
                    }
                    case 12: {
                        devices[10].add(deviceInfo);
                        continue block14;
                    }
                    case 9: {
                        this.logger.dsi.log(10000, 131883, (long)deviceInfo.getDeviceType());
                        continue block14;
                    }
                    default: {
                        this.logger.dsi.log(10000, 131884, (long)deviceInfo.getDeviceType());
                        continue block14;
                    }
                }
            }
            for (n = 0; n < multiMediaSource.length; ++n) {
                if (multiMediaSource[n] != null) {
                    multiMediaSource[n].srcDSIListener.updateDeviceList(deviceInfoArray, 1);
                }
            }
        }

        /*
         * WARNING - Removed try catching itself - possible behaviour change.
         */
        public void updateMediaList(MediaInfo[] mediaInfoArray, int n) {
            this.logDSIEvent("media list update");
            if (this.isUpdateValid(17, n)) {
                try {
                    this.logger.dsi.log(100000000, 131885, (long)mediaInfoArray.length);
                    if (VMOptions.isSourceDebugOutputEnabled()) {
                        synchronized (System.err) {
                            System.err.println();
                            System.err.println("media list (l" + mediaInfoArray.length + "):");
                            for (int i = 0; i < mediaInfoArray.length; ++i) {
                                System.err.println("d" + mediaInfoArray[i].getDeviceID() + " m" + mediaInfoArray[i].getMediaID() + " t" + mediaInfoArray[i].getMediaType() + " f" + mediaInfoArray[i].getFlags() + " '" + mediaInfoArray[i].getName() + "'");
                            }
                            System.err.println();
                        }
                    }
                    if (this.isBlockedByReset() && mediaInfoArray.length > 0) {
                        this.tempMediaList = mediaInfoArray;
                    } else {
                        this.processMediaListUpdate(mediaInfoArray);
                    }
                }
                catch (NullPointerException nullPointerException) {
                    this.logger.dsi.log(10000, 131886, (Throwable)nullPointerException);
                    return;
                }
            }
        }

        private void processMediaListUpdate(MediaInfo[] mediaInfoArray) {
            int n;
            for (n = 0; n < medias.length; ++n) {
                medias[n].clear();
            }
            for (n = 0; n < mediaInfoArray.length; ++n) {
                MediaInfo mediaInfo = mediaInfoArray[n];
                long l = mediaInfo.getDeviceID();
                long l2 = mediaInfo.getMediaID();
                int n3 = AbstractMultiMediaSource.getMultiMediaSource(l);
                String string = mediaInfo.getName();
                if (string != null) {
                    string = string.trim();
                }
                int n2;
                boolean bl = ((n2 = mediaInfo.getFlags()) & 0x800) != 2048;
                boolean bl2 = (n2 & 1) != 1;
                boolean bl3 = (n2 & 0x40) == 64;
                boolean bl4 = (n2 & 0x20) == 32;
                boolean bl5 = (n2 & 4) == 4;
                boolean bl6 = (n2 & 0x800) == 2048;
                boolean bl7 = (n2 & 0x400) != 1024;
                MediaSlot.Flags flags = new MediaSlot.Flags(bl5, bl2, bl4, bl3, bl6, bl7);
                if (n3 > -1) {
                    MediaSlot mediaSlot = new MediaSlot();
                    if (!bl) {
                        mediaSlot.setUnreadable(l, l2);
                    } else {
                        block0 : switch (mediaInfo.getMediaType()) {
                            case 10: {
                                mediaSlot.setEmpty(l, l2);
                                break;
                            }
                            case 12: {
                                mediaSlot.setLoading(l, l2);
                                break;
                            }
                            case 15: {
                                mediaSlot.setUnsupported(l, l2, true);
                                break;
                            }
                            case 14: {
                                mediaSlot.setUnsupported(l, l2);
                                break;
                            }
                            case 0: 
                            case 11: {
                                mediaSlot.setUnreadable(l, l2);
                                break;
                            }
                            case 1: {
                                mediaSlot.setMedia(1, mediaInfo.getUniqueMediaID(), string, flags, l, l2);
                                break;
                            }
                            case 4: {
                                mediaSlot.setMedia(3, mediaInfo.getUniqueMediaID(), string, flags, l, l2);
                                break;
                            }
                            case 13: {
                                mediaSlot.setMedia(4, mediaInfo.getUniqueMediaID(), string, flags, l, l2);
                                break;
                            }
                            case 2: {
                                this.logger.main.log(1000000, 131887);
                            }
                            case 3: {
                                mediaSlot.setMedia(6, mediaInfo.getUniqueMediaID(), string, flags, l, l2);
                                break;
                            }
                            case 8: {
                                mediaSlot.setMedia(14, mediaInfo.getUniqueMediaID(), string, flags, l, l2);
                                break;
                            }
                            case 5: {
                                mediaSlot.setMedia(2, mediaInfo.getUniqueMediaID(), string, flags, l, l2);
                                break;
                            }
                            case 6: {
                                mediaSlot.setMedia(7, mediaInfo.getUniqueMediaID(), string, flags, l, l2);
                                break;
                            }
                            case 9: {
                                mediaSlot.setMedia(13, mediaInfo.getUniqueMediaID(), string, flags, l, l2);
                                if (n3 == 9 || n3 == 10) {
                                    mediaSlot.setStream();
                                }
                                break;
                            }
                            case 7: {
                                switch (n3) {
                                    case 5: {
                                        mediaSlot.setMedia(11, mediaInfo.getUniqueMediaID(), string, flags, l, l2);
                                        break block0;
                                    }
                                    case 6: {
                                        mediaSlot.setMedia(9, mediaInfo.getUniqueMediaID(), string, flags, l, l2);
                                        break block0;
                                    }
                                    case 7: {
                                        mediaSlot.setMedia(10, mediaInfo.getUniqueMediaID(), string, flags, l, l2);
                                        break block0;
                                    }
                                }
                                mediaSlot.setMedia(12, mediaInfo.getUniqueMediaID(), string, flags, l, l2);
                                break;
                            }
                            default: {
                                this.logger.dsi.log(10000, 131888, (long)mediaInfo.getMediaType());
                                mediaSlot.setEmpty(l, l2);
                            }
                        }
                    }
                    medias[n3].add(mediaSlot);
                    continue;
                }
                this.logger.dsi.log(10000, 131889, l);
            }
            for (n = 0; n < multiMediaSource.length; ++n) {
                if (multiMediaSource[n] != null) {
                    multiMediaSource[n].srcDSIListener.updateMediaList(mediaInfoArray, 1);
                }
            }
            this.mp.sourceCtrl.flushSourceListGroup();
        }

        public void updateCapabilities(Capabilities capabilities, int n) {
            AbstractMultiMediaSource abstractMultiMediaSource;
            if (!this.isBlockedByReset() && this.activeMMSource > -1 && (abstractMultiMediaSource = multiMediaSource[this.activeMMSource]) != null) {
                abstractMultiMediaSource.srcDSIListener.updateCapabilities(capabilities, n);
            }
        }

        public void updateBrowseMode(int n, int n2) {
            AbstractMultiMediaSource abstractMultiMediaSource;
            if (!this.isBlockedByReset() && this.activeMMSource > -1 && (abstractMultiMediaSource = multiMediaSource[this.activeMMSource]) != null) {
                abstractMultiMediaSource.srcDSIListener.updateBrowseMode(n, n2);
            }
        }

        public void updateContentFilter(boolean bl, int n) {
            AbstractMultiMediaSource abstractMultiMediaSource;
            if (!this.isBlockedByReset() && this.activeMMSource > -1 && (abstractMultiMediaSource = multiMediaSource[this.activeMMSource]) != null) {
                abstractMultiMediaSource.srcDSIListener.updateContentFilter(bl, n);
            }
        }

        public void updateActiveMedia(long l, long l2, int n) {
            this.logDSIEvent("active media update");
            if (this.isUpdateRelevant(14, n)) {
                AbstractMultiMediaSource abstractMultiMediaSource;
                changingMedia = false;
                this.mp.getModelBank().activeMediaChangingChoice.setStatus(1);
                this.activeMMSource = this.getMMSource(l);
                if (this.activeMMSource > -1 && (abstractMultiMediaSource = multiMediaSource[this.activeMMSource]) != null) {
                    abstractMultiMediaSource.srcDSIListener.updateActiveMedia(l, l2, n);
                }
            }
        }

        public void updateListSize(long l, int n) {
            long l2 = l & 0xFFFFFFFL;
            long l3 = l & 0xFFFFFFFFF0000000L;
            this.updateListSize(l2, (int)l3, n);
        }

        public void updateListSize(long l, int n, int n2) {
            AbstractMultiMediaSource abstractMultiMediaSource;
            if (!this.isBlockedByReset() && this.activeMMSource > -1 && (abstractMultiMediaSource = multiMediaSource[this.activeMMSource]) != null) {
                abstractMultiMediaSource.srcDSIListener.updateListSize(l, n2);
            }
        }

        public void responseList(ListEntry[] listEntryArray, int n) {
            AbstractMultiMediaSource abstractMultiMediaSource;
            if (!this.isBlockedByReset() && this.activeMMSource > -1 && (abstractMultiMediaSource = multiMediaSource[this.activeMMSource]) != null) {
                abstractMultiMediaSource.srcDSIListener.responseList(listEntryArray, n);
            }
        }

        public void updateBrowseFolder(ListEntry[] listEntryArray, int n) {
            AbstractMultiMediaSource abstractMultiMediaSource;
            if (!this.isBlockedByReset() && this.activeMMSource > -1 && (abstractMultiMediaSource = multiMediaSource[this.activeMMSource]) != null) {
                abstractMultiMediaSource.srcDSIListener.updateBrowseFolder(listEntryArray, n);
            }
        }

        public void updatePlaybackFolder(ListEntry[] listEntryArray, int n) {
            AbstractMultiMediaSource abstractMultiMediaSource;
            if (!this.isBlockedByReset() && this.activeMMSource > -1 && (abstractMultiMediaSource = multiMediaSource[this.activeMMSource]) != null) {
                abstractMultiMediaSource.srcDSIListener.updatePlaybackFolder(listEntryArray, n);
            }
        }

        public void responseDetailInfo(EntryInfo entryInfo) {
            AbstractMultiMediaSource abstractMultiMediaSource;
            if (!this.isBlockedByReset() && this.activeMMSource > -1 && (abstractMultiMediaSource = multiMediaSource[this.activeMMSource]) != null) {
                abstractMultiMediaSource.srcDSIListener.responseDetailInfo(entryInfo);
            }
        }

        public void responseRating(long l, long l2) {
            AbstractMultiMediaSource abstractMultiMediaSource;
            if (!this.isBlockedByReset() && this.activeMMSource > -1 && (abstractMultiMediaSource = multiMediaSource[this.activeMMSource]) != null) {
                abstractMultiMediaSource.srcDSIListener.responseRating(l, l2);
            }
        }

        public void responseFullyQualifiedName(long l, String string) {
            AbstractMultiMediaSource abstractMultiMediaSource;
            if (!this.isBlockedByReset() && this.activeMMSource > -1 && (abstractMultiMediaSource = multiMediaSource[this.activeMMSource]) != null) {
                abstractMultiMediaSource.srcDSIListener.responseFullyQualifiedName(l, string);
            }
        }

        public void updateLoaderState(int n, int n2) {
            AbstractMultiMediaSource abstractMultiMediaSource;
            if (!this.isBlockedByReset() && this.activeMMSource > -1 && (abstractMultiMediaSource = multiMediaSource[this.activeMMSource]) != null) {
                abstractMultiMediaSource.srcDSIListener.updateLoaderState(n, n2);
            }
        }

        public void updatePlaybackState(int n, int n2) {
            AbstractMultiMediaSource abstractMultiMediaSource;
            if (!this.isBlockedByReset() && this.activeMMSource > -1 && (abstractMultiMediaSource = multiMediaSource[this.activeMMSource]) != null) {
                this.mp.getAudioManager().updateVolumelockPlayState(n, n2);
                if (this.isUpdateRelevant(13, n2)) {
                    currentPlaybackState = n;
                } else {
                    currentPlaybackState = 0;
                }
                if (!changingMedia) {
                    abstractMultiMediaSource.srcDSIListener.updatePlaybackState(currentPlaybackState, 1);
                }
            }
        }

        public void updatePlayPosition(long l, int n, int n2, int n3) {
            this.updatePlayPosition(l, n, n3);
        }

        public void updatePlayPosition(long l, int n, int n2) {
            AbstractMultiMediaSource abstractMultiMediaSource;
            if (!this.isBlockedByReset() && this.activeMMSource > -1 && (abstractMultiMediaSource = multiMediaSource[this.activeMMSource]) != null) {
                this.mp.getAudioManager().updateVolumelockTimePos(n, n2);
                abstractMultiMediaSource.srcDSIListener.updatePlayPosition(l, n, n2);
            }
        }

        public void updatePlaybackModeList(PlaybackMode[] playbackModeArray, int n) {
            AbstractMultiMediaSource abstractMultiMediaSource;
            this.logDSIEvent("playback-mode list update");
            if (this.isUpdateRelevant(8, n)) {
                playbackModes = playbackModeArray;
            } else {
                playbackModes = new PlaybackMode[0];
            }
            if (this.activeMMSource > -1 && (abstractMultiMediaSource = multiMediaSource[this.activeMMSource]) != null) {
                abstractMultiMediaSource.srcDSIListener.updatePlaybackModeList(playbackModes, n);
            }
        }

        public void updatePlaybackMode(int n, int n2) {
            AbstractMultiMediaSource abstractMultiMediaSource;
            if (!this.isBlockedByReset() && this.activeMMSource > -1 && (abstractMultiMediaSource = multiMediaSource[this.activeMMSource]) != null) {
                abstractMultiMediaSource.srcDSIListener.updatePlaybackMode(n, n2);
            }
        }

        public void updatePreferredLanguage(String string, int n) {
            AbstractMultiMediaSource abstractMultiMediaSource;
            if (!this.isBlockedByReset() && this.activeMMSource > -1 && (abstractMultiMediaSource = multiMediaSource[this.activeMMSource]) != null) {
                abstractMultiMediaSource.srcDSIListener.updatePreferredLanguage(string, n);
            }
        }

        public void updateAudioStreamList(AudioStream[] audioStreamArray, int n) {
            AbstractMultiMediaSource abstractMultiMediaSource;
            if (!this.isBlockedByReset() && this.activeMMSource > -1 && (abstractMultiMediaSource = multiMediaSource[this.activeMMSource]) != null) {
                abstractMultiMediaSource.srcDSIListener.updateAudioStreamList(audioStreamArray, n);
            }
        }

        public void updateActiveAudioStream(long l, int n) {
            AbstractMultiMediaSource abstractMultiMediaSource;
            if (!this.isBlockedByReset() && this.activeMMSource > -1 && (abstractMultiMediaSource = multiMediaSource[this.activeMMSource]) != null) {
                abstractMultiMediaSource.srcDSIListener.updateActiveAudioStream(l, n);
            }
        }

        public void updateVideoFormat(long l, int n) {
            AbstractMultiMediaSource abstractMultiMediaSource;
            if (!this.isBlockedByReset() && this.activeMMSource > -1 && (abstractMultiMediaSource = multiMediaSource[this.activeMMSource]) != null) {
                abstractMultiMediaSource.srcDSIListener.updateVideoFormat(l, n);
            }
        }

        public void updateVideoNorm(int n, int n2) {
            AbstractMultiMediaSource abstractMultiMediaSource;
            if (!this.isBlockedByReset() && this.activeMMSource > -1 && (abstractMultiMediaSource = multiMediaSource[this.activeMMSource]) != null) {
                abstractMultiMediaSource.srcDSIListener.updateVideoNorm(n, n2);
            }
        }

        public void updateNumVideoAngles(long l, int n) {
            AbstractMultiMediaSource abstractMultiMediaSource;
            if (!this.isBlockedByReset() && this.activeMMSource > -1 && (abstractMultiMediaSource = multiMediaSource[this.activeMMSource]) != null) {
                abstractMultiMediaSource.srcDSIListener.updateNumVideoAngles(l, n);
            }
        }

        public void updateActiveVideoAngle(long l, int n) {
            AbstractMultiMediaSource abstractMultiMediaSource;
            if (!this.isBlockedByReset() && this.activeMMSource > -1 && (abstractMultiMediaSource = multiMediaSource[this.activeMMSource]) != null) {
                abstractMultiMediaSource.srcDSIListener.updateActiveVideoAngle(l, n);
            }
        }

        public void updateSubtitleList(long[] lArray, int n) {
            AbstractMultiMediaSource abstractMultiMediaSource;
            if (!this.isBlockedByReset() && this.activeMMSource > -1 && (abstractMultiMediaSource = multiMediaSource[this.activeMMSource]) != null) {
                abstractMultiMediaSource.srcDSIListener.updateSubtitleList(lArray, n);
            }
        }

        public void updateActiveSubtitle(long l, int n) {
            AbstractMultiMediaSource abstractMultiMediaSource;
            if (!this.isBlockedByReset() && this.activeMMSource > -1 && (abstractMultiMediaSource = multiMediaSource[this.activeMMSource]) != null) {
                abstractMultiMediaSource.srcDSIListener.updateActiveSubtitle(l, n);
            }
        }

        public void updateCmdBlockingMask(int n, int n2) {
            AbstractMultiMediaSource abstractMultiMediaSource;
            if (!this.isBlockedByReset() && this.activeMMSource > -1 && (abstractMultiMediaSource = multiMediaSource[this.activeMMSource]) != null) {
                abstractMultiMediaSource.srcDSIListener.updateCmdBlockingMask(n, n2);
            }
        }

        public void responseCmdBlocked(int n) {
            AbstractMultiMediaSource abstractMultiMediaSource;
            if (!this.isBlockedByReset() && this.activeMMSource > -1 && (abstractMultiMediaSource = multiMediaSource[this.activeMMSource]) != null) {
                abstractMultiMediaSource.srcDSIListener.responseCmdBlocked(n);
            }
        }

        public void updateParentalML(long l, int n) {
            AbstractMultiMediaSource abstractMultiMediaSource;
            if (!this.isBlockedByReset() && this.activeMMSource > -1 && (abstractMultiMediaSource = multiMediaSource[this.activeMMSource]) != null) {
                abstractMultiMediaSource.srcDSIListener.updateParentalML(l, n);
            }
        }

        public void responseTempPMLRequest(long l) {
            AbstractMultiMediaSource abstractMultiMediaSource;
            if (!this.isBlockedByReset() && this.activeMMSource > -1 && (abstractMultiMediaSource = multiMediaSource[this.activeMMSource]) != null) {
                abstractMultiMediaSource.srcDSIListener.responseTempPMLRequest(l);
            }
        }

        public void responseResetFactorySettings(int n, boolean bl) {
            if (n == 3) {
                if (this.tempDeviceList != null) {
                    this.processDeviceListUpdate(this.tempDeviceList);
                }
                if (this.tempMediaList != null) {
                    this.processMediaListUpdate(this.tempMediaList);
                }
            }
            this.tempDeviceList = null;
            this.tempMediaList = null;
            this.mp.factorySettings.responseResetFactorySettings(n, bl);
        }

        public void responseDvdEvent(int n) {
            AbstractMultiMediaSource abstractMultiMediaSource;
            if (!this.isBlockedByReset() && this.activeMMSource > -1 && (abstractMultiMediaSource = multiMediaSource[this.activeMMSource]) != null) {
                abstractMultiMediaSource.srcDSIListener.responseDvdEvent(n);
            }
        }

        public void updateSyncedFilesSinceActivation(long l, int n) {
            AbstractMultiMediaSource abstractMultiMediaSource;
            if (this.isBlockedByReset() || this.activeMMSource <= -1 || (abstractMultiMediaSource = multiMediaSource[this.activeMMSource]) != null) {
                // empty if block
            }
        }

        public void asyncException(int n, String string, int n2) {
            AbstractMultiMediaSource abstractMultiMediaSource;
            if (this.activeMMSource > -1 && (abstractMultiMediaSource = multiMediaSource[this.activeMMSource]) != null) {
                abstractMultiMediaSource.srcDSIListener.asyncException(n, string, n2);
            }
            if (n2 == 1017) {
                changingMedia = false;
                this.mp.getModelBank().activeMediaChangingChoice.setStatus(1);
            }
        }

        private void logDSIEvent(String string) {
            this.logger.dsi.log(10000000, 131890, (Object)string);
        }

        private boolean isUpdateRelevant(int n, int n2) {
            if (this.isBlockedByReset()) {
                this.logger.dsi.log(10000000, 131891, (long)n);
                return false;
            }
            switch (n2) {
                case 1: {
                    return true;
                }
                case 2: {
                    this.logger.dsi.log(10000000, 131892, (long)n);
                    return false;
                }
            }
            this.logger.dsi.log(10000, 131893, (long)n2, (long)n);
            this.logger.dsi.log(10000000, 131892, (long)n);
            return false;
        }

        private boolean isUpdateValid(int n, int n2) {
            switch (n2) {
                case 1: {
                    return true;
                }
                case 2: {
                    this.logger.dsi.log(10000000, 131892, (long)n);
                    return false;
                }
            }
            this.logger.dsi.log(10000, 131893, (long)n2, (long)n);
            this.logger.dsi.log(10000000, 131892, (long)n);
            return false;
        }

        private boolean isBlockedByReset() {
            return this.mp.factorySettings.isCompleteResetRunning();
        }

        private int getMMSource(final long n) {
            for (int i = 0; i < 11; ++i) {
                final List list = AbstractMultiMediaSource.devices[i];
                for (int size = list.size(), j = 0; j < size; ++j) {
                    if (((DeviceInfo)list.get(j)).getDeviceID() == n) {
                        return i;
                    }
                }
            }
            return -1;
        }
    }
}

