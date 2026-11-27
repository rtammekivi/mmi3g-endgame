// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.media.app.videostream;

import org.dsi.ifc.media.ListEntry;
import de.audi.atip.hmi.model.ButtonListener;
import de.audi.tghu.media.app.MediaSource;
import de.audi.tghu.media.app.MediaPlayer;
import de.audi.tghu.media.app.content.AbstractMultiMediaContent;

public class VideoStreamContent extends AbstractMultiMediaContent
{
    public VideoStreamContent(final MediaPlayer mediaPlayer) {
        super(mediaPlayer, 9, "video stream", true);
        super.sourceListener = new SourceListener();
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
    }
    
    public void deactivate() {
        super.logger.main.log(1000000, 131465, super.CONTENT_NAME);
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
        return null;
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
    
    private class SourceListener extends MultiMediaDSIListener
    {
        public void updatePlaybackState(final int n, final int n2) {
        }
        
        public void updatePlayPosition(final long n, final int n2, final int n3) {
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
