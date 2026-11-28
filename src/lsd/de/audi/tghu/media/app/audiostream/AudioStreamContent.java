// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.media.app.audiostream;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.media.EntryInfo;
import org.dsi.ifc.media.ListEntry;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.TextListCell;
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

    private void showTrack(String title, final String artist, final String album) {
        if (title == null) {
            title = "";
        }
        super.modelBank.auxTrackInfoList.setMaxColumns(3);
        super.modelBank.auxTrackInfoList.setMaxRows(6);
        super.modelBank.auxTrackInfoList.clear();
        if (this.isBluetooth() && title.length() > 0) {
            this.addInfoRow(title);
            this.addInfoRow(artist == null || artist.length() == 0 ? "-" : artist);
            this.addInfoRow(album == null || album.length() == 0 ? "-" : album);
        } else {
            String text = ATIPServices.getHMIService().getText(TEXT_EXTERNAL_SOURCE);
            if (text == null) {
                text = "";
            }
            int start = 0;
            int end;
            while ((end = text.indexOf('\n', start)) >= 0) {
                this.addInfoRow(text.substring(start, end));
                start = end + 1;
            }
            this.addInfoRow(text.substring(start));
        }
        super.modelBank.trackNameLabel.setText(this.isBluetooth() ? title : "");
        if (super.mediaPlayer.combiHandler != null) {
            super.mediaPlayer.combiHandler.updateTitleLines();
        }
    }
    
    public void deactivate() {
        super.logger.main.log(1000000, 131465, super.CONTENT_NAME);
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
    
    private void addInfoRow(final String text) {
        super.modelBank.auxTrackInfoList.addRow(new ListCell[]{new IntegerListCell(0), new TextListCell(text), new TextListCell("")});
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
            }
        }
        
        public void updatePlayPosition(final long n, final int n2, final int n3) {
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
