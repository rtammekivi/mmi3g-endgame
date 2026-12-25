// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.media.app.audiostream;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.media.DSIMedia;
import org.dsi.ifc.media.EntryInfo;
import org.dsi.ifc.media.ListEntry;
import de.audi.tghu.media.app.ATIPServices;
import de.audi.atip.hmi.model.ButtonListener;
import de.audi.tghu.media.app.MediaSource;
import de.audi.tghu.media.app.MediaPlayer;
import de.audi.tghu.media.app.SourceController;
import de.audi.tghu.media.app.content.AbstractMultiMediaContent;

public class AudioStreamContent extends AbstractMultiMediaContent
{
    private static final int BLUETOOTH = 11;
    private static final int ANDROID_AUTO = 12;
    private static final int TEXT_EXTERNAL_SOURCE = 27193;
    private static final int TEXT_EXTERNAL_SOURCE_BASIC = 27199;
    private final ButtonListener btKeys = new BtKeys();
    private boolean seekHeld;
    private String trackTitle = "";
    private int trackDuration;
    private int trackPosition;
    private int progressMax = -1;
    private int progressValue = -1;
    private int durationChecks;
    private int durationCheckPos;
    private boolean artistShown;
    private boolean audioPaused;
    
    public AudioStreamContent(final MediaPlayer mediaPlayer) {
        super(mediaPlayer, 7, "audio stream", true);
        super.sourceListener = new SourceListener();
        final ButtonListener controlKeys = new ControlKeys();
        super.modelBank.ipodPlayPauseButton.setButtonListener(controlKeys);
        super.modelBank.ipodNextTrackButton.setButtonListener(controlKeys);
        super.modelBank.ipodPrevTrackButton.setButtonListener(controlKeys);
        super.modelBank.ipodSeekForwardButton.setButtonListener(controlKeys);
        super.modelBank.ipodSeekBackwardButton.setButtonListener(controlKeys);
    }
    
    private boolean isPlayer() {
        return super.source == BLUETOOTH || super.source == ANDROID_AUTO;
    }

    protected boolean isAutoPlay(final int n) {
        return super.source != ANDROID_AUTO && !(super.source == BLUETOOTH && n == DSIMedia.PLAYBACKSTATE_PAUSED);
    }

    protected boolean audioIndependent() {
        return super.audioIndependent() || super.source == ANDROID_AUTO && SourceController.startsAhead();
    }

    protected void sourceReady() {
        if (super.source == ANDROID_AUTO) {
            SourceController.sourceReady();
        }
    }

    public void audioEstablished(final int n) {
        if (n == super.source && super.source == ANDROID_AUTO) {
            SourceController.audioUp();
        }
        super.audioEstablished(n);
    }

    public boolean hasArtist() {
        return this.artistShown;
    }

    private void showArtist(final String artist) {
        if (artist.length() > 0) {
            super.modelBank.folderNameLabel.setText(artist);
            super.modelBank.combiDataFolderSymbolChoice.setValue(32);
            this.artistShown = true;
        } else if (this.artistShown) {
            super.modelBank.folderNameLabel.setText("---");
            super.modelBank.combiDataFolderSymbolChoice.setValue(31);
            this.artistShown = false;
        }
    }
    
    public void initSettings() {
    }
    
    public void resetSettings() {
    }
    
    public void resetData() {
    }
    
    public void activate(final MediaSource mediaSource) {
        super.activate(mediaSource);
        this.audioPaused = false;
        super.mediaSrc.setDataState(false, true);
        super.modelBank.controlsEnabledChoice.setValue(0);
        super.controlsEnabled = this.isPlayer();
        this.showTrack(null, null, null, 0L);
        if (this.isPlayer()) {
            this.play();
            this.requestTrack();
        }
    }

    private void requestTrack() {
        if (super.sourceDSI == null) {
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
        if (title == null) {
            title = "";
        }
        if (!title.equals(this.trackTitle)) {
            this.trackTitle = title;
            this.durationChecks = 0;
            this.durationCheckPos = -1;
        }
        this.trackDuration = playtime > 0L && playtime < Integer.MAX_VALUE ? (int)playtime : 0;
        this.showProgress();
        if (this.isPlayer() && title.length() > 0) {
            super.modelBank.ipodTitleLabel.setText(title + "\n" + (artist == null || artist.length() == 0 ? "-" : artist) + "\n" + (album == null || album.length() == 0 ? "-" : album));
        } else {
            super.modelBank.ipodTitleLabel.setText(ATIPServices.getHMIService().getText(super.mediaPlayer.getConfiguration().isBasicVariant() ? TEXT_EXTERNAL_SOURCE_BASIC : TEXT_EXTERNAL_SOURCE));
        }
        final boolean aa = super.source == ANDROID_AUTO;
        super.modelBank.trackNameLabel.setText(this.isPlayer() ? (aa && title.length() == 0 ? "Android Auto" : title) : "");
        this.showArtist(aa && title.length() > 0 && artist != null ? artist : "");
        if (super.mediaPlayer.combiHandler != null) {
            super.mediaPlayer.combiHandler.updateTitleLines();
        }
    }
    
    private void showProgress() {
        int max = 0;
        int value = 0;
        if (this.isPlayer() && this.trackDuration >= 1000) {
            max = this.trackDuration / 1000;
            value = Math.min(this.trackPosition, this.trackDuration) / 1000;
        }
        final boolean aa = super.source == ANDROID_AUTO;
        super.modelBank.combiProgressChoice.setValue(aa && max > 0 ? 1 + Math.min(10, value * 10 / max) : 0);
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
        if (position < 0) {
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
        if (n == super.source && super.source == ANDROID_AUTO && this.audioPaused) {
            super.logger.main.log(1000000, "[MC audio stream] audio suspended again, Android Auto is paused already");
        } else {
            this.audioPaused = n == super.source && this.isActive();
            super.audioSuspended(n);
        }
        if (n == super.source && this.isPlayer()) {
            super.audioMgr.requestVolumelock();
        }
    }

    public void audioResumed(final int n) {
        if (n == super.source) {
            this.audioPaused = false;
        }
        if (n == super.source && this.isPlayer()) {
            super.audioMgr.releaseVolumelock();
        }
        super.audioResumed(n);
    }

    public void audioAudible(final int n) {
        if (n == super.source) {
            this.audioPaused = false;
        }
        if (n == super.source && this.isPlayer()) {
            super.audioMgr.releaseVolumelock();
            this.requestTrack();
        }
        super.audioAudible(n);
    }

    public void deactivate() {
        super.logger.main.log(1000000, 131465, super.CONTENT_NAME);
        if (this.isPlayer()) {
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
        return this.isPlayer() ? this.btKeys : null;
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
        super.modelBank.ipodSeekBackwardButton.setPressed(b);
    }
    
    protected boolean isFastBwButtonPressed() {
        return super.modelBank.ipodSeekBackwardButton.getPressed();
    }
    
    protected void setFastFwButtonPressed(final boolean b) {
        super.modelBank.ipodSeekForwardButton.setPressed(b);
    }
    
    protected boolean isFastFwButtonPressed() {
        return super.modelBank.ipodSeekForwardButton.getPressed();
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
            if (!AudioStreamContent.this.isPlayer()) {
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
    
    private class ControlKeys implements ButtonListener
    {
        public void keyPressed(final int n) {
            switch (n) {
                case 20119: {
                    AudioStreamContent.this.modelBank.ipodNextTrackButton.setPressed(true);
                    break;
                }
                case 20122: {
                    AudioStreamContent.this.modelBank.ipodPrevTrackButton.setPressed(true);
                    break;
                }
                case 20124:
                case 20125: {
                    AudioStreamContent.this.audioMgr.demute();
                    AudioStreamContent.this.seekHeld = true;
                    if (n == 20125) {
                        AudioStreamContent.this.fastFwd();
                    } else {
                        AudioStreamContent.this.fastBwd();
                    }
                    break;
                }
            }
        }

        public void keyTyped(final int n) {
            switch (n) {
                case 20119: {
                    AudioStreamContent.this.audioMgr.demute();
                    AudioStreamContent.this.nextTrack();
                    break;
                }
                case 20122: {
                    AudioStreamContent.this.audioMgr.demute();
                    AudioStreamContent.this.prevTrack();
                    break;
                }
                case 20120: {
                    final boolean muted = AudioStreamContent.this.audioMgr.isMuted();
                    if (muted) {
                        AudioStreamContent.this.audioMgr.demute();
                    }
                    if (!AudioStreamContent.this.playing) {
                        AudioStreamContent.this.play();
                    } else if (!muted) {
                        AudioStreamContent.this.pause();
                    }
                    break;
                }
            }
        }

        public void keyReleased(final int n) {
            switch (n) {
                case 20119: {
                    AudioStreamContent.this.modelBank.ipodNextTrackButton.setPressed(false);
                    break;
                }
                case 20122: {
                    AudioStreamContent.this.modelBank.ipodPrevTrackButton.setPressed(false);
                    break;
                }
                case 20124:
                case 20125: {
                    if (AudioStreamContent.this.seekHeld) {
                        AudioStreamContent.this.seekHeld = false;
                        AudioStreamContent.this.play();
                    }
                    break;
                }
            }
        }
    }

    private class SourceListener extends MultiMediaDSIListener
    {
        public void updatePlaybackState(final int n, final int n2) {
            if (AudioStreamContent.this.isPlayer()) {
                super.updatePlaybackState(n, n2);
                AudioStreamContent.this.modelBank.ipodPlayPauseButton.setPressed(!AudioStreamContent.this.playing);
                AudioStreamContent.this.requestTrack();
            }
        }
        
        public void updatePlayPosition(final long n, final int n2, final int n3) {
            if (!AudioStreamContent.this.isPlayer()) {
                return;
            }
            if (n != AudioStreamContent.this.currentTrackID) {
                AudioStreamContent.this.currentTrackID = n;
                AudioStreamContent.this.requestTrack();
            }
            AudioStreamContent.this.updatePosition(n2);
        }

        public void responseDetailInfo(final EntryInfo entryInfo) {
            if (AudioStreamContent.this.isPlayer()) {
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
