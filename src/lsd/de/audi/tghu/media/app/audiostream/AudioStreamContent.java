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
        this.showTrack(null, null, null);
        if (this.isBluetooth()) {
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

    private static String splitTitle(final String title) {
        if (title.length() <= 32) {
            return title;
        }
        final int mid = title.length() / 2;
        int cut = -1;
        for (int i = 0; i < mid; ++i) {
            if (title.charAt(mid + i) == ' ') {
                cut = mid + i;
                break;
            }
            if (title.charAt(mid - i) == ' ') {
                cut = mid - i;
                break;
            }
        }
        if (cut <= 0) {
            return title;
        }
        return title.substring(0, cut) + "\n" + title.substring(cut + 1);
    }

    private void showTrack(String title, final String artist, final String album) {
        if (title == null) {
            title = "";
        }
        if (this.isBluetooth() && title.length() > 0) {
            super.modelBank.ipodTitleLabel.setText(splitTitle(title) + "\n" + (artist == null || artist.length() == 0 ? "-" : artist) + "\n" + (album == null || album.length() == 0 ? "-" : album));
        } else {
            super.modelBank.ipodTitleLabel.setText(ATIPServices.getHMIService().getText(TEXT_EXTERNAL_SOURCE));
        }
        super.modelBank.trackNameLabel.setText(this.isBluetooth() ? title : "");
        if (super.mediaPlayer.combiHandler != null) {
            super.mediaPlayer.combiHandler.updateTitleLines();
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
                super.updatePlaybackState(n, n2);
                AudioStreamContent.this.requestTrack();
            }
        }
        
        public void updatePlayPosition(final long n, final int n2, final int n3) {
            if (AudioStreamContent.this.isBluetooth() && n != AudioStreamContent.this.currentTrackID) {
                AudioStreamContent.this.currentTrackID = n;
                AudioStreamContent.this.requestTrack();
            }
        }

        public void responseDetailInfo(final EntryInfo entryInfo) {
            if (AudioStreamContent.this.isBluetooth()) {
                AudioStreamContent.this.showTrack(entryInfo.getTitle(), entryInfo.getArtist(), entryInfo.getAlbum());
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
