// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.media.app.video;

import de.audi.tghu.media.app.video.setup.LanguageMapping;
import org.dsi.ifc.media.AudioStream;
import org.dsi.ifc.media.EntryInfo;
import de.audi.tghu.media.app.MediaModelBank;
import de.audi.atip.hmi.model.ButtonListener;
import org.dsi.ifc.media.DSIMedia;
import de.audi.tghu.media.app.MediaSource;
import org.dsi.ifc.media.DSIMediaListener;
import de.audi.tghu.media.app.AudioManager;
import de.audi.tghu.media.app.MediaPlayer;
import org.dsi.ifc.media.ListEntry;
import de.audi.tghu.media.app.video.setup.VideoSettings;
import de.audi.tghu.media.app.content.AbstractMultiMediaContent;
import de.audi.tghu.media.app.video.ChapterList;
import de.audi.tghu.media.app.video.CmdBlockedHandler;
import de.audi.tghu.media.app.video.DSIHandler;
import de.audi.tghu.media.app.video.DVDCombiList;
import de.audi.tghu.media.app.video.FolderPath;
import de.audi.tghu.media.app.video.FullScreenHandler;
import de.audi.tghu.media.app.video.FunctionWheel;
import de.audi.tghu.media.app.video.HardKeyListener;
import de.audi.tghu.media.app.video.PMBlockingHandler;
import de.audi.tghu.media.app.video.PlayingFolderHandler;
import de.audi.tghu.media.app.video.TitleList;
import de.audi.tghu.media.app.video.VideoControl;

public class VideoContent extends AbstractMultiMediaContent
{
    public static final String CONTENT_LABEL = "[MC Video]";
    private static final String LABEL = "[MC Video] VideoContent";
    public static final int SCREEN_TITLE_LIST_ENTERED = 0;
    public static final int SCREEN_TITLE_LIST_LEFT = 1;
    public static final int SCREEN_CHAPTER_LIST_ENTERED = 2;
    public static final int SCREEN_CHAPTER_LIST_LEFT = 3;
    public static final int SCREEN_CHILDLOCK_PASS_INPUT_MAIN_ENTERED = 4;
    public static final int SCREEN_CHILDLOCK_PASS_NEW1_ENTERED = 5;
    private static final int INVALID_ENTRY_ID = -1;
    final FullScreenHandler fullScreenHandler;
    final PlayingFolderHandler playingFolderHandler;
    public final DSIHandler dsi;
    final FunctionWheel functionWheel;
    final HardKeyListener hardKeyListener;
    public final VideoControl videoControl;
    final ChapterList chapterList;
    final TitleList titleList;
    final DVDCombiList combiList;
    final FolderPath folderPath;
    public final VideoSettings settings;
    public final PMBlockingHandler pmHandler;
    private final CmdBlockedHandler cmdBlockedHandler;
    private ListEntry[] nowPlayingChapterList;
    private long nowPlayingEntryID;
    private boolean isStartup;
    
    public VideoContent(final MediaPlayer mediaPlayer) {
        super(mediaPlayer, 4, "Video");
        this.nowPlayingChapterList = new ListEntry[0];
        this.nowPlayingEntryID = -1L;
        this.isStartup = true;
        this.dsi = new DSIHandler(this);
        this.fullScreenHandler = new FullScreenHandler(this);
        this.functionWheel = new FunctionWheel(this);
        this.hardKeyListener = new HardKeyListener(this);
        this.videoControl = new VideoControl(this);
        this.chapterList = new ChapterList(this);
        this.titleList = new TitleList(this);
        this.combiList = new DVDCombiList(this);
        this.folderPath = new FolderPath(this);
        this.settings = new VideoSettings(this);
        this.playingFolderHandler = new PlayingFolderHandler(this);
        this.cmdBlockedHandler = new CmdBlockedHandler(this);
        this.pmHandler = new PMBlockingHandler(this);
        super.sourceListener = new VideoDSIListener();
    }
    
    AudioManager getAudioManager() {
        return super.mediaPlayer.getAudioManager();
    }
    
    public void screenChanged(final int n) {
        switch (n) {
            case 2: {
                this.chapterList.setVisible(true);
                this.restartTimers();
                break;
            }
            case 3: {
                this.chapterList.setVisible(false);
                this.stopTimers();
                break;
            }
            case 0: {
                this.titleList.setVisible(true);
                this.restartTimers();
                break;
            }
            case 1: {
                this.titleList.setVisible(false);
                this.stopTimers();
                break;
            }
            case 4: {
                this.settings.childlock.enterScreenPassInputMain();
                break;
            }
            case 5: {
                this.settings.childlock.enterScreenPassNew1();
                break;
            }
            default:
        }
    }
    
    public DSIMediaListener getDSIMediaListener() {
        return super.sourceListener;
    }
    
    public MediaSource getMediaSource() {
        return super.mediaSrc;
    }
    
    public void setFullScreenMode(final boolean fullScreenMode) {
        this.fullScreenHandler.setFullScreenMode(fullScreenMode);
    }
    
    void restartTimers() {
        this.fullScreenHandler.restartTimer();
        this.playingFolderHandler.restartTimer();
    }
    
    void stopTimers() {
        this.fullScreenHandler.stopTimer();
        this.playingFolderHandler.stopTimer();
    }
    
    DSIMedia getDSI() {
        return super.sourceDSI;
    }
    
    public boolean hasTrack(int n) {
        if (this.chapterList.isVisible()) {
            return n < this.chapterList.getLength();
        }
        if (this.titleList.isVisible()) {
            return n < this.nowPlayingChapterList.length;
        }
        return false;
    }
    
    public void activate(final MediaSource mediaSource) {
        super.mediaPlayer.getDisplayManager().setActiveVideoContext(0);
        super.activate(mediaSource);
        this.nowPlayingEntryID = -1L;
        if (this.isStartup) {
            super.logger.main.log(10000000, 132267, "[MC Video] VideoContent");
            this.settings.restoreVideoFormat();
            super.logger.main.log(10000000, 132268, "[MC Video] VideoContent");
            this.isStartup = false;
        }
    }
    
    public void deactivate() {
        super.deactivate();
        this.resetData();
    }
    
    public void setHMIVisible(final int n, final boolean b) {
        super.setHMIVisible(n, b);
        super.logger.sm.log(10000000, 132269, b, "[MC Video]", Integer.toString(n));
        if (super.visible) {
            super.modelBank.fullscreenEnabledChoice.setValue(1);
        }
    }
    
    public boolean setRepeatMode(final int n) {
        return false;
    }
    
    public int getRepeatMode() {
        return -1;
    }
    
    protected void setFastFwButtonPressed(final boolean forwardButtonPressed) {
        this.functionWheel.setForwardButtonPressed(forwardButtonPressed);
    }
    
    protected boolean isFastFwButtonPressed() {
        return super.modelBank.videoFwForwardButton.getPressed();
    }
    
    protected void setFastBwButtonPressed(final boolean backwardButtonPressed) {
        this.functionWheel.setBackwardButtonPressed(backwardButtonPressed);
    }
    
    protected boolean isFastBwButtonPressed() {
        return super.modelBank.videoFwBackwardButton.getPressed();
    }
    
    protected void setMixButtonPressed(final boolean b) {
    }
    
    protected void setScanButtonPressed(final boolean b) {
    }
    
    public void initSettings() {
    }
    
    public void resetSettings() {
    }
    
    public void resetControls() {
        super.logger.main.log(1000000, 132270, "[MC Video]");
        this.play();
    }
    
    public ButtonListener getHardKeyListener() {
        return this.hardKeyListener;
    }
    
    private void removePleaseWaiting() {
        super.logger.main.log(1000000, 132271, "[MC Video] VideoContent");
        super.mediaSrc.setDataState(false, true);
        super.mediaPlayer.sourceCtrl.flushActiveMediaGroup();
    }
    
    public void resetData() {
        super.logger.main.log(1000000, 132272, "[MC Video] VideoContent");
        this.chapterList.reset();
        this.titleList.reset();
        this.settings.reset();
        this.functionWheel.reset();
        this.nowPlayingEntryID = -1L;
    }
    
    boolean isVehicleMoving() {
        final boolean b = super.modelBank.videoDisabledChoice.getValue() == 1;
        super.logger.main.log(10000000, "%2.isVehicleMoving() --> %1", b, "[MC Video] VideoContent");
        return b;
    }
    
    private class VideoDSIListener extends MultiMediaDSIListener
    {
        public void updateActiveMedia(final long n, final long n2, final int n3) {
            if (this.isNotValid(n3, "updateActiveMedia")) {
                return;
            }
            VideoContent.this.logger.dsi.log(10000, 132273, "[MC Video]", n, n2);
            VideoContent.this.resetData();
        }
        
        public void responseList(final ListEntry[] array, final int n) {
            if (array == null) {
                VideoContent.this.logger.dsi.log(10000, 132274, "[MC Video]");
                return;
            }
            if (array.length == 0) {
                VideoContent.this.logger.dsi.log(10000, 132275, "[MC Video]");
                return;
            }
            VideoContent.this.logger.dsi.log(10000000, 132276, "[MC Video]", n, array.length);
            if (TitleList.isTitle(array[0])) {
                VideoContent.this.logger.dsi.log(10000000, 132277, "[MC Video]");
                VideoContent.this.titleList.fill(array);
                VideoContent.this.chapterList.showGoUp(array.length > 2);
                if (array.length <= 2) {
                    VideoContent.this.logger.main.log(10000000, 132278, "[MC Video]");
                    final ListEntry[] buildFirstTitleBrowsingPath = VideoContent.this.titleList.buildFirstTitleBrowsingPath();
                    if (buildFirstTitleBrowsingPath != null) {
                        VideoContent.this.dsi.changeBrowsingFolder(buildFirstTitleBrowsingPath);
                    }
                }
            }
            else {
                VideoContent.this.logger.dsi.log(10000000, 132279, "[MC Video]", array[0].contentType);
                VideoContent.this.chapterList.fill(array);
                if (VideoContent.this.folderPath.isBrowsingFolderEqualsPlayingFolder()) {
                    VideoContent.this.logger.dsi.log(10000000, 132280, "[MC Video]");
                    VideoContent.this.nowPlayingChapterList = array;
                }
            }
        }
        
        public void responseCmdBlocked(final int n) {
            VideoContent.this.cmdBlockedHandler.responseCmdBlocked(n);
        }
        
        public void responseDetailInfo(final EntryInfo titleAndChapter) {
            VideoContent.this.logger.dsi.log(10000000, 132281, "[MC Video]", titleAndChapter);
            VideoContent.this.functionWheel.setTitleAndChapter(titleAndChapter);
            VideoContent.this.mediaPlayer.combiHandler.updateTitleLines();
        }
        
        public void updateCmdBlockingMask(final int n, final int n2) {
            if (this.isNotValid(n2, "updateCmdBlockingMask")) {
                return;
            }
            VideoContent.this.cmdBlockedHandler.updateCmdBlockingMask(n);
        }
        
        public void updatePlaybackState(final int n, final int n2) {
            super.updatePlaybackState(n, n2);
            if (this.isNotValid(n2, "updatePlaybackState")) {
                return;
            }
            VideoContent.this.logger.dsi.log(10000000, 132282, "[MC Video]", n);
            VideoContent.this.videoControl.updatePlayState(n);
            VideoContent.this.functionWheel.togglePauseButton(n);
            if (n == 10) {
                VideoContent.this.titleList.highlightMenuEntry();
                VideoContent.this.chapterList.highlightMenuEntry();
            }
            if (n == 10 || n == 3) {
                VideoContent.this.removePleaseWaiting();
            }
        }
        
        public void updatePlayPosition(final long n, final int n2, final int n3, final int n4) {
            this.updatePlayPosition(n, n2, n4);
        }
        
        public void updatePlayPosition(final long n, final int n2, final int n3) {
            if (this.isNotValid(n3, "updatePlayPosition")) {
                return;
            }
            VideoContent.this.logger.dsiPeriodic.log(10000000, 132283, "[MC Video]", n, n2);
            if (n2 < 0) {
                VideoContent.this.logger.dsi.log(10000, 132284, "[MC Video]", n2);
                return;
            }
            VideoContent.super.currentPlayTime = n2;
            final String timeString = AbstractMultiMediaContent.toTimeString(n2);
            VideoContent.this.chapterList.updatePlayPosition(n, timeString);
            VideoContent.this.functionWheel.setPlayPosition(timeString);
            if (n != VideoContent.this.nowPlayingEntryID) {
                VideoContent.this.nowPlayingEntryID = n;
                VideoContent.this.dsi.requestDetailInfo(n);
            }
        }
        
        public void updateListSize(long l, int n) {
            long l2 = l & 0xFFFFFFFL;
            this.updateListSize(l2, 0, n);
        }
        
        public void updateListSize(final long n, final int n2, final int n3) {
            if (VideoContent.this.modelBank.sop2featuresChoice.getValue() == 0) {
                VideoContent.this.logger.dsi.log(10000000, 132285, "[MC Video]", n);
                return;
            }
            if (this.isNotValid(n3, "updateListSize")) {
                return;
            }
            VideoContent.this.logger.dsi.log(10000000, 132286, "[MC Video]", n);
            if (n < 0L) {
                VideoContent.this.logger.dsi.log(10000, 132287, "[MC Video]", n);
                return;
            }
            VideoContent.this.dsi.requestList(n);
        }
        
        public void updatePlaybackFolder(final ListEntry[] playingPath, final int n) {
            if (this.isNotValid(n, "updatePlaybackFolder")) {
                return;
            }
            VideoContent.this.logger.dsi.log(10000000, 132288, "[MC Video]");
            if (playingPath == null || playingPath.length == 0 || playingPath.length > 2) {
                VideoContent.this.logger.dsi.log(10000, 132289, "[MC Video]", FolderPath.toString(playingPath));
            }
            else {
                VideoContent.this.folderPath.setPlayingPath(playingPath);
            }
        }
        
        public void updateBrowseFolder(final ListEntry[] browsingPath, final int n) {
            if (this.isNotValid(n, "updateBrowseFolder")) {
                return;
            }
            VideoContent.this.logger.dsi.log(10000000, 132290, "[MC Video]");
            if (browsingPath == null) {
                VideoContent.this.logger.dsi.log(10000, 132291, "[MC Video]");
                return;
            }
            if (browsingPath.length == 0) {
                VideoContent.this.logger.dsi.log(10000, 132292, "[MC Video]");
                return;
            }
            VideoContent.this.folderPath.setBrowsingPath(browsingPath);
            VideoContent.this.modelBank.videoDiscGroupLabel.setText(browsingPath[browsingPath.length - 1].filename);
        }
        
        public void updateActiveAudioStream(final long n, final int n2) {
            if (this.isNotValid(n2, "updateActiveAudioStream")) {
                return;
            }
            VideoContent.this.logger.dsi.log(10000000, 132293, "[MC Video]", n);
            VideoContent.this.settings.updateActiveAudioStream((int)n);
        }
        
        public void updateAudioStreamList(final AudioStream[] array, final int n) {
            if (this.isNotValid(n, "updateAudioStreamList")) {
                return;
            }
            try {
                if (VideoContent.this.logger.dsi.getCurrentLogThreshold() != 100000000) {
                    VideoContent.this.logger.dsi.log(10000000, 132294, "[MC Video]", array.length);
                }
                else {
                    for (int i = 0; i < array.length; ++i) {
                        final AudioStream audioStream = array[i];
                        VideoContent.this.logger.dsi.log(100000000, "[MC Video] DSIMediaListener.updateAudioStreamList(): [" + i + "] %1: 0x%2 --> \"%3\"", audioStream, Long.toHexString(audioStream.languageCode), LanguageMapping.languageCodeToString(audioStream.languageCode));
                    }
                }
                VideoContent.this.settings.updateAudioStreamList(array);
            }
            catch (final NullPointerException ex) {
                VideoContent.this.logger.dsi.log(10000, 132295, "[MC Video]");
            }
        }
        
        public void updateActiveSubtitle(final long n, final int n2) {
            if (this.isNotValid(n2, "updateActiveSubtitle")) {
                return;
            }
            VideoContent.this.logger.dsi.log(10000000, 132296, "[MC Video]", n);
            VideoContent.this.settings.updateActiveSubtitle((int)n);
        }
        
        public void updateSubtitleList(final long[] array, final int n) {
            if (this.isNotValid(n, "updateSubtitleList")) {
                return;
            }
            try {
                if (VideoContent.this.logger.dsi.getCurrentLogThreshold() != 100000000) {
                    VideoContent.this.logger.dsi.log(10000000, 132297, "[MC Video]", array.length);
                }
                else {
                    for (int i = 0; i < array.length; ++i) {
                        VideoContent.this.logger.dsi.log(100000000, "%1 DSIMediaListener.updateSubtitleList(): [" + i + "] 0x%2 --> \"%3\"", "[MC Video]", Long.toHexString(array[i]), LanguageMapping.languageCodeToString(array[i]));
                    }
                }
                VideoContent.this.settings.updateSubtitleList(array);
            }
            catch (final NullPointerException ex) {
                VideoContent.this.logger.dsi.log(10000, 132298, "[MC Video]");
            }
        }
        
        public void updateVideoFormat(final long n, final int n2) {
            if (this.isNotValid(n2, "updateVideoFormat")) {
                return;
            }
            VideoContent.this.logger.dsi.log(10000000, 132299, "[MC Video]", n);
            VideoContent.this.settings.updateVideoFormat((int)n);
        }
        
        public void updateVideoNorm(final int n, final int n2) {
            if (this.isNotValid(n2, "updateVideoNorm")) {
                return;
            }
            VideoContent.this.logger.dsi.log(10000000, 132300, "[MC Video]", n);
            VideoContent.this.settings.updateVideoNorm(n);
        }
        
        public void updateActiveVideoAngle(final long n, final int n2) {
            if (this.isNotValid(n2, "updateActiveVideoAngle")) {
                return;
            }
            VideoContent.this.logger.dsi.log(10000000, 132301, "[MC Video]", n);
            if (n < 0L) {
                VideoContent.this.logger.dsi.log(10000, 132302, "[MC Video]", n, n2);
            }
            else {
                VideoContent.this.functionWheel.updateActiveVideoAngle(n);
            }
        }
        
        public void updateNumVideoAngles(long n, final int n2) {
            if (this.isNotValid(n2, "updateNumVideoAngles")) {
                return;
            }
            VideoContent.this.logger.dsi.log(10000000, 132303, "[MC Video]", n);
            if (n < 0L) {
                VideoContent.this.logger.dsi.log(10000, 132304, "[MC Video]", n, n2);
                n = 0L;
            }
            VideoContent.this.functionWheel.updateNumVideoAngles(n);
        }
        
        public void updateParentalML(final long n, final int n2) {
            if (this.isNotValid(n2, "updateParentalML")) {
                return;
            }
            VideoContent.this.logger.dsi.log(10000000, 132305, "[MC Video]", n);
            VideoContent.this.settings.childlock.updateChildlockLevel((int)n);
        }
        
        public void responseDvdEvent(final int n) {
            final boolean vehicleMoving = VideoContent.this.isVehicleMoving();
            VideoContent.this.logger.dsi.log(10000000, "%1.responseDvdEvent( %3 ) --> vehicle moving = %2", "[MC Video] VideoContent", String.valueOf(vehicleMoving), n);
            if (vehicleMoving && n == 1) {
                VideoContent.this.dsi.setMenuCmd(2);
            }
        }
        
        public void responseTempPMLRequest(final long n) {
            VideoContent.this.logger.dsi.log(10000000, "%1.responseTempPMLRequest(%2)", "[MC Video] VideoContent", n);
            if (n == 0L) {
                VideoContent.this.pmHandler.setBlockedByPM(2);
            }
            else {
                VideoContent.this.pmHandler.setBlockedByPM(0, n);
            }
        }
        
        private boolean isNotValid(final int n, final String s) {
            if (n == 1) {
                return false;
            }
            VideoContent.this.logger.dsi.log(1000000, 132306, "[MC Video]", s, n);
            return true;
        }
    }
}
