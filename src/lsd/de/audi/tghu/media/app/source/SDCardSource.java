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
import java.util.ArrayList;
import java.util.List;
import org.dsi.ifc.media.DeviceInfo;
import org.dsi.ifc.media.ListEntry;
import org.dsi.ifc.media.MediaInfo;
import de.audi.tghu.media.app.MediaModelBank;
import de.audi.tghu.media.app.AudioManager;
import de.audi.tghu.media.app.ContentManager;
import de.audi.tghu.media.app.Logger;
import de.audi.tghu.media.app.MediaSource;

public class SDCardSource
extends AbstractMultiMediaSource
implements MediaChanger {
    private static final int SK_LAST_ACTIVE_CARD = 0;
    private static final int AUDIO_CONNECTION = 20;
    private final int changerID = 5;
    private MediaChangerListener changerListener = null;
    private boolean readyToFadeIn = false;
    private List slotInfoList = new ArrayList();
    private int lastActiveCard = -1;
    private int activeCard = -1;

    public SDCardSource(MediaPlayer mediaPlayer) {
        super(mediaPlayer, 5, "SD-card");
        this.audioMgr.registerConnection(this.source, 20);
        this.lastActiveCard = this.mediaPlayer.getStorage().loadSetting(this, 0, -1);
        List list = this.getMediaList();
        if (list.size() > 0) {
            this.srcDSIListener.updateMediaList(null, 1);
        }
    }

    protected void initSourceDSIListener() {
        this.srcDSIListener = new SDCardDSIListener();
    }

    public int getActiveContentType() {
        return 1;
    }

    protected boolean activateDevice() {
        if (!this.isStartUpFinished()) {
            return false;
        }
        if (!this.slotInfoList.isEmpty()) {
            if (this.activeCard < 0) {
                if (this.isLoaded(this.lastActiveCard)) {
                    this.activeCard = this.lastActiveCard;
                    MediaSlot mediaSlot = (MediaSlot)this.slotInfoList.get(this.activeCard);
                    if (!mediaSlot.hasData()) {
                        int n = this.slots();
                        for (int i = 0; i < n; ++i) {
                            mediaSlot = (MediaSlot)this.slotInfoList.get(i);
                            if (!(!mediaSlot.isLoaded() || !mediaSlot.hasData())) {
                                this.setMedia(i);
                                break;
                            }
                        }
                    }
                } else {
                    int n2 = this.slots();
                    int n;
                    for (n = 0; n < n2; ++n) {
                        MediaSlot mediaSlot = (MediaSlot)this.slotInfoList.get(n);
                        if (!(!mediaSlot.isLoaded() || !mediaSlot.hasData())) {
                            this.setMedia(n);
                            break;
                        }
                    }
                    if (this.activeCard == -1) {
                        for (n = 0; n < n2; ++n) {
                            if (this.isLoaded(n)) {
                                this.setMedia(n);
                                break;
                            }
                        }
                    }
                }
            }
            if (this.activeCard >= 0) {
                long l2 = ((MediaSlot)this.slotInfoList.get(this.activeCard)).getDSDeviceID();
                long l = ((MediaSlot)this.slotInfoList.get(this.activeCard)).getDSMediaID();
                int n = ((MediaSlot)this.slotInfoList.get(this.activeCard)).getContentType();
                if (!this.requestSetActiveMedia(l2, l, n)) {
                    return false;
                }
                this.readyToFadeIn = false;
            }
        }
        return true;
    }

    public void establishAudio() {
        this.audioMgr.establishAudio(this.source, 20);
    }

    void fadeAudioIn() {
        if (this.audioMgr.isAudioEstablished(this.source)) {
            if (!this.mediaPlayer.isOn() && this.audioMgr.isAudioSuspended(this.source)) {
                this.logger.benchmark.log(100000, "[Startup] send audio-ready event for media (audio suspended)");
                ATIPServices.audioReady();
            } else if (!this.audioMgr.isAudioAudible(this.source)) {
                this.audioMgr.fadeIn(this.source, 20);
            }
        } else {
            this.establishAudio();
        }
    }

    public boolean isReadyToFadeIn() {
        return this.readyToFadeIn;
    }

    protected boolean isReadyToControl() {
        return this.activeCard > -1 && this.isLoaded(this.activeCard);
    }

    public int getChangerID() {
        return 5;
    }

    public int getDeviceMediaType() {
        return 3;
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
        this.logger.main.log(1000000, 131842, (Object)this.srcName, (long)n);
        if (!this.isValidSlot(n)) {
            this.logger.main.log(1000, 131843, (Object)this.srcName, (long)n);
            return false;
        }
        if (this.activeCard == n) {
            this.logger.main.log(1000000, 131844, (Object)this.srcName, (long)n);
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
        this.activeCard = n;
        this.setError(mediaSlot);
        this.setDataState(true, false);
        return true;
    }

    public int getActiveMedia() {
        if (this.activeCard < 0) {
            return 0;
        }
        return this.activeCard;
    }

    public void addListener(MediaChangerListener mediaChangerListener) {
        this.changerListener = mediaChangerListener;
        this.notifyChangerListener(this.slotInfoList);
    }

    public void removeListener(MediaChangerListener mediaChangerListener) {
        if (mediaChangerListener == this.changerListener) {
            this.changerListener = null;
        }
    }

    private void notifyChangerListener(List list) {
        if (this.changerListener != null) {
            this.changerListener.updateSlotInfo(5, list);
        }
    }

    private void notifyChangerListener(int n) {
        if (this.changerListener != null) {
            this.changerListener.updateActiveSlot(5, n);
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
        List list = this.getDeviceList();
        int n2 = list.size();
        int n3 = this.slots();
        int n4 = 0;
        int n;
        for (n = 0; n < n2; ++n) {
            DeviceInfo deviceInfo = (DeviceInfo)list.get(n);
            int n5 = deviceInfo.getNumSlots();
            if (n5 > -1) {
                n4 += n5;
                continue;
            }
            this.logger.dsi.log(10000, 131846, (Object)this.srcName, deviceInfo.getDeviceID(), (long)n5);
        }
        for (n = n3; n < n4; ++n) {
            this.slotInfoList.add(new MediaSlot());
        }
        for (n = n3; n > n4; --n) {
            this.slotInfoList.remove(this.slotInfoList.size() - 1);
        }
        this.setInitialised();
    }

    private boolean isValidSlot(int n) {
        return n >= 0 && n < this.slotInfoList.size();
    }

    private int getSlotIdx(final long n, final long n2) {
        for (int size = this.slotInfoList.size(), i = 0; i < size; ++i) {
            final MediaSlot mediaSlot = (MediaSlot)this.slotInfoList.get(i);
            if (mediaSlot.getDSDeviceID() == n && mediaSlot.getDSMediaID() == n2) {
                return i;
            }
        }
        return -1;
    }

    private void setError(MediaSlot mediaSlot) {
        if (mediaSlot == null) {
            this.setError(0);
        } else if (mediaSlot.isLoaded()) {
            if (!mediaSlot.hasPlayableData() && mediaSlot.isScanFinished()) {
                this.setError(5);
            } else {
                this.setError(0);
            }
            if (this.setScanState(mediaSlot.isScanFinished()) && this.isActive() && this.scanFinished && this.srcListener != null && this.trackListLength > 0L) {
                this.srcListener.updateListSize(this.trackListLength, 1);
            }
        }
    }

    protected class SDCardDSIListener
    extends AbstractMultiMediaSource.MultiMediaDSIListener {
        protected SDCardDSIListener() {
            super();
        }

        public void updateMediaList(MediaInfo[] mediaInfoArray, int n) {
            SDCardSource.this.logDSIEvent("media list update", false);
            if (this.devListChanged) {
                SDCardSource.this.reinitSlotData();
                this.devListChanged = false;
            }
            if (SDCardSource.this.slots() == 0) {
                return;
            }
            boolean bl2 = SDCardSource.this.isStartUpFinished();
            if (!bl2 && !SDCardSource.this.startupLoadingTimer.isRunning()) {
                SDCardSource.this.logger.main.log(1000000, 131851, (Object)SDCardSource.this.srcName);
                SDCardSource.this.startupLoadingTimer.restart();
            }
            List list = SDCardSource.this.getMediaList();
            int n6 = list.size();
            int n3 = 0;
            int n2 = 0;
            boolean bl = false;
            for (int i = 0; i < n6; ++i) {
                MediaSlot mediaSlot = (MediaSlot)list.get(i);
                int n4 = i;
                MediaSlot mediaSlot2 = (MediaSlot)SDCardSource.this.slotInfoList.get(n4);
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
                            case 9:
                            case 12: {
                                String string2 = mediaSlot.getMediaName();
                                if (string2 != null && string2.length() == 0) {
                                    string2 = null;
                                }
                                String string = mediaSlot.getMediaID();
                                if (string != null && string.length() == 0) {
                                    string = null;
                                }
                                SDCardSource.this.logger.dsi.log(100000000, 131852, (Object)SDCardSource.this.srcName, (Object)string, (long)n4);
                                mediaSlot2.setMedia(n7, string, string2, mediaSlot.getFlags(), mediaSlot.getDSDeviceID(), mediaSlot.getDSMediaID());
                                if (mediaSlot.isUnreadable()) {
                                    ++n2;
                                } else {
                                    ++n3;
                                }
                                break;
                            }
                            default: {
                                mediaSlot2.setUnreadable(mediaSlot.getDSDeviceID(), mediaSlot.getDSMediaID());
                                SDCardSource.this.logger.dsi.log(10000, 131853, (Object)SDCardSource.this.srcName, (long)mediaSlot.getContentType());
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
            for (int i = n6; i < SDCardSource.this.slots(); ++i) {
                MediaSlot mediaSlot = (MediaSlot)SDCardSource.this.slotInfoList.get(i);
                mediaSlot.setEmpty(0L, 0L);
            }
            if (SDCardSource.this.activeCard != -1) {
                SDCardSource.this.activeCard = SDCardSource.this.getSlotIdx(SDCardSource.this.activeDevice, AbstractMultiMediaSource.activeMedia);
                if (SDCardSource.this.activeCard != -1) {
                    MediaSlot mediaSlot3 = (MediaSlot)SDCardSource.this.slotInfoList.get(SDCardSource.this.activeCard);
                    SDCardSource.this.setError(mediaSlot3);
                    if (!mediaSlot3.hasData()) {
                        int n8 = SDCardSource.this.slots();
                        for (int n4 = 0; n4 < n8; ++n4) {
                            mediaSlot3 = (MediaSlot)SDCardSource.this.slotInfoList.get(n4);
                            if (mediaSlot3.isLoaded() && mediaSlot3.hasData()) {
                                SDCardSource.this.setMedia(n4);
                                break;
                            }
                        }
                    }
                } else if (SDCardSource.this.isActive()) {
                    bl = true;
                    SDCardSource.this.contentMgr.setMixState(false);
                }
            }
            if (SDCardSource.this.activeCard == -1) {
                if (SDCardSource.this.active) {
                    if (SDCardSource.this.isLoaded(SDCardSource.this.lastActiveCard)) {
                        bl2 = true;
                        SDCardSource.this.startupLoadingTimer.cancel();
                        SDCardSource.this.audioMgr.demute();
                        MediaSlot mediaSlot4 = (MediaSlot)SDCardSource.this.slotInfoList.get(SDCardSource.this.lastActiveCard);
                        if (mediaSlot4.hasData()) {
                            SDCardSource.this.setMedia(SDCardSource.this.lastActiveCard);
                        } else {
                            int n9 = SDCardSource.this.slots();
                            for (int n4 = 0; n4 < n9; ++n4) {
                                mediaSlot4 = (MediaSlot)SDCardSource.this.slotInfoList.get(n4);
                                if (mediaSlot4.isLoaded() && mediaSlot4.hasData()) {
                                    SDCardSource.this.setMedia(n4);
                                    break;
                                }
                            }
                            if (SDCardSource.this.activeCard == -1) {
                                SDCardSource.this.setMedia(SDCardSource.this.lastActiveCard);
                            }
                        }
                    } else if (!SDCardSource.this.startupLoadingTimer.isRunning() || SDCardSource.this.lastActiveCard == -1) {
                        int n11 = SDCardSource.this.slots();
                        int n10;
                        for (n10 = 0; n10 < n11; ++n10) {
                            MediaSlot mediaSlot5 = (MediaSlot)SDCardSource.this.slotInfoList.get(n10);
                            if (mediaSlot5.isLoaded() && mediaSlot5.hasData()) {
                                SDCardSource.this.setMedia(n10);
                                break;
                            }
                        }
                        if (SDCardSource.this.activeCard == -1) {
                            for (n10 = 0; n10 < n11; ++n10) {
                                if (SDCardSource.this.isLoaded(n10)) {
                                    SDCardSource.this.setMedia(n10);
                                    break;
                                }
                            }
                        }
                    }
                } else if (SDCardSource.this.startupLoadingTimer.isRunning() && (SDCardSource.this.lastActiveCard == -1 || SDCardSource.this.isLoaded(SDCardSource.this.lastActiveCard))) {
                    bl2 = true;
                    SDCardSource.this.startupLoadingTimer.cancel();
                }
            }
            if (SDCardSource.this.unreadableMedia != n2 || SDCardSource.this.loadedMedia != n3) {
                SDCardSource.this.unreadableMedia = n2;
                SDCardSource.this.loadedMedia = n3;
                SDCardSource.this.updateActiveMediaModel();
            }
            if (!SDCardSource.this.isLoaded()) {
                ((SDCardSource)SDCardSource.this).logger.main.log(1000000, 131837, (Object)SDCardSource.this.srcName);
                SDCardSource.this.setError(null);
                SDCardSource.this.activeCard = -1;
                SDCardSource.this.readyToFadeIn = false;
                if (SDCardSource.this.active) {
                    SDCardSource.this.audioMgr.releaseAudio(SDCardSource.this.source);
                }
                SDCardSource.this.updateActiveMediaModel();
                SDCardSource.this.flushActiveMediaGroup();
                SDCardSource.this.resetContentData();
                SDCardSource.this.disableContentControls();
            } else {
                SDCardSource.this.enableContentControls();
            }
            SDCardSource.this.notifyChangerListener(SDCardSource.this.slotInfoList);
            if (bl2) {
                SDCardSource.this.setStartUpFinished();
            }
            SDCardSource.this.flushActiveMediaGroup();
            if (SDCardSource.this.isActive() && bl && SDCardSource.this.activeCard == -1) {
                AbstractMultiMediaSource.changingMedia = false;
                ((SDCardSource)SDCardSource.this).modelBank.activeMediaChangingChoice.setStatus(1);
            }
            ((SDCardSource)SDCardSource.this).mediaPlayer.sourceCtrl.enableSchleuterSlideshow(!SDCardSource.this.isEmpty());
        }

        /*
         * WARNING - Removed try catching itself - possible behaviour change.
         */
        public void updateActiveMedia(long l, long l2, int n) {
            synchronized (SDCardSource.this.activateMutex) {
                SDCardSource.this.logDSIEvent("active media update", false);
                if (!SDCardSource.super.isInitialised()) {
                    return;
                }
                if (SDCardSource.this.isUpdateValid(17, n)) {
                    ((SDCardSource)SDCardSource.this).logger.dsi.log(100000000, 131838, (Object)SDCardSource.this.srcName, l, l2);
                    if (SDCardSource.this.activeDevice != l || AbstractMultiMediaSource.activeMedia != l2) {
                        SDCardSource.this.trackListLength = -1L;
                        SDCardSource.this.playingTrackID = 0L;
                        SDCardSource.this.playingTrackTime = 0;
                        SDCardSource.this.activeDevice = l;
                        AbstractMultiMediaSource.activeMedia = l2;
                    }
                    DeviceInfo deviceInfo = SDCardSource.this.getDeviceInfo(SDCardSource.this.activeDevice);
                    if (deviceInfo != null) {
                        int n3 = deviceInfo.getFlags();
                        SDCardSource.this.activeDeviceAvailable = (n3 & 8) != 8;
                    }
                    int n2 = SDCardSource.this.getSlotIdx(l, l2);
                    if (!SDCardSource.this.isValidSlot(n2)) {
                        ((SDCardSource)SDCardSource.this).logger.dsi.log(10000, 131854, (Object)SDCardSource.this.srcName, (long)n2);
                        return;
                    }
                    SDCardSource.this.notifyChangerListener(n2);
                    SDCardSource.this.activeCard = n2;
                    SDCardSource.this.updateActiveMediaModel();
                    MediaSlot mediaSlot = (MediaSlot)SDCardSource.this.slotInfoList.get(SDCardSource.this.activeCard);
                    SDCardSource.this.setError(mediaSlot);
                    if (SDCardSource.this.srcListener != null) {
                        SDCardSource.this.srcListener.updateActiveMedia(l, l2, n);
                    }
                    ((SDCardSource)SDCardSource.this).logger.main.log(1000000, 131855, (Object)SDCardSource.this.srcName, (long)SDCardSource.this.activeCard);
                    if (SDCardSource.this.activeCard > -1 && SDCardSource.this.activeCard != SDCardSource.this.lastActiveCard) {
                        SDCardSource.this.lastActiveCard = SDCardSource.this.activeCard;
                        SDCardSource.this.mediaPlayer.getStorage().storeSetting(SDCardSource.this, 0, SDCardSource.this.lastActiveCard);
                    }
                    SDCardSource.this.flushActiveMediaGroup();
                }
            }
        }

        public void responseList(ListEntry[] listEntryArray, int n) {
            if (SDCardSource.this.isDSIEventRelevant("track list update", false) && SDCardSource.this.srcListener != null && SDCardSource.this.isLoaded()) {
                SDCardSource.this.srcListener.responseList(listEntryArray, n);
            }
        }

        public void updateLoaderState(int n, int n2) {
            if (SDCardSource.this.isDSIUpdateRelevant("loader state update", false, 12, n2)) {
                ((SDCardSource)SDCardSource.this).logger.dsi.log(100000000, 131841, (Object)SDCardSource.this.srcName, (long)n);
            }
        }

        public void updatePlaybackState(int n, int n2) {
            if (SDCardSource.this.isDSIUpdateRelevant("playback state update", false, 13, n2)) {
                this.evaluatePlaybackState(n);
                if (SDCardSource.this.srcListener != null) {
                    SDCardSource.this.srcListener.updatePlaybackState(n, n2);
                }
                if (n != 2 && n != 0) {
                    SDCardSource.this.readyToFadeIn = true;
                    SDCardSource.this.fadeAudioIn();
                }
            }
        }
    }
}

