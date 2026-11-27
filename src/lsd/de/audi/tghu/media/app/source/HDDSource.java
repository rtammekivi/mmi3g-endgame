// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.media.app.source;

import java.util.List;
import de.audi.tghu.media.app.AudioManager;
import de.audi.tghu.media.app.Logger;
import de.audi.tghu.media.app.ATIPServices;
import org.dsi.ifc.media.DSIMediaListener;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.media.MediaInfo;
import de.audi.tghu.media.app.MediaPlayer;
import org.dsi.ifc.media.ListEntry;
import de.audi.tghu.media.app.MediaSlot;
import de.audi.tghu.media.app.source.AbstractMultiMediaSource;

public class HDDSource extends AbstractMultiMediaSource
{
    private static final int AUDIO_CONNECTION = 20;
    private boolean readyToFadeIn;
    private MediaSlot hddMedia;
    private boolean deletionRunning;
    private ListEntry[] lastFolder;
    
    public HDDSource(final MediaPlayer mediaPlayer) {
        super(mediaPlayer, 6, "Jukebox");
        this.readyToFadeIn = false;
        this.deletionRunning = false;
        this.lastFolder = null;
        super.loadedMedia = 1;
        super.audioMgr.registerConnection(super.source, 20);
        List list = this.getMediaList();
        if (list.size() > 0) {
            super.srcDSIListener.updateMediaList(null, 1);
        }
    }
    
    protected void initSourceDSIListener() {
        super.srcDSIListener = new HDDDSIListener();
    }
    
    public void setSourceListener(final DSIListener dsiListener) {
        try {
            super.srcListener = (DSIMediaListener)dsiListener;
        }
        catch (final ClassCastException ex) {
            throw new IllegalArgumentException("DSIMediaListener required");
        }
        if (AbstractMultiMediaSource.changingMedia || this.deletionRunning) {
            super.srcListener.updatePlaybackState(2, 1);
        }
        else {
            super.srcListener.updatePlaybackState(AbstractMultiMediaSource.currentPlaybackState, 1);
        }
        if (super.trackListLength > -1L) {
            super.srcListener.updateListSize(super.trackListLength, 1);
        }
        super.srcListener.updatePlaybackModeList(AbstractMultiMediaSource.playbackModes, 1);
        if (super.playingTrackID != 0L) {
            super.srcListener.updatePlayPosition(super.playingTrackID, super.playingTrackTime, 1);
        }
    }
    
    public int getActiveContentType() {
        return 1;
    }
    
    protected boolean activateDevice() {
        final long dsDeviceID = this.hddMedia.getDSDeviceID();
        final long dsMediaID = this.hddMedia.getDSMediaID();
        final int contentType = this.hddMedia.getContentType();
        synchronized (this) {
            if (!this.requestSetActiveMedia(dsDeviceID, dsMediaID, contentType)) {
                return false;
            }
            this.lastFolder = null;
            this.setDataState(true, false);
        }
        this.readyToFadeIn = false;
        return true;
    }
    
    public void deactivate() {
        super.deactivate();
        this.lastFolder = null;
    }
    
    public void establishAudio() {
        super.audioMgr.establishAudio(super.source, 20);
    }
    
    void fadeAudioIn() {
        if (super.audioMgr.isAudioEstablished(super.source)) {
            if (!super.mediaPlayer.isOn() && super.audioMgr.isAudioSuspended(super.source)) {
                super.logger.benchmark.log(100000, "[Startup] send audio-ready event for media (audio suspended)");
                ATIPServices.audioReady();
            }
            else if (!super.audioMgr.isAudioAudible(super.source)) {
                super.audioMgr.fadeIn(super.source, 20);
            }
        }
        else {
            this.establishAudio();
        }
    }
    
    public boolean isReadyToFadeIn() {
        return this.readyToFadeIn;
    }
    
    public boolean isInitialised() {
        return super.isInitialised() && this.hddMedia != null;
    }
    
    public void deletionStarted() {
        this.deletionRunning = true;
        this.stop();
        this.setError(this.hddMedia);
        if (super.srcListener != null) {
            super.srcListener.updatePlaybackState(2, 1);
        }
        this.flushActiveMediaGroup();
    }
    
    public void deletionFinished() {
        if (this.deletionRunning) {
            this.deletionRunning = false;
            this.setError(this.hddMedia);
            int n = 2;
            switch (AbstractMultiMediaSource.currentPlaybackState) {
                case 1: 
                case 3: 
                case 4: 
                case 5: 
                case 6: 
                case 7: 
                case 8: 
                case 9: 
                case 10: 
                case 11: 
                case 12: {
                    n = 1;
                    break;
                }
                case 0: 
                case 2: {
                    n = 2;
                    break;
                }
                default: {
                    this.logger.dsi.log(10000, 131879, (Object)this.srcName, (long)AbstractMultiMediaSource.currentPlaybackState);
                    return;
                }
            }
            if (this.srcListener != null) {
                this.srcListener.updatePlaybackState(n, 1);
            }
            this.flushActiveMediaGroup();
        }
    }
    
    private void setError(final MediaSlot mediaSlot) {
        if (this.deletionRunning) {
            this.setError(6);
        }
        else if (mediaSlot == null) {
            this.setError(0);
        }
        else if (mediaSlot.isUnreadable()) {
            this.setError(8);
        }
        else if (mediaSlot.isLoaded()) {
            if (!mediaSlot.hasPlayableData() && mediaSlot.isScanFinished()) {
                this.setError(5);
                this.resetContentData();
                this.readyToFadeIn = false;
                if (this.isActive() && super.audioMgr.isAudioEstablished(super.source)) {
                    super.audioMgr.releaseAudio(super.source);
                }
            }
            else {
                boolean b = false;
                if (this.getError() == 5) {
                    b = true;
                    this.setDataState(true, false);
                }
                this.setError(0);
                this.readyToFadeIn = true;
                if (this.isActive()) {
                    if (b && super.srcListener != null && this.lastFolder != null) {
                        super.srcListener.updateBrowseFolder(this.lastFolder, 1);
                    }
                    this.fadeAudioIn();
                }
            }
            if (this.setScanState(mediaSlot.isScanFinished()) && this.isActive() && super.scanFinished && super.srcListener != null && super.trackListLength > 0L) {
                super.srcListener.updateListSize(super.trackListLength, 1);
            }
        }
    }
    
    private class HDDDSIListener extends MultiMediaDSIListener
    {
        public void updateMediaList(final MediaInfo[] array, final int n) {
            HDDSource.this.logDSIEvent("media list update", false);
            boolean startUpFinished = HDDSource.this.isStartUpFinished();
            if (!startUpFinished && !HDDSource.this.startupLoadingTimer.isRunning()) {
                HDDSource.this.logger.main.log(1000000, 131851, HDDSource.this.srcName);
                HDDSource.this.startupLoadingTimer.restart();
            }
            final List mediaList = HDDSource.this.getMediaList();
            final int size = mediaList.size();
            MediaSlot mediaSlot = null;
            for (int i = 0; i < size; ++i) {
                MediaSlot mediaSlot2 = (MediaSlot)mediaList.get(i);
                if (mediaSlot2.isLoaded()) {
                    mediaSlot = mediaSlot2;
                    break;
                }
            }
            if (mediaSlot != null) {
                synchronized (HDDSource.this.activateMutex) {
                    if (HDDSource.this.isActive() && HDDSource.this.hddMedia != null && (!HDDSource.this.hddMedia.isLoaded() || HDDSource.this.hddMedia.getDSDeviceID() != mediaSlot.getDSDeviceID() || HDDSource.this.hddMedia.getDSMediaID() != mediaSlot.getDSMediaID())) {
                        HDDSource.this.hddMedia = mediaSlot;
                        HDDSource.this.activateDevice();
                    }
                }
                HDDSource.this.hddMedia = mediaSlot;
                HDDSource.this.setError(HDDSource.this.hddMedia);
                HDDSource.this.startupLoadingTimer.cancel();
                HDDSource.this.setStartUpFinished();
            }
            else if (HDDSource.this.hddMedia != null) {
                HDDSource.this.hddMedia.setEmpty(HDDSource.this.hddMedia.getDSDeviceID(), HDDSource.this.hddMedia.getDSMediaID());
                HDDSource.this.setError(HDDSource.this.hddMedia);
            }
            if (mediaList.size() > 0) {
                HDDSource.this.setInitialised();
            }
            HDDSource.this.flushActiveMediaGroup();
        }
        
        public void updatePlaybackState(final int n, final int n2) {
            if (HDDSource.this.isDSIUpdateRelevant("playback state update", false, 13, n2)) {
                HDDSource.this.logger.dsi.log(100000000, 131877, HDDSource.this.srcName, n);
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
                        if (HDDSource.this.deletionRunning) {
                            HDDSource.this.logger.main.log(1000000, 131912, HDDSource.this.srcName);
                            HDDSource.this.pause();
                            break;
                        }
                        if ((!HDDSource.this.audioMgr.isAudioEstablished(HDDSource.this.source) || HDDSource.this.audioMgr.isAudioSuspended(HDDSource.this.source)) && !AbstractMultiMediaSource.AUDIO_INDEPENDENT) {
                            HDDSource.this.logger.main.log(1000000, 131878, HDDSource.this.srcName);
                            HDDSource.this.pause();
                            break;
                        }
                        break;
                    }
                    default: {
                        HDDSource.this.logger.dsi.log(10000, 131879, HDDSource.this.srcName, n);
                        return;
                    }
                }
                if (HDDSource.this.srcListener != null) {
                    if (HDDSource.this.deletionRunning) {
                        HDDSource.this.srcListener.updatePlaybackState(2, 1);
                    }
                    else {
                        HDDSource.this.srcListener.updatePlaybackState(n, n2);
                    }
                }
                if (n != 2 && n != 0 && HDDSource.this.getError() != 5) {
                    HDDSource.this.readyToFadeIn = true;
                    HDDSource.this.fadeAudioIn();
                }
            }
        }
        
        public void updateBrowseFolder(final ListEntry[] array, final int n) {
            if (HDDSource.this.isDSIUpdateRelevant("active browsing-folder update", false, 16, n)) {
                HDDSource.this.lastFolder = array;
                if (HDDSource.this.srcListener != null) {
                    HDDSource.this.srcListener.updateBrowseFolder(array, n);
                }
            }
        }
    }
}
