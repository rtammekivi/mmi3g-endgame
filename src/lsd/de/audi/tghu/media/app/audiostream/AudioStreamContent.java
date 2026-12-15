// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.media.app.audiostream;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.media.EntryInfo;
import org.dsi.ifc.media.ListEntry;
import de.audi.tghu.media.app.ATIPServices;
import de.audi.atip.hmi.model.ButtonListener;
import de.audi.tghu.media.app.MediaSource;
import de.audi.tghu.media.app.MediaPlayer;
import de.audi.tghu.media.app.content.AbstractMultiMediaContent;

public class AudioStreamContent extends AbstractMultiMediaContent
{
    private static final int BLUETOOTH = 11;
    private static final int TEXT_EXTERNAL_SOURCE = 27193;
    private final ButtonListener btKeys = new BtKeys();
    private String trackTitle = "";
    private int trackDuration;
    private int trackPosition;
    private int progressMax = -1;
    private int progressValue = -1;
    private int durationChecks;
    private int durationCheckPos;
    private boolean a2dpConnected = true;
    
    public AudioStreamContent(final MediaPlayer mediaPlayer) {
        super(mediaPlayer, 7, "audio stream", true);
        super.sourceListener = new SourceListener();
    }
    
    private boolean isBluetooth() {
        return super.source == BLUETOOTH;
    }
    
    public void initSettings() {
    }
    
    public void resetSettings() {
    }
    
    public void resetData() {
    }
    
    public void activate(final MediaSource mediaSource) {
        super.activate(mediaSource);
        super.mediaSrc.setDataState(false, true);
        super.modelBank.controlsEnabledChoice.setValue(0);
        super.controlsEnabled = this.isBluetooth();
        this.showTrack(null, null, null, 0L);
        if (this.isBluetooth() && this.a2dpConnected) {
            this.play();
            this.requestTrack();
        }
    }

    public void updateA2dpConnection(final boolean connected) {
        if (connected == this.a2dpConnected) {
            return;
        }
        this.a2dpConnected = connected;
        super.logger.main.log(1000000, "[MC audio stream] A2DP connected %1", connected);
        if (!this.isBluetooth()) {
            return;
        }
        this.trackPosition = 0;
        this.durationChecks = 0;
        this.durationCheckPos = -1;
        this.showTrack(null, null, null, 0L);
        if (connected) {
            this.play();
            this.requestTrack();
        }
    }

    private void requestTrack() {
        if (super.sourceDSI == null || !this.a2dpConnected) {
            return;
        }
        try {
            super.sourceDSI.requestDetailInfo(super.currentTrackID);
        }
        catch (DSINonFatalException ex) {
            super.logger.dsi.log(10000, 131699, (Object)super.CONTENT_NAME, (Throwable)ex);
        }
        catch (DSIFatalException ex) {
            super.logger.dsi.log(10000, 131700, (Object)super.CONTENT_NAME, (Throwable)ex);
        }
    }

    private void showTrack(String title, final String artist, final String album, final long playtime) {
        if (title == null || !this.a2dpConnected) {
            title = "";
        }
        if (!title.equals(this.trackTitle)) {
            this.trackTitle = title;
            this.durationChecks = 0;
            this.durationCheckPos = -1;
        }
        this.trackDuration = playtime > 0L && playtime < Integer.MAX_VALUE && this.a2dpConnected ? (int)playtime : 0;
        this.showProgress();
        if (this.isBluetooth() && title.length() > 0) {
            super.modelBank.ipodTitleLabel.setText(title + "\n" + (artist == null || artist.length() == 0 ? "-" : artist) + "\n" + (album == null || album.length() == 0 ? "-" : album));
        } else {
            super.modelBank.ipodTitleLabel.setText(ATIPServices.getHMIService().getText(TEXT_EXTERNAL_SOURCE));
        }
        super.modelBank.trackNameLabel.setText(this.isBluetooth() ? title : "");
        if (super.mediaPlayer.combiHandler != null) {
            super.mediaPlayer.combiHandler.updateTitleLines();
        }
    }
    
    private void showProgress() {
        int max = 0;
        int value = 0;
        if (this.isBluetooth() && this.trackDuration >= 1000) {
            max = this.trackDuration / 1000;
            value = Math.min(this.trackPosition, this.trackDuration) / 1000;
        }
        if (max != this.progressMax) {
            this.progressMax = max;
            this.progressValue = value;
            super.modelBank.btTrackProgressRange.setLimits(0, max, 1);
            super.modelBank.btTrackProgressRange.setValue(value);
        } else if (value != this.progressValue) {
            this.progressValue = value;
            super.modelBank.btTrackProgressRange.setValue(value);
        }
    }

    private void updatePosition(final int position) {
        if (position < 0 || !this.a2dpConnected) {
            return;
        }
        this.trackPosition = position;
        this.showProgress();
        if (this.durationCheckPos < 0) {
            this.durationCheckPos = position;
        }
        if (this.durationChecks < 3 && (position < this.durationCheckPos || position - this.durationCheckPos >= 2000)
                && (this.durationChecks == 0 || this.trackDuration <= 0 || position > this.trackDuration + 1000)) {
            ++this.durationChecks;
            this.durationCheckPos = position;
            this.requestTrack();
        }
    }

    public void audioSuspended(final int n) {
        super.audioSuspended(n);
        if (n == super.source && this.isBluetooth()) {
            super.audioMgr.requestVolumelock();
        }
    }

    public void audioResumed(final int n) {
        if (n == super.source && this.isBluetooth()) {
            super.audioMgr.releaseVolumelock();
        }
        super.audioResumed(n);
    }

    public void audioAudible(final int n) {
        if (n == super.source && this.isBluetooth()) {
            super.audioMgr.releaseVolumelock();
            this.requestTrack();
        }
        super.audioAudible(n);
    }

    public void deactivate() {
        super.logger.main.log(1000000, 131465, super.CONTENT_NAME);
        if (this.isBluetooth()) {
            super.audioMgr.releaseVolumelock();
        }
        super.controlsEnabled = false;
        super.source = -1;
        super.sourceDSI = null;
        this.trackPosition = 0;
        this.durationChecks = 0;
        this.durationCheckPos = -1;
        this.showTrack(null, null, null, 0L);
    }
    
    public void enableControls() {
    }
    
    public void disableControls() {
    }
    
    public void resetControls() {
    }
    
    public ButtonListener getHardKeyListener() {
        return this.isBluetooth() ? this.btKeys : null;
    }
    
    public boolean hasTrack(final int n) {
        return false;
    }
    
    public boolean setRepeatMode(final int n) {
        return false;
    }
    
    public int getRepeatMode() {
        return -1;
    }
    
    protected void setFastBwButtonPressed(final boolean b) {
    }
    
    protected boolean isFastBwButtonPressed() {
        return false;
    }
    
    protected void setFastFwButtonPressed(final boolean b) {
    }
    
    protected boolean isFastFwButtonPressed() {
        return false;
    }
    
    protected void setMixButtonPressed(final boolean b) {
    }
    
    protected void setScanButtonPressed(final boolean b) {
    }
    
    private class BtKeys implements ButtonListener
    {
        public void keyPressed(final int n) {
        }
        
        public void keyTyped(final int n) {
        }
        
        public void keyReleased(final int n) {
            if (!AudioStreamContent.this.isBluetooth()) {
                return;
            }
            switch (n) {
                case 20107: {
                    AudioStreamContent.this.nextTrack();
                    break;
                }
                case 20108: {
                    AudioStreamContent.this.prevTrack();
                    break;
                }
            }
        }
    }
    
    private class SourceListener extends MultiMediaDSIListener
    {
        public void updatePlaybackState(final int n, final int n2) {
            if (AudioStreamContent.this.isBluetooth()) {
                if (AudioStreamContent.this.playing && n >= 4 && n <= 7) {
                    AudioStreamContent.this.playing = false;
                    AudioStreamContent.this.logger.main.log(1000000, "[MC %1] phone left playing (%2), no auto-play", AudioStreamContent.this.CONTENT_NAME, n);
                } else {
                    super.updatePlaybackState(n, n2);
                }
                AudioStreamContent.this.requestTrack();
            }
        }
        
        public void updatePlayPosition(final long n, final int n2, final int n3) {
            if (!AudioStreamContent.this.isBluetooth()) {
                return;
            }
            if (n != AudioStreamContent.this.currentTrackID) {
                AudioStreamContent.this.currentTrackID = n;
                AudioStreamContent.this.requestTrack();
            }
            AudioStreamContent.this.updatePosition(n2);
        }

        public void responseDetailInfo(final EntryInfo entryInfo) {
            if (AudioStreamContent.this.isBluetooth()) {
                AudioStreamContent.this.showTrack(entryInfo.getTitle(), entryInfo.getArtist(), entryInfo.getAlbum(), entryInfo.getPlaytime());
            }
        }
        
        public void updateListSize(final long n, final int n2) {
        }
        
        public void responseList(final ListEntry[] array, final int n) {
        }
        
        public void updateListSize(final long n, final int n2, final int n3) {
        }
        
        public void updatePlayPosition(final long n, final int n2, final int n3, final int n4) {
        }
    }
}
