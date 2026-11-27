/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.source;

import de.audi.tghu.media.app.ATIPServices;
import de.audi.tghu.media.app.MediaChanger;
import de.audi.tghu.media.app.MediaChangerListener;
import de.audi.tghu.media.app.MediaPlayer;
import de.audi.tghu.media.app.MediaSlot;
import de.audi.tghu.media.app.source.AbstractMultiMediaSource;
import de.audi.tghu.media.app.video.VideoContent;
import java.util.ArrayList;
import java.util.List;
import org.dsi.ifc.base.DSIBase;
import org.dsi.ifc.media.DeviceInfo;
import org.dsi.ifc.media.ListEntry;
import org.dsi.ifc.media.MediaInfo;
import de.audi.tghu.media.app.AudioManager;
import de.audi.tghu.media.app.ContentManager;
import de.audi.tghu.media.app.Logger;
import de.audi.tghu.media.app.MediaSource;

public class DiscPlayerSource
extends AbstractMultiMediaSource
implements MediaChanger {
    private static final int SK_LAST_ACTIVE_DISC = 0;
    public final int AUDIO_CONNECTION_GENERIC;
    public final int AUDIO_CONNECTION_DATA;
    public final int AUDIO_CONNECTION_DVD;
    private static final int MAX_SLOTS = 12;
    private static final int DEFAULT_CONTENT = 0;
    private final int changerID;
    private final int devMediaType;
    private MediaChangerListener changerListener = null;
    private boolean readyToFadeIn = false;
    private List slotInfoList = new ArrayList();
    private int lastActiveDisc = -1;
    private int activeDisc = -1;
    private int activeContent = 0;

    public DiscPlayerSource(MediaPlayer mediaPlayer, int n, String string, int n2) {
        super(mediaPlayer, n, string);
        List list;
        this.changerID = n2;
        switch (n) {
            case 0: {
                this.AUDIO_CONNECTION_GENERIC = 18;
                this.AUDIO_CONNECTION_DATA = 20;
                this.AUDIO_CONNECTION_DVD = 19;
                this.audioMgr.registerConnection(this.source, this.AUDIO_CONNECTION_GENERIC);
                this.devMediaType = 1;
                break;
            }
            case 1: {
                this.AUDIO_CONNECTION_GENERIC = 22;
                this.AUDIO_CONNECTION_DATA = this.AUDIO_CONNECTION_GENERIC;
                this.AUDIO_CONNECTION_DVD = this.AUDIO_CONNECTION_GENERIC;
                this.audioMgr.registerConnection(this.source, this.AUDIO_CONNECTION_GENERIC);
                this.devMediaType = 1;
                break;
            }
            case 2: {
                this.AUDIO_CONNECTION_GENERIC = 18;
                this.AUDIO_CONNECTION_DATA = 20;
                this.AUDIO_CONNECTION_DVD = 19;
                this.audioMgr.registerConnection(this.source, this.AUDIO_CONNECTION_GENERIC);
                this.devMediaType = 2;
                break;
            }
            case 3: {
                this.AUDIO_CONNECTION_GENERIC = 23;
                this.AUDIO_CONNECTION_DATA = this.AUDIO_CONNECTION_GENERIC;
                this.AUDIO_CONNECTION_DVD = this.AUDIO_CONNECTION_GENERIC;
                this.audioMgr.registerConnection(this.source, this.AUDIO_CONNECTION_GENERIC);
                this.devMediaType = 2;
                break;
            }
            default: {
                throw new IllegalArgumentException("[MME MS] MS-" + this.source + " " + this.srcName + " is no valid disc player source");
            }
        }
        if (n != 1) {
            this.lastActiveDisc = this.mediaPlayer.getStorage().loadSetting(this, 0, -1);
        }
        if ((list = this.getMediaList()).size() > 0) {
            this.srcDSIListener.updateMediaList(null, 1);
        }
    }

    protected void initSourceDSIListener() {
        this.srcDSIListener = new DiscPlayerDSIListener();
    }

    public void registerSourceDSI(DSIBase dSIBase) throws IllegalArgumentException {
        super.registerSourceDSI(dSIBase);
        if (this.source == 2) {
            this.logger.main.log(1000000, "[MS %1] DiscPlayerSource.registerSourceDSI() --> restore PML", (Object)this.srcName);
            try {
                VideoContent videoContent = (VideoContent)this.mediaPlayer.getContentManager().getContent(4);
                videoContent.settings.childlock.restoreChildlockLevel(this.srcDSI);
            }
            catch (Exception exception) {
                this.logger.main.log(10000, "[MS %1] DiscPlayerSource.registerSourceDSI() --> restore PML FAILED", (Object)this.srcName, (Throwable)exception);
            }
        }
    }

    protected boolean changeActiveContentType(int n) {
        if (n != this.activeContent) {
            this.activeContent = n;
            this.contentTypeChanged();
            return true;
        }
        return false;
    }

    public int getActiveContentType() {
        return this.activeContent;
    }

    public void deactivate() {
        if (this.source == 1) {
            this.activeDisc = -1;
        }
        super.deactivate();
    }

    protected boolean activateDevice() {
        if (!this.slotInfoList.isEmpty()) {
            if (this.isLoaded()) {
                if (this.activeDisc < 0 && this.source != 1) {
                    if (this.isLoaded(this.lastActiveDisc)) {
                        this.activeDisc = this.lastActiveDisc;
                    } else {
                        int n = this.slots();
                        for (int i = 0; i < n; ++i) {
                            if (this.isLoaded(i)) {
                                this.activeDisc = i;
                                break;
                            }
                        }
                    }
                }
                if (this.activeDisc >= 0) {
                    long l2 = ((MediaSlot)this.slotInfoList.get(this.activeDisc)).getDSDeviceID();
                    long l = ((MediaSlot)this.slotInfoList.get(this.activeDisc)).getDSMediaID();
                    int n = ((MediaSlot)this.slotInfoList.get(this.activeDisc)).getContentType();
                    if (!this.requestSetActiveMedia(l2, l, n)) {
                        return false;
                    }
                    this.readyToFadeIn = false;
                } else if (this.source == 1) {
                    long l = ((MediaSlot)this.slotInfoList.get(0)).getDSDeviceID();
                    if (!this.requestSetActiveMedia(l, 0L, 0)) {
                        return false;
                    }
                    this.readyToFadeIn = false;
                }
            } else if (this.source == 1) {
                long l = ((MediaSlot)this.slotInfoList.get(0)).getDSDeviceID();
                if (!this.requestSetActiveMedia(l, 0L, 0)) {
                    return false;
                }
                this.readyToFadeIn = false;
            }
        }
        return true;
    }

    public void establishAudio() {
        switch (this.getActiveContentType()) {
            case 1: {
                this.audioMgr.establishAudio(this.source, this.AUDIO_CONNECTION_DATA);
                break;
            }
            case 3: 
            case 4: {
                this.audioMgr.establishAudio(this.source, this.AUDIO_CONNECTION_DVD);
                break;
            }
            case 0: 
            default: {
                this.audioMgr.establishAudio(this.source, this.AUDIO_CONNECTION_GENERIC);
            }
        }
    }

    void fadeAudioIn() {
        if (this.audioMgr.isAudioEstablished(this.source)) {
            if (!this.mediaPlayer.isOn() && this.audioMgr.isAudioSuspended(this.source)) {
                this.logger.benchmark.log(100000, "[Startup] send audio-ready event for media (audio suspended)");
                ATIPServices.audioReady();
            } else if (!this.audioMgr.isAudioAudible(this.source)) {
                switch (this.getActiveContentType()) {
                    case 1: {
                        this.audioMgr.fadeIn(this.source, this.AUDIO_CONNECTION_DATA);
                        break;
                    }
                    case 3: 
                    case 4: {
                        this.audioMgr.fadeIn(this.source, this.AUDIO_CONNECTION_DVD);
                        break;
                    }
                    case 0: 
                    default: {
                        this.audioMgr.fadeIn(this.source, this.AUDIO_CONNECTION_GENERIC);
                        break;
                    }
                }
            }
        } else {
            this.establishAudio();
        }
    }

    public boolean isReadyToFadeIn() {
        return this.readyToFadeIn;
    }

    protected boolean isReadyToControl() {
        this.logger.main.log(100000000, 131904);
        return this.activeDisc > -1 && this.isLoaded(this.activeDisc);
    }

    public int getChangerID() {
        return this.changerID;
    }

    public int getDeviceMediaType() {
        return this.devMediaType;
    }

    public int slots() {
        return this.slotInfoList.size();
    }

    public boolean isLoaded(int n) {
        if (this.isValidSlot(n)) {
            return ((MediaSlot)this.slotInfoList.get(n)).isLoaded();
        }
        return false;
    }

    public boolean isLoaded() {
        boolean bl = false;
        int n = this.slots();
        for (int i = 0; i < n; ++i) {
            bl |= this.isLoaded(i);
        }
        return bl;
    }

    public boolean isLoading(int n) {
        if (this.isValidSlot(n)) {
            return ((MediaSlot)this.slotInfoList.get(n)).isLoading();
        }
        return false;
    }

    public boolean isLoading() {
        boolean bl = false;
        int n = this.slots();
        for (int i = 0; i < n; ++i) {
            bl |= this.isLoading(i);
        }
        return bl;
    }

    public boolean isEmpty(int n) {
        if (this.isValidSlot(n)) {
            return ((MediaSlot)this.slotInfoList.get(n)).isEmpty();
        }
        return false;
    }

    public boolean isEmpty() {
        boolean b = true;
        for (int slots = this.slots(), i = 0; i < slots; ++i) {
            b &= this.isEmpty(i);
        }
        return b;
    }

    public int getMediaType(int n) {
        if (this.isLoaded(n)) {
            return ((MediaSlot)this.slotInfoList.get(n)).getMediaType();
        }
        return 0;
    }

    public String getMediaID(int n) {
        if (this.isLoaded(n)) {
            return ((MediaSlot)this.slotInfoList.get(n)).getMediaID();
        }
        return null;
    }

    public String getMediaName(int n) {
        if (this.isLoaded(n)) {
            return ((MediaSlot)this.slotInfoList.get(n)).getMediaName();
        }
        return "";
    }

    public boolean setMedia(int n) {
        this.logger.main.log(1000000, 131905, (Object)this.srcName, (long)n);
        if (!this.isValidSlot(n)) {
            this.logger.main.log(1000, 131843, (Object)this.srcName, (long)n);
            return false;
        }
        if (this.activeDisc == n) {
            this.logger.main.log(1000000, 131906, (Object)this.srcName, (long)n);
            return true;
        }
        if (!this.isInitialised()) {
            return false;
        }
        if (!this.isLoaded(n)) {
            this.logger.main.log(1000000, 131836, (Object)this.srcName, (long)n);
            return false;
        }
        MediaSlot mediaSlot = (MediaSlot)this.slotInfoList.get(n);
        long l = mediaSlot.getDSDeviceID();
        long l2 = mediaSlot.getDSMediaID();
        int n2 = mediaSlot.getContentType();
        if (this.active) {
            if (!this.requestSetActiveMedia(l, l2, n2)) {
                return false;
            }
            this.readyToFadeIn = false;
        }
        this.activeDisc = n;
        this.changeActiveContentType(n2);
        this.setError(mediaSlot);
        this.setDataState(true, false);
        return true;
    }

    public int getActiveMedia() {
        if (this.lastActiveDisc < 0) {
            return 0;
        }
        return this.lastActiveDisc;
    }

    public void addListener(MediaChangerListener mediaChangerListener) {
        this.changerListener = mediaChangerListener;
        this.changerListener.updateSlotInfo(this.changerID, this.slotInfoList);
    }

    public void removeListener(MediaChangerListener mediaChangerListener) {
        if (mediaChangerListener == this.changerListener) {
            this.changerListener = null;
        }
    }

    private void notifyChangerListener(List list) {
        if (this.changerListener != null) {
            this.changerListener.updateSlotInfo(this.changerID, list);
        }
    }

    private void notifyChangerListener(int n) {
        if (this.changerListener != null) {
            this.changerListener.updateActiveSlot(this.changerID, n);
        }
    }

    public boolean isInitialised() {
        if (!super.isInitialised()) {
            return false;
        }
        if (this.slots() < 1) {
            this.logger.main.log(100000, 131845, (Object)this.srcName);
            return false;
        }
        return true;
    }

    private void reinitSlotData() {
        final List deviceList = this.getDeviceList();
        final int size = deviceList.size();
        final int slots = this.slots();
        int n = 0;
        for (int i = 0; i < size; ++i) {
            final DeviceInfo deviceInfo = (DeviceInfo)deviceList.get(i);
            final int numSlots = deviceInfo.getNumSlots();
            if (numSlots > 12) {
                super.logger.dsi.log(10000, 131907, super.srcName, deviceInfo.getDeviceID(), numSlots);
            }
            else if (numSlots > 0) {
                n += numSlots;
            }
            else {
                super.logger.dsi.log(10000, 131846, super.srcName, deviceInfo.getDeviceID(), numSlots);
            }
        }
        for (int j = slots; j < n; ++j) {
            this.slotInfoList.add(new MediaSlot());
        }
        for (int k = slots; k > n; --k) {
            this.slotInfoList.remove(this.slotInfoList.size() - 1);
        }
        this.setInitialised();
    }

    private boolean isValidSlot(int n) {
        return n >= 0 && n < this.slotInfoList.size();
    }

    private int getSlotIdx(final long n, final long n2) {
        for (int slots = this.slots(), i = 0; i < slots; ++i) {
            final MediaSlot mediaSlot = (MediaSlot)this.slotInfoList.get(i);
            if (mediaSlot.getDSDeviceID() == n && (mediaSlot.getDSMediaID() == n2 || n2 == 0L)) {
                return i;
            }
        }
        return -1;
    }

    private void setError(MediaSlot mediaSlot) {
        this.logger.main.log(100000000, "[MS %1] DiscPlayerSource.setError() %2", (Object)this.srcName, (Object)mediaSlot);
        if (mediaSlot == null) {
            this.setBlockedByPM(2);
            this.setError(0);
        } else if (mediaSlot.isEmpty()) {
            this.setBlockedByPM(2);
            this.setError(0);
        } else if (mediaSlot.isLoading()) {
            this.setBlockedByPM(2);
            this.setError(0);
        } else if (mediaSlot.isUnreadable()) {
            this.setError(8);
        } else if (mediaSlot.isLoaded()) {
            this.logger.main.log(1000000, "[MS %1] DiscPlayerSource.setError() loaded:true activeContent:%2", (Object)this.srcName, (long)this.activeContent);
            if (!mediaSlot.hasPlayableData() && mediaSlot.isScanFinished()) {
                this.setError(5);
            } else if (mediaSlot.hasWrongRegionCode()) {
                this.setError(1);
            } else if (mediaSlot.isPMLBlocked()) {
                this.logger.main.log(1000000, "[MS %1] DiscPlayerSource.setError( PMLBlocked )", (Object)this.srcName);
                this.setBlockedByPM(1);
            } else if (this.isBlockedByTmpPMRequest()) {
                this.setBlockedByPM(0);
            } else {
                this.setError(0);
            }
            if (this.setScanState(mediaSlot.isScanFinished()) && this.isActive() && this.scanFinished && this.srcListener != null && this.trackListLength > 0L) {
                this.srcListener.updateListSize(this.trackListLength, 1);
            }
        }
    }

    private boolean isBlockedByTmpPMRequest() {
        VideoContent videoContent;
        if (this.getActiveContentType() == 4 && (videoContent = (VideoContent)this.mediaPlayer.getContentManager().getContent(4)) != null) {
            return videoContent.pmHandler.getBlockedBy() == 0;
        }
        return false;
    }

    private void setBlockedByPM(int n) {
        VideoContent videoContent;
        if (this.devMediaType == 2 && (videoContent = (VideoContent)this.mediaPlayer.getContentManager().getContent(4)) != null) {
            videoContent.pmHandler.setBlockedByPM(n);
        }
    }

    protected class DiscPlayerDSIListener
    extends AbstractMultiMediaSource.MultiMediaDSIListener {
        protected DiscPlayerDSIListener() {
            super();
        }

        public void updateMediaList(MediaInfo[] mediaInfoArray, int n) {
            DiscPlayerSource.this.logDSIEvent("media list update", false);
            boolean bl2 = false;
            if (this.devListChanged) {
                bl2 = DiscPlayerSource.this.slots() == 0;
                DiscPlayerSource.this.reinitSlotData();
                bl2 = bl2 && DiscPlayerSource.this.slots() > 0;
                this.devListChanged = false;
            }
            if (DiscPlayerSource.this.slots() == 0 && !DiscPlayerSource.this.isStartUpFinished()) {
                return;
            }
            boolean bl = DiscPlayerSource.this.isStartUpFinished();
            if (!bl && !DiscPlayerSource.this.startupLoadingTimer.isRunning()) {
                DiscPlayerSource.this.logger.main.log(1000000, 131851, (Object)DiscPlayerSource.this.srcName);
                DiscPlayerSource.this.startupLoadingTimer.restart();
            }
            int n3 = 0;
            int n2 = 0;
            if (DiscPlayerSource.this.slots() != 0) {
                List list = DiscPlayerSource.this.getMediaList();
                int n4 = list.size();
                for (int i = 0; i < n4; ++i) {
                    MediaSlot mediaSlot = (MediaSlot)list.get(i);
                    int n6 = i;
                    MediaSlot mediaSlot2 = (MediaSlot)DiscPlayerSource.this.slotInfoList.get(n6);
                    switch (mediaSlot.getState()) {
                        case 3:
                        case 4: {
                            mediaSlot2.setUnreadable(mediaSlot.getDSDeviceID(), mediaSlot.getDSMediaID());
                            ++n2;
                            break;
                        }
                        case 2: {
                            int n7 = mediaSlot.getMediaType();
                            switch (n7) {
                                case 3:
                                case 4:
                                case 5:
                                case 6: {
                                    if (DiscPlayerSource.this.mediaPlayer.getConfiguration().isBasicVariant()) {
                                        mediaSlot2.setUnreadable(mediaSlot.getDSDeviceID(), mediaSlot.getDSMediaID());
                                        ++n2;
                                        break;
                                    }
                                }
                                case 2:
                                case 7:
                                case 12: {
                                    if ((DiscPlayerSource.this.source == 2 || DiscPlayerSource.this.source == 0) && DiscPlayerSource.this.mediaPlayer.getConfiguration().isBasicCD()) {
                                        mediaSlot2.setUnreadable(mediaSlot.getDSDeviceID(), mediaSlot.getDSMediaID());
                                        ++n2;
                                        break;
                                    }
                                }
                                case 1: {
                                    String string2 = mediaSlot.getMediaName();
                                    if (string2 != null && string2.equals("ExtCDC")) {
                                        string2 = null;
                                    }
                                    if (string2 != null && string2.length() == 0) {
                                        string2 = null;
                                    }
                                    String string = mediaSlot.getMediaID();
                                    if (string != null && string.length() == 0) {
                                        string = null;
                                    }
                                    DiscPlayerSource.this.logger.dsi.log(100000000, 131908, (Object)DiscPlayerSource.this.srcName, (Object)string, (long)n6);
                                    mediaSlot2.setMedia(n7, string, string2, mediaSlot.getFlags(), mediaSlot.getDSDeviceID(), mediaSlot.getDSMediaID());
                                    if (n6 == DiscPlayerSource.this.activeDisc) {
                                        DiscPlayerSource.this.changeActiveContentType(mediaSlot.getContentType());
                                    }
                                    if (mediaSlot.isUnreadable()) {
                                        ++n2;
                                    } else {
                                        ++n3;
                                    }
                                    break;
                                }
                                default: {
                                    mediaSlot2.setUnreadable(mediaSlot.getDSDeviceID(), mediaSlot.getDSMediaID());
                                    DiscPlayerSource.this.logger.dsi.log(10000, 131909, (Object)DiscPlayerSource.this.srcName, (long)mediaSlot.getContentType());
                                    ++n2;
                                }
                            }
                            break;
                        }
                        case 1: {
                            mediaSlot2.setLoading(mediaSlot.getDSDeviceID(), mediaSlot.getDSMediaID());
                            break;
                        }
                        case 0:
                        default: {
                            mediaSlot2.setEmpty(mediaSlot.getDSDeviceID(), mediaSlot.getDSMediaID());
                        }
                    }
                }
                for (int i = n4; i < DiscPlayerSource.this.slots(); ++i) {
                    MediaSlot mediaSlot = (MediaSlot)DiscPlayerSource.this.slotInfoList.get(i);
                    mediaSlot.setEmpty(0L, 0L);
                }
            }
            DiscPlayerSource.this.notifyChangerListener(DiscPlayerSource.this.slotInfoList);
            if (DiscPlayerSource.this.activeDisc != -1) {
                DiscPlayerSource.this.activeDisc = DiscPlayerSource.this.getSlotIdx(DiscPlayerSource.this.activeDevice, AbstractMultiMediaSource.activeMedia);
                if (DiscPlayerSource.this.isLoaded(DiscPlayerSource.this.activeDisc)) {
                    MediaSlot mediaSlot = (MediaSlot)DiscPlayerSource.this.slotInfoList.get(DiscPlayerSource.this.activeDisc);
                    DiscPlayerSource.this.setError(mediaSlot);
                } else {
                    if (DiscPlayerSource.this.isActive()) {
                        DiscPlayerSource.this.contentMgr.setMixState(false);
                    }
                    if (!DiscPlayerSource.this.isLoading(DiscPlayerSource.this.activeDisc)) {
                        DiscPlayerSource.this.activeDisc = -1;
                    }
                }
            }
            if (DiscPlayerSource.this.activeDisc == -1) {
                if (DiscPlayerSource.this.active) {
                    if (DiscPlayerSource.this.source != 1) {
                        if (DiscPlayerSource.this.isLoaded(DiscPlayerSource.this.lastActiveDisc)) {
                            bl = true;
                            DiscPlayerSource.this.startupLoadingTimer.cancel();
                            DiscPlayerSource.this.audioMgr.demute();
                            DiscPlayerSource.this.setMedia(DiscPlayerSource.this.lastActiveDisc);
                            DiscPlayerSource.this.changeActiveContentType(((MediaSlot)DiscPlayerSource.this.slotInfoList.get(DiscPlayerSource.this.lastActiveDisc)).getContentType());
                        } else {
                            int n8 = DiscPlayerSource.this.slots();
                            for (int i = 0; i < n8; ++i) {
                                if (DiscPlayerSource.this.isLoaded(i)) {
                                    bl = true;
                                    DiscPlayerSource.this.startupLoadingTimer.cancel();
                                    DiscPlayerSource.this.audioMgr.demute();
                                    DiscPlayerSource.this.setMedia(i);
                                    DiscPlayerSource.this.changeActiveContentType(((MediaSlot)DiscPlayerSource.this.slotInfoList.get(i)).getContentType());
                                    break;
                                }
                            }
                        }
                    } else if (bl2) {
                        long l = ((MediaSlot)DiscPlayerSource.this.slotInfoList.get(0)).getDSDeviceID();
                        if (DiscPlayerSource.this.requestSetActiveMedia(l, 0L, 0)) {
                            DiscPlayerSource.this.readyToFadeIn = false;
                        }
                    }
                } else if (DiscPlayerSource.this.source != 1) {
                    if (DiscPlayerSource.this.startupLoadingTimer.isRunning() && (DiscPlayerSource.this.lastActiveDisc == -1 || DiscPlayerSource.this.isLoaded(DiscPlayerSource.this.lastActiveDisc))) {
                        bl = true;
                        DiscPlayerSource.this.startupLoadingTimer.cancel();
                    }
                } else if (DiscPlayerSource.this.loadedMedia + DiscPlayerSource.this.unreadableMedia > 0) {
                    bl = true;
                    DiscPlayerSource.this.startupLoadingTimer.cancel();
                }
            }
            if (DiscPlayerSource.this.unreadableMedia != n2 || DiscPlayerSource.this.loadedMedia != n3) {
                DiscPlayerSource.this.unreadableMedia = n2;
                DiscPlayerSource.this.loadedMedia = n3;
                DiscPlayerSource.this.updateActiveMediaModel();
            }
            if (!DiscPlayerSource.this.isLoaded()) {
                ((DiscPlayerSource)DiscPlayerSource.this).logger.main.log(1000000, 131837, (Object)DiscPlayerSource.this.srcName);
                DiscPlayerSource.this.setError(null);
                if (!DiscPlayerSource.this.isLoading(DiscPlayerSource.this.activeDisc)) {
                    DiscPlayerSource.this.activeDisc = -1;
                }
                DiscPlayerSource.this.readyToFadeIn = false;
                DiscPlayerSource.this.updateActiveMediaModel();
                DiscPlayerSource.this.flushActiveMediaGroup();
                DiscPlayerSource.this.resetContentData();
                DiscPlayerSource.this.disableContentControls();
                if (!DiscPlayerSource.this.changeActiveContentType(0) && DiscPlayerSource.this.active) {
                    DiscPlayerSource.this.audioMgr.releaseAudio(DiscPlayerSource.this.source);
                }
            } else {
                DiscPlayerSource.this.enableContentControls();
            }
            DiscPlayerSource.this.flushActiveMediaGroup();
            if (bl) {
                DiscPlayerSource.this.setStartUpFinished();
            }
        }

        /*
         * WARNING - Removed try catching itself - possible behaviour change.
         */
        public void updateActiveMedia(long l, long l2, int n) {
            synchronized (DiscPlayerSource.this.activateMutex) {
                DiscPlayerSource.this.logDSIEvent("active media update", false);
                if (!DiscPlayerSource.super.isInitialised()) {
                    return;
                }
                if (DiscPlayerSource.this.isUpdateValid(14, n)) {
                    ((DiscPlayerSource)DiscPlayerSource.this).logger.dsi.log(100000000, 131838, (Object)DiscPlayerSource.this.srcName, l, l2);
                    DeviceInfo deviceInfo = DiscPlayerSource.this.getDeviceInfo(DiscPlayerSource.this.activeDevice);
                    if (deviceInfo != null) {
                        int n3 = deviceInfo.getFlags();
                        DiscPlayerSource.this.activeDeviceAvailable = (n3 & 8) != 8;
                    }
                    int n2 = DiscPlayerSource.this.getSlotIdx(l, l2);
                    if (!DiscPlayerSource.this.isValidSlot(n2)) {
                        ((DiscPlayerSource)DiscPlayerSource.this).logger.dsi.log(10000, 131839, (Object)DiscPlayerSource.this.srcName, l, l2);
                        return;
                    }
                    MediaSlot mediaSlot = (MediaSlot)DiscPlayerSource.this.slotInfoList.get(n2);
                    boolean bl = false;
                    if (DiscPlayerSource.this.activeDevice != mediaSlot.getDSDeviceID() || AbstractMultiMediaSource.activeMedia != mediaSlot.getDSMediaID()) {
                        bl = true;
                        DiscPlayerSource.this.audioMgr.demute();
                        DiscPlayerSource.this.trackListLength = -1L;
                        DiscPlayerSource.this.playingTrackID = 0L;
                        DiscPlayerSource.this.playingTrackTime = 0;
                        DiscPlayerSource.this.activeDevice = mediaSlot.getDSDeviceID();
                        AbstractMultiMediaSource.activeMedia = mediaSlot.getDSMediaID();
                        if (DiscPlayerSource.this.active) {
                            DiscPlayerSource.this.mediaPlayer.getContentManager().setMixState(false);
                        }
                    }
                    DiscPlayerSource.this.notifyChangerListener(n2);
                    DiscPlayerSource.this.activeDisc = n2;
                    ((DiscPlayerSource)DiscPlayerSource.this).logger.main.log(1000000, 131910, (Object)DiscPlayerSource.this.srcName, (long)DiscPlayerSource.this.activeDisc);
                    if (DiscPlayerSource.this.activeDisc > -1 && DiscPlayerSource.this.activeDisc != DiscPlayerSource.this.lastActiveDisc) {
                        DiscPlayerSource.this.lastActiveDisc = DiscPlayerSource.this.activeDisc;
                        DiscPlayerSource.this.mediaPlayer.getStorage().storeSetting(DiscPlayerSource.this, 0, DiscPlayerSource.this.lastActiveDisc);
                    }
                    DiscPlayerSource.this.updateActiveMediaModel();
                    DiscPlayerSource.this.setError(mediaSlot);
                    if (mediaSlot.isLoaded() && DiscPlayerSource.this.changeActiveContentType(mediaSlot.getContentType())) {
                        DiscPlayerSource.this.enableContentControls();
                    } else if (DiscPlayerSource.this.srcListener != null && bl) {
                        DiscPlayerSource.this.srcListener.updateActiveMedia(DiscPlayerSource.this.activeDevice, AbstractMultiMediaSource.activeMedia, n);
                    }
                    DiscPlayerSource.this.flushActiveMediaGroup();
                }
            }
        }

        public void responseList(ListEntry[] listEntryArray, int n) {
            if (DiscPlayerSource.this.isDSIEventRelevant("track list update", false) && DiscPlayerSource.this.srcListener != null && DiscPlayerSource.this.isLoaded()) {
                DiscPlayerSource.this.srcListener.responseList(listEntryArray, n);
            }
        }

        public void updateLoaderState(int n, int n2) {
            if (DiscPlayerSource.this.isDSIUpdateRelevant("loader state update", false, 12, n2)) {
                ((DiscPlayerSource)DiscPlayerSource.this).logger.dsi.log(100000000, 131841, (Object)DiscPlayerSource.this.srcName, (long)n);
                switch (n) {
                    case -1: {
                        DiscPlayerSource.this.loadingMedia = false;
                        DiscPlayerSource.this.updateActiveMediaModel();
                        DiscPlayerSource.this.flushActiveMediaGroup();
                        break;
                    }
                    case 2: {
                        DiscPlayerSource.this.loadingMedia = false;
                        DiscPlayerSource.this.updateActiveMediaModel();
                        DiscPlayerSource.this.flushActiveMediaGroup();
                        break;
                    }
                    case 1: {
                        DiscPlayerSource.this.loadingMedia = true;
                        DiscPlayerSource.this.setDataState(true, false);
                        DiscPlayerSource.this.flushActiveMediaGroup();
                        DiscPlayerSource.this.resetContentData();
                        break;
                    }
                    default: {
                        ((DiscPlayerSource)DiscPlayerSource.this).logger.dsi.log(10000, 131911, (long)n);
                        return;
                    }
                }
            }
        }

        public void updatePlaybackState(int n, int n2) {
            if (DiscPlayerSource.this.isDSIUpdateRelevant("playback state update", false, 13, n2)) {
                this.evaluatePlaybackState(n);
                if (DiscPlayerSource.this.srcListener != null) {
                    DiscPlayerSource.this.srcListener.updatePlaybackState(n, n2);
                }
                if (n != 2 && n != 0) {
                    DiscPlayerSource.this.readyToFadeIn = true;
                    DiscPlayerSource.this.fadeAudioIn();
                }
            }
        }
    }
}

