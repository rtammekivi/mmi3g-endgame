/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.source;

import de.audi.tghu.fwhmi.AndroidAutoLink;
import de.audi.tghu.media.app.ATIPServices;
import de.audi.tghu.media.app.MediaChanger;
import de.audi.tghu.media.app.MediaChangerListener;
import de.audi.tghu.media.app.MediaPlayer;
import de.audi.tghu.media.app.MediaSlot;
import de.audi.tghu.media.app.SourceController;
import de.audi.tghu.media.app.source.AbstractMultiMediaSource;
import java.util.ArrayList;
import java.util.List;
import org.dsi.ifc.media.DeviceInfo;
import org.dsi.ifc.media.ListEntry;
import org.dsi.ifc.media.MediaInfo;
import de.audi.tghu.media.app.AudioManager;
import de.audi.tghu.media.app.ContentManager;
import de.audi.tghu.media.app.Logger;
import de.audi.tghu.media.app.MediaContent;
import de.audi.tghu.media.app.audiostream.AudioStreamContent;

public class ExternalSource
extends AbstractMultiMediaSource
implements MediaChanger {
    private final int AUDIO_CONNECTION_GENERIC;
    private final int AUDIO_CONNECTION_DATA;
    private final int changerID;
    private final int mediaType;
    private final int DEFAULT_CONTENT;
    private MediaChangerListener changerListener = null;
    private boolean readyToFadeIn = false;
    private List extDeviceInfoList = new ArrayList();
    private int activeExtDevice = -1;
    private int activeContent;
    static boolean a2dpConnected = true;

    public ExternalSource(MediaPlayer mediaPlayer, int n, String string, int n2) {
        super(mediaPlayer, n, string);
        this.changerID = n2;
        switch (n) {
            case 9: {
                this.AUDIO_CONNECTION_GENERIC = 16;
                this.AUDIO_CONNECTION_DATA = 17;
                this.audioMgr.registerConnection(this.source, this.AUDIO_CONNECTION_GENERIC);
                this.DEFAULT_CONTENT = 7;
                this.mediaType = 5;
                break;
            }
            case 10: {
                this.AUDIO_CONNECTION_GENERIC = 20;
                this.AUDIO_CONNECTION_DATA = this.AUDIO_CONNECTION_GENERIC;
                this.audioMgr.registerConnection(this.source, this.AUDIO_CONNECTION_GENERIC);
                this.DEFAULT_CONTENT = 1;
                this.mediaType = 4;
                break;
            }
            case 11: {
                this.AUDIO_CONNECTION_GENERIC = 20;
                this.AUDIO_CONNECTION_DATA = this.AUDIO_CONNECTION_GENERIC;
                this.audioMgr.registerConnection(this.source, this.AUDIO_CONNECTION_GENERIC);
                this.DEFAULT_CONTENT = 1;
                this.mediaType = 6;
                break;
            }
            case 12: {
                this.AUDIO_CONNECTION_GENERIC = 20;
                this.AUDIO_CONNECTION_DATA = this.AUDIO_CONNECTION_GENERIC;
                this.audioMgr.registerConnection(this.source, this.AUDIO_CONNECTION_GENERIC);
                this.DEFAULT_CONTENT = 1;
                this.mediaType = 7;
                break;
            }
            default: {
                throw new IllegalArgumentException("[MME MS] MS-" + this.source + " " + this.srcName + " is no valid external source");
            }
        }
        this.activeContent = this.DEFAULT_CONTENT;
        List list = this.getMediaList();
        if (list.size() > 0) {
            this.srcDSIListener.updateMediaList(null, 1);
        }
    }

    public static boolean isA2dpConnected() {
        return a2dpConnected;
    }

    void updateA2dpConnection() {
        if (this.source != 11) {
            return;
        }
        AndroidAutoLink.note("source: Bluetooth audio " + (a2dpConnected ? "connected, its row can be selected" : "not connected, its row shows no device"));
        MediaContent mediaContent = this.contentMgr.getContent(7);
        if (mediaContent instanceof AudioStreamContent) {
            ((AudioStreamContent)mediaContent).updateA2dpConnection(a2dpConnected);
        }
        this.notifyChangerListener(this.extDeviceInfoList);
        this.mediaPlayer.sourceCtrl.flushSourceListGroup();
    }

    protected void initSourceDSIListener() {
        this.srcDSIListener = new ExtDSIListener();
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

    protected boolean audioIndependent() {
        return super.audioIndependent() || this.source == 12 && SourceController.startsAhead();
    }

    protected boolean activateDevice() {
        if (!this.extDeviceInfoList.isEmpty() && this.isLoaded()) {
            if (this.activeExtDevice < 0) {
                this.activeExtDevice = 0;
            }
            long l2 = ((MediaSlot)this.extDeviceInfoList.get(this.activeExtDevice)).getDSDeviceID();
            long l = ((MediaSlot)this.extDeviceInfoList.get(this.activeExtDevice)).getDSMediaID();
            int n = ((MediaSlot)this.extDeviceInfoList.get(this.activeExtDevice)).getContentType();
            if (!this.requestSetActiveMedia(l2, l, n)) {
                return false;
            }
            this.readyToFadeIn = false;
        }
        return true;
    }

    public boolean isInitialised() {
        if (this.srcDSI == null) {
            this.logger.main.log(100000, 131832, (Object)this.srcName);
            return false;
        }
        return true;
    }

    public void establishAudio() {
        switch (this.getActiveContentType()) {
            case 1: {
                this.audioMgr.establishAudio(this.source, this.AUDIO_CONNECTION_DATA);
                break;
            }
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
        return this.activeExtDevice > -1 && this.isLoaded(this.activeExtDevice);
    }

    public int getChangerID() {
        return this.changerID;
    }

    public int getDeviceMediaType() {
        return this.mediaType;
    }

    public int slots() {
        return this.extDeviceInfoList.size();
    }

    public boolean isLoaded(int n) {
        if (this.isValidSlot(n)) {
            return ((MediaSlot)this.extDeviceInfoList.get(n)).isLoaded();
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
            return ((MediaSlot)this.extDeviceInfoList.get(n)).isEmpty();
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
            return ((MediaSlot)this.extDeviceInfoList.get(n)).getMediaType();
        }
        return 0;
    }

    public String getMediaID(int n) {
        if (this.isLoaded(n)) {
            return ((MediaSlot)this.extDeviceInfoList.get(n)).getMediaID();
        }
        return null;
    }

    public String getMediaName(int n) {
        if (this.isLoaded(n)) {
            return ((MediaSlot)this.extDeviceInfoList.get(n)).getMediaName();
        }
        return "";
    }

    public boolean setMedia(int n) {
        this.logger.main.log(1000000, "[MS %1] change to device (d%2)", (Object)this.srcName, (long)n);
        if (!this.isValidSlot(n)) {
            this.logger.main.log(1000, 131834, (Object)this.srcName, (long)n);
            return false;
        }
        if (this.activeExtDevice == n) {
            this.logger.main.log(1000000, 131835, (Object)this.srcName, (long)n);
            return true;
        }
        if (!this.isInitialised()) {
            return false;
        }
        if (!this.isLoaded(n)) {
            this.logger.main.log(1000000, 131836, (Object)this.srcName, (long)n);
            return false;
        }
        MediaSlot mediaSlot = (MediaSlot)this.extDeviceInfoList.get(n);
        long l = mediaSlot.getDSDeviceID();
        long l2 = mediaSlot.getDSMediaID();
        int n2 = mediaSlot.getContentType();
        if (this.active) {
            if (!this.requestSetActiveMedia(l, l2, n2)) {
                return false;
            }
            this.readyToFadeIn = false;
        }
        this.activeExtDevice = n;
        this.setError(mediaSlot);
        if (n2 != 7) {
            this.setDataState(true, false);
        }
        this.changeActiveContentType(n2);
        return true;
    }

    public int getActiveMedia() {
        return this.activeExtDevice;
    }

    public void addListener(MediaChangerListener mediaChangerListener) {
        this.changerListener = mediaChangerListener;
        this.changerListener.updateSlotInfo(this.changerID, this.extDeviceInfoList);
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

    private boolean isValidSlot(int n) {
        return n >= 0 && n < this.extDeviceInfoList.size();
    }

    private int getDeviceIdx(final long n, final long n2) {
        for (int size = this.extDeviceInfoList.size(), i = 0; i < size; ++i) {
            final MediaSlot mediaSlot = (MediaSlot)this.extDeviceInfoList.get(i);
            if (mediaSlot.getDSDeviceID() == n && mediaSlot.getDSMediaID() == n2) {
                return i;
            }
        }
        return -1;
    }

    private void setError(final MediaSlot mediaSlot) {
        if (mediaSlot == null) {
            this.setError(0);
        }
        else if (mediaSlot.isUnsupported()) {
            if (mediaSlot.getFlags().needsOvercurrent()) {
                this.setError(9);
            }
            else {
                this.setError(7);
            }
        }
        else if (mediaSlot.isLoaded()) {
            final boolean b = mediaSlot.getContentType() == 7;
            if (!mediaSlot.hasPlayableData() && mediaSlot.isScanFinished() && !b) {
                this.setError(5);
            }
            else {
                this.setError(0);
            }
            if (this.setScanState(mediaSlot.isScanFinished()) && this.isActive() && super.scanFinished && super.srcListener != null && super.trackListLength > 0L) {
                super.srcListener.updateListSize(super.trackListLength, 1);
            }
        }
    }

    private class ExtDSIListener
    extends AbstractMultiMediaSource.MultiMediaDSIListener {
        private ExtDSIListener() {
            super();
        }

        public void updateMediaList(MediaInfo[] mediaInfoArray, int n) {
            ExternalSource.this.logDSIEvent("media list update", false);
            boolean bl;
            if (!(bl = ExternalSource.this.isStartUpFinished()) && !ExternalSource.this.startupLoadingTimer.isRunning()) {
                ((ExternalSource)ExternalSource.this).logger.main.log(1000000, 131851, (Object)ExternalSource.this.srcName);
                ExternalSource.this.startupLoadingTimer.restart();
            }
            List list = ExternalSource.this.getMediaList();
            int n3 = list.size();
            int n4 = 0;
            int n5 = 0;
            ExternalSource.this.extDeviceInfoList.clear();
            for (int n2 = 0; n2 < n3; ++n2) {
                MediaSlot mediaSlot = (MediaSlot)list.get(n2);
                switch (mediaSlot.getState()) {
                    case 4:
                        ++n5;
                        ExternalSource.this.extDeviceInfoList.add(mediaSlot);
                        break;
                    case 3:
                        ++n5;
                        ExternalSource.this.extDeviceInfoList.add(mediaSlot);
                        break;
                    case 2:
                        if (ExternalSource.this.source != 11 && ExternalSource.this.source != 12 && !ExternalSource.this.mediaPlayer.getConfiguration().isAMIEnabled() && mediaSlot.getMediaType() == 13) {
                            MediaSlot mediaSlot2 = new MediaSlot();
                            mediaSlot2.setUnreadable(mediaSlot.getDSDeviceID(), mediaSlot.getDSMediaID());
                            ++n5;
                            mediaSlot = mediaSlot2;
                        } else if (mediaSlot.isUnreadable()) {
                            ++n5;
                        } else {
                            ++n4;
                        }
                        ExternalSource.this.extDeviceInfoList.add(mediaSlot);
                        break;
                    case 1:
                        ExternalSource.this.extDeviceInfoList.add(mediaSlot);
                        break;
                    case 0:
                }
            }
            for (int n2 = n3; n2 < ExternalSource.this.slots(); ++n2) {
                MediaSlot mediaSlot = (MediaSlot)ExternalSource.this.extDeviceInfoList.get(n2);
                mediaSlot.setEmpty(0L, 0L);
            }
            if ((ExternalSource.this.source == 11 || ExternalSource.this.source == 12) && ExternalSource.this.extDeviceInfoList.isEmpty()) {
                MediaSlot mediaSlot3 = new MediaSlot();
                mediaSlot3.setEmpty(0L, 0L);
                ExternalSource.this.extDeviceInfoList.add(mediaSlot3);
            }
            if (ExternalSource.this.unreadableMedia != n5 || ExternalSource.this.loadedMedia != n4) {
                ExternalSource.this.unreadableMedia = n5;
                ExternalSource.this.loadedMedia = n4;
            }
            if (ExternalSource.this.isLoaded()) {
                boolean bl2 = false;
                if (ExternalSource.this.activeExtDevice >= 0) {
                    ExternalSource.this.activeExtDevice = ExternalSource.this.getDeviceIdx(ExternalSource.this.activeDevice, AbstractMultiMediaSource.activeMedia);
                    if (ExternalSource.this.activeExtDevice >= 0) {
                        MediaSlot mediaSlot = (MediaSlot)ExternalSource.this.extDeviceInfoList.get(ExternalSource.this.activeExtDevice);
                        ExternalSource.this.setError(mediaSlot);
                    } else {
                        if (ExternalSource.this.isActive()) {
                            ExternalSource.this.contentMgr.setMixState(false);
                        }
                        bl2 = true;
                    }
                }
                if (ExternalSource.this.activeExtDevice == -1 && ExternalSource.this.active) {
                    bl = true;
                    ExternalSource.this.startupLoadingTimer.cancel();
                    if (!bl2 && ExternalSource.this.isActive()) {
                        ExternalSource.this.audioMgr.demute();
                    }
                    int n6 = ExternalSource.this.activeContent;
                    ExternalSource.this.setMedia(0);
                    if ((ExternalSource.this.source == 11 || ExternalSource.this.source == 12) && n6 == ExternalSource.this.activeContent) {
                        ExternalSource.this.contentTypeChanged();
                    }
                } else if (ExternalSource.this.startupLoadingTimer.isRunning()) {
                    bl = true;
                    ExternalSource.this.startupLoadingTimer.cancel();
                }
                ExternalSource.this.enableContentControls();
            } else {
                if (ExternalSource.this.isEmpty()) {
                    ((ExternalSource)ExternalSource.this).logger.main.log(1000000, 131837, (Object)ExternalSource.this.srcName);
                    ExternalSource.this.setError(null);
                    if (ExternalSource.this.isActive()) {
                        ExternalSource.this.contentMgr.setMixState(false);
                    }
                } else if (ExternalSource.this.unreadableMedia > 0) {
                    bl = true;
                    ExternalSource.this.startupLoadingTimer.cancel();
                    MediaSlot mediaSlot4 = (MediaSlot)ExternalSource.this.extDeviceInfoList.get(0);
                    ExternalSource.this.setError(mediaSlot4);
                }
                ExternalSource.this.activeExtDevice = -1;
                ExternalSource.this.readyToFadeIn = false;
                if (!ExternalSource.this.changeActiveContentType(ExternalSource.this.DEFAULT_CONTENT) && ExternalSource.this.active) {
                    ExternalSource.this.audioMgr.releaseAudio(ExternalSource.this.source);
                }
                ExternalSource.this.updateActiveMediaModel();
                ExternalSource.this.flushActiveMediaGroup();
                ExternalSource.this.resetContentData();
                ExternalSource.this.disableContentControls();
            }
            ExternalSource.this.notifyChangerListener(ExternalSource.this.extDeviceInfoList);
            ExternalSource.this.updateActiveMediaModel();
            ExternalSource.this.flushActiveMediaGroup();
            ExternalSource.this.setInitialised();
            if (bl) {
                ExternalSource.this.setStartUpFinished();
            }
        }

        /*
         * WARNING - Removed try catching itself - possible behaviour change.
         */
        public void updateActiveMedia(long l, long l2, int n) {
            synchronized (ExternalSource.this.activateMutex) {
                ExternalSource.this.logDSIEvent("active media update", false);
                if (!ExternalSource.super.isInitialised()) {
                    return;
                }
                if (ExternalSource.this.isUpdateValid(17, n)) {
                    ((ExternalSource)ExternalSource.this).logger.dsi.log(100000000, 131838, (Object)ExternalSource.this.srcName, l, l2);
                    if (ExternalSource.this.activeDevice != l || AbstractMultiMediaSource.activeMedia != l2) {
                        ExternalSource.this.trackListLength = -1L;
                        ExternalSource.this.playingTrackID = 0L;
                        ExternalSource.this.playingTrackTime = 0;
                        ExternalSource.this.activeDevice = l;
                        AbstractMultiMediaSource.activeMedia = l2;
                    }
                    DeviceInfo deviceInfo = ExternalSource.this.getDeviceInfo(ExternalSource.this.activeDevice);
                    if (deviceInfo != null) {
                        int n3 = deviceInfo.getFlags();
                        ExternalSource.this.activeDeviceAvailable = (n3 & 8) != 8;
                    }
                    int n2 = ExternalSource.this.getDeviceIdx(l, l2);
                    if (!ExternalSource.this.isValidSlot(n2)) {
                        ((ExternalSource)ExternalSource.this).logger.dsi.log(10000, 131839, (Object)ExternalSource.this.srcName, l, l2);
                        return;
                    }
                    ExternalSource.this.activeExtDevice = n2;
                    ExternalSource.this.notifyChangerListener(n2);
                    ExternalSource.this.updateActiveMediaModel();
                    MediaSlot mediaSlot = (MediaSlot)ExternalSource.this.extDeviceInfoList.get(ExternalSource.this.activeExtDevice);
                    ExternalSource.this.setError(mediaSlot);
                    if ((ExternalSource.this.source == 11 || ExternalSource.this.source == 12) && ExternalSource.this.isActive() && ExternalSource.this.getError() == 0 && ExternalSource.this.audioMgr.isMuted()) {
                        ExternalSource.this.audioMgr.demute();
                    }
                    if (!ExternalSource.this.changeActiveContentType(mediaSlot.getContentType()) && ExternalSource.this.srcListener != null) {
                        ExternalSource.this.srcListener.updateActiveMedia(l, l2, n);
                    }
                    if (ExternalSource.this.srcListener != null) {
                        ExternalSource.this.srcListener.updateActiveMedia(l, l2, n);
                    }
                    if (!(ExternalSource.this.isEmpty() || ExternalSource.this.getActiveContentType() != 7 && ExternalSource.this.getActiveContentType() != 9)) {
                        ExternalSource.this.readyToFadeIn = true;
                        ExternalSource.this.fadeAudioIn();
                    }
                    ((ExternalSource)ExternalSource.this).logger.main.log(1000000, 131840, (Object)ExternalSource.this.srcName, (long)ExternalSource.this.activeExtDevice);
                    ExternalSource.this.flushActiveMediaGroup();
                }
            }
        }

        public void responseList(ListEntry[] listEntryArray, int n) {
            if (ExternalSource.this.isDSIEventRelevant("track list update", false) && ExternalSource.this.srcListener != null && ExternalSource.this.isLoaded()) {
                ExternalSource.this.srcListener.responseList(listEntryArray, n);
            }
        }

        public void updateLoaderState(int n, int n2) {
            if (ExternalSource.this.isDSIUpdateRelevant("loader state update", false, 12, n2)) {
                ((ExternalSource)ExternalSource.this).logger.dsi.log(100000000, 131841, (Object)ExternalSource.this.srcName, (long)n);
            }
        }

        public void updatePlaybackState(int n, int n2) {
            if (ExternalSource.this.isDSIUpdateRelevant("playback state update", false, 13, n2)) {
                this.evaluatePlaybackState(n);
                if (ExternalSource.this.srcListener != null) {
                    ExternalSource.this.srcListener.updatePlaybackState(n, n2);
                }
                if (n != 2 && n != 0) {
                    ExternalSource.this.readyToFadeIn = true;
                    ExternalSource.this.fadeAudioIn();
                }
            }
        }
    }
}

