/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.data;

import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.ChoiceListener;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ModelGroup;
import de.audi.atip.hmi.model.RangeListener;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.media.app.ATIPServices;
import de.audi.tghu.media.app.MediaPlayer;
import de.audi.tghu.media.app.MediaSource;
import de.audi.tghu.media.app.VMOptions;
import de.audi.tghu.media.app.content.AbstractMultiMediaContent;
import de.audi.tghu.media.app.data.CombiDataList;
import de.audi.tghu.media.app.data.CombiDataListRow;
import de.audi.tghu.media.app.data.DataListRow;
import de.audi.tghu.media.app.data.DataSettings;
import de.audi.tghu.media.app.data.I18NEntryTypeMap;
import de.audi.tghu.media.app.data.ListRequest;
import de.audi.tghu.media.app.data.MainDataList;
import java.io.PrintStream;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.media.EntryInfo;
import org.dsi.ifc.media.ListEntry;
import org.dsi.ifc.media.PlaybackMode;
import de.audi.atip.hmi.model.ListRowComparator;
import de.audi.atip.hmi.modelaccess.HMIModelApp;
import de.audi.tghu.media.app.data.AbstractDataList;

public class DataContent
extends AbstractMultiMediaContent {
    private static final int WINDOW_RADIUS = Integer.getInteger("media.debug.datacontent.windowradius", 20).intValue();
    private static final ListEntry[] FOLDER_STACK_EMPTY = new ListEntry[0];
    public static final int ENTRY_TYPES = 28;
    public static final int ET_UNDEFINED = -1;
    public static final int ET_PLAYLISTS_FOLDER = 0;
    public static final int ET_ARTISTS_FOLDER = 1;
    public static final int ET_UNKNOWN_ARTIST_FOLDER = 2;
    public static final int ET_UNKNOWN_ARTISTS_FOLDER = 3;
    public static final int ET_ALBUMS_FOLDER = 4;
    public static final int ET_UNKNOWN_ALBUM_FOLDER = 5;
    public static final int ET_UNKNOWN_ALBUMS_FOLDER = 6;
    public static final int ET_SONGS_FOLDER = 7;
    public static final int ET_GENRES_FOLDER = 8;
    public static final int ET_UNKNOWN_GENRE_FOLDER = 9;
    public static final int ET_UNKNOWN_GENRES_FOLDER = 10;
    public static final int ET_COMPOSERS_FOLDER = 11;
    public static final int ET_UNKNOWN_COMPOSER_FOLDER = 12;
    public static final int ET_UNKNOWN_COMPOSERS_FOLDER = 13;
    public static final int ET_AUDIO_FOLDER = 14;
    public static final int ET_VIDEO_FOLDER = 15;
    public static final int ET_IMAGE_FOLDER = 16;
    public static final int ET_VOICEMEMOS_FOLDER = 17;
    public static final int ET_AUDIOBOOKS_FOLDER = 18;
    public static final int ET_PODCASTS_FOLDER = 19;
    public static final int ET_ALL_FOLDER = 20;
    public static final int ET_PLAYLIST = 21;
    public static final int ET_FOLDER = 22;
    public static final int ET_FILE = 23;
    public static final int ET_AUDIO_FILE = 24;
    public static final int ET_VIDEO_FILE = 25;
    public static final int ET_IMAGE_FILE = 26;
    public static final int ET_VOICEMEMOS = 27;
    public static final long ABORT_BROWSING_TIME = 30000L;
    public static final long FULL_SCREEN_TIME = 10000L;
    private static final int COL_TAG = 0;
    private static final int COL_TAG_VALUE = 1;
    private static final int TAGS = 10;
    private static final int TAG_TITLE = 0;
    private static final int TAG_ARTIST = 1;
    private static final int TAG_ALBUM = 2;
    private static final int TAG_TRACK = 3;
    private static final int TAG_YEAR = 4;
    private static final int TAG_GENRE = 5;
    private static final int TAG_COMMENTS = 6;
    private static final int TAG_PLAYTIME = 7;
    private static final int TAG_BITRATE = 8;
    private static final int TAG_SAMPLINGRATE = 9;
    public static final int FILETYPE_AUDIO = 0;
    public static final int FILETYPE_VIDEO = 1;
    public static final int FILETYPE_IMAGE = 2;
    private String[] tagBuffer = new String[10];
    private DataSettings settings;
    private ModelListener modelListener = new ModelListener();
    final ModelGroup listModelGroup = new ModelGroup();
    private TimerEventListener timerListener = new TimerEventListener();
    private Timer hkNextButtonTimer = new Timer("mediaHKNextButtonTimer", 5, null, this.timerListener, 500L, true);
    private Timer hkPrevButtonTimer = new Timer("mediaHKPrevButtonTimer", 5, null, this.timerListener, 500L, true);
    private Timer fullScreenTimer = new Timer("mediaFullScreenTimer", 5, null, this.timerListener, 10000L, true);
    private boolean fullScreenActive = false;
    private boolean videoActive = false;
    private final MainDataList mainList;
    private final CombiDataList combiList;
    private boolean initialListUpdate = true;
    private boolean listUpdated = false;
    private boolean listRequestPending = false;
    final ListRequest.Queue listRequestQueue;
    private boolean changingFolder = false;
    private boolean browsingFolderChanged = true;
    private boolean playbackFolderChanged = false;
    private boolean explicitFolderChange = false;
    private ListEntry[] browsingFolderStack = FOLDER_STACK_EMPTY;
    private ListEntry[] playbackFolderStack = FOLDER_STACK_EMPTY;
    private ListEntry[][] hddCategoryFolderStacks = new ListEntry[28][];
    private boolean browsingPlaybackFolder = false;
    DataListRow.FileComparator currentTrackComparator = new DataListRow.FileComparator(0L);
    DataListRow.EntryComparator previousSubfolderComparator = new DataListRow.EntryComparator();
    boolean jumpToCurrentTrackOnChange = false;
    private long trackListLength = 0L;
    private boolean listEntryIDAnchorsSupported = true;

    public DataContent(MediaPlayer mediaPlayer) {
        super(mediaPlayer, 1, "data", true);
        this.sourceListener = new SourceListener();
        this.initModels();
        this.settings = new DataSettings(this);
        this.listRequestQueue = new ListRequest.Queue(this);
        this.mainList = new MainDataList(this);
        this.combiList = new CombiDataList(this);
    }

    private void initModels() {
        this.modelBank.dataPlayPauseButton.setButtonListener(this.modelListener);
        this.modelBank.mp3NextTrackButton.setButtonListener(this.modelListener);
        this.modelBank.mp3PrevTrackButton.setButtonListener(this.modelListener);
        this.modelBank.mp3SeekForwardButton.setButtonListener(this.modelListener);
        this.modelBank.mp3SeekBackwardButton.setButtonListener(this.modelListener);
        this.modelBank.mp3MixModeButton.setButtonListener(this.modelListener);
        this.modelBank.mp3ScanModeButton.setButtonListener(this.modelListener);
        this.modelBank.mp3InfoButton.setButtonListener(this.modelListener);
        this.modelBank.dataFullscreenUserActionRange.setPressed(true);
        this.modelBank.dataFullscreenUserActionRange.setRangeListener(this.modelListener);
        this.modelBank.dataFullscreenUserActionRange.setLimits(-10, 10, 1);
        this.modelBank.dataFullscreenUserActionRange.setValue(0);
        this.modelBank.dataFiletypeChoice.setValue(0);
        this.modelBank.dataFilenameLabel.setText("---");
        this.modelBank.dataTitleLabel.setText("---");
        this.modelBank.mp3NameLabel.setText("");
        this.modelBank.mp3TimeLabel.setText("-:-");
        this.modelBank.dataPlayingPlaylistChoice.setValue(0);
        this.modelBank.id3TagList.setMaxColumns(2);
        this.modelBank.id3TagList.setSelected(-1);
        this.modelBank.mediaId3BitrateLabel.setText("");
        this.modelBank.mediaId3PlayTimeLabel.setText("");
        this.modelBank.mediaId3TrackLabel.setText("");
        this.modelBank.mediaId3TitleLabel.setText("");
        this.listModelGroup.add(this.modelBank.folderNameLabel);
        this.listModelGroup.add(this.modelBank.folderNameChoice);
        this.listModelGroup.add(this.modelBank.dataFolderTypeChoice);
        this.listModelGroup.add(this.modelBank.folderDepthChoice);
        this.listModelGroup.add(this.modelBank.playableFilesAvailableChoice);
        this.listModelGroup.add(this.modelBank.dataDynamicList);
        this.listModelGroup.add(this.modelBank.combiDataDynamicList);
        this.listModelGroup.add(this.modelBank.combiDataFolderSymbolChoice);
        this.modelBank.folderNameLabel.setText("---");
        this.modelBank.folderNameChoice.setValue(22);
        this.modelBank.dataFolderTypeChoice.setValue(22);
        this.modelBank.folderDepthChoice.setValue(0);
        this.modelBank.playableFilesAvailableChoice.setValue(1);
        this.modelBank.combiDataGoupButton.setButtonListener(this.modelListener);
        this.modelBank.combiDataFolderSymbolChoice.setValue(31);
    }

    public void resetData() {
        this.logger.main.log(1000000, 131671, (Object)this.CONTENT_NAME);
        this.setVideoMode(false);
        this.modelBank.dataFiletypeChoice.setValue(0);
        this.modelBank.dataPlayingPlaylistChoice.setValue(0);
        this.initialListUpdate = true;
        this.listRequestQueue.clear();
        this.mainList.resetData();
        this.combiList.resetData();
        this.modelBank.mp3NameLabel.setText("---");
        this.modelBank.mp3TimeLabel.setText("-:-");
        this.modelBank.trackNameLabel.setText("---");
        this.modelBank.dataFilenameLabel.setText("---");
        this.modelBank.dataTitleLabel.setText("---");
        this.modelBank.folderNameLabel.setText("---");
        this.modelBank.folderNameChoice.setValue(22);
        this.currentTrackID = 0L;
        this.currentTrackComparator.setID(this.currentTrackID);
        this.browsingFolderStack = FOLDER_STACK_EMPTY;
        this.playbackFolderStack = FOLDER_STACK_EMPTY;
        this.browsingPlaybackFolder = false;
        this.trackListLength = -1L;
        this.modelBank.mediaId3ArtistLabel.setText("");
        this.modelBank.mediaId3AlbumLabel.setText("");
        this.modelBank.mediaId3YearLabel.setText("");
        this.modelBank.mediaId3GenreLabel.setText("");
        this.modelBank.mediaId3CommentLabel.setText("");
        this.modelBank.dataPlayPauseButton.setPressed(false);
        this.modelBank.mp3NextTrackButton.setPressed(false);
        this.modelBank.mp3PrevTrackButton.setPressed(false);
        this.setFastFwButtonPressed(false);
        this.setFastBwButtonPressed(false);
    }

    public void initSettings() {
        this.settings.initSettings();
    }

    public void resetSettings() {
        this.setMixState(false);
        this.settings.resetSettings();
    }

    public void languageChanged(int n, String string) {
        this.updateFolderData();
    }

    public void activate(MediaSource mediaSource) {
        this.cancelBrowsingTimeout();
        if (this.source != mediaSource.getSource()) {
            super.activate(mediaSource);
            if (this.source == 9 || this.source == 6) {
                DataListRow.displayMode = 1;
            } else {
                DataListRow.displayMode = this.settings.getTrackDisplayMode();
            }
            this.browsingFolderStack = FOLDER_STACK_EMPTY;
            this.playbackFolderStack = FOLDER_STACK_EMPTY;
            int n = this.settings.getRepeatMode();
            this.settings.updateRepeatMode(n);
            this.mediaSrc.setDataState(true, false);
            this.mediaPlayer.sourceCtrl.flushActiveMediaGroup();
            this.resetData();
            this.settings.scopeListChanged();
        } else {
            super.activate(mediaSource);
            this.jumpToCurrentTrack();
        }
    }

    public void deactivate() {
        super.deactivate();
        this.cancelBrowsingTimeout();
        this.resetData();
        this.modelBank.mp3MixModeButton.setStatus(1);
    }

    public void setHMIVisible(int n, boolean bl) {
        super.setHMIVisible(n, bl);
        if (!this.visible && !this.combiVisible) {
            this.jumpToCurrentTrack();
        } else if (!bl) {
            this.joinListCursors(n);
        }
    }

    public void joinListCursors(int n) {
        switch (n) {
            case 0: {
                this.mainList.joinListCursors();
                break;
            }
            case 1: {
                this.combiList.joinListCursors();
                break;
            }
            default: {
                return;
            }
        }
    }

    public synchronized void setFullScreenMode(boolean bl) {
        this.fullScreenActive = bl;
        if (this.fullScreenActive) {
            this.modelBank.fullscreenEnabledChoice.setValue(1);
            this.fullScreenTimer.cancel();
        } else if (this.videoActive) {
            this.modelBank.mediaDisplayContextChoice.setValue(this.mediaPlayer.speedListener.getActiveDataVideoContext());
            this.modelBank.fullscreenEnabledChoice.setValue(0);
            this.fullScreenTimer.restart();
        } else {
            this.modelBank.mediaDisplayContextChoice.setValue(0);
            this.modelBank.fullscreenEnabledChoice.setValue(0);
            this.fullScreenTimer.cancel();
        }
    }

    synchronized void setVideoMode(boolean bl) {
        if (bl) {
            this.mediaPlayer.getDisplayManager().setActiveVideoContext(4);
        }
        if (this.videoActive != bl) {
            this.videoActive = bl;
            this.mediaPlayer.speedListener.setDataVideoMode(this.videoActive);
            if (this.videoActive) {
                this.modelBank.mediaDisplayContextChoice.setValue(this.mediaPlayer.speedListener.getActiveDataVideoContext());
                if (!this.fullScreenActive && !this.fullScreenTimer.isRunning()) {
                    this.fullScreenTimer.restart();
                }
            } else if (this.fullScreenActive) {
                this.leaveFullScreen();
            } else {
                this.modelBank.mediaDisplayContextChoice.setValue(0);
                this.fullScreenTimer.cancel();
            }
        }
    }

    private void leaveFullScreen() {
        this.logger.main.log(1000000, 131672, (Object)this.CONTENT_NAME);
        this.logger.sm.log(1000000, 131673, (Object)this.CONTENT_NAME);
        ATIPServices.getHMIService().fireSMEvent(0, 20029);
    }

    public void resetControls() {
        this.logger.main.log(1000000, 131537, (Object)this.CONTENT_NAME);
        this.play();
        this.modelBank.mp3NextTrackButton.setPressed(false);
        this.modelBank.mp3PrevTrackButton.setPressed(false);
    }

    public ButtonListener getHardKeyListener() {
        return this.modelListener;
    }

    public boolean hasTrack(int n) {
        return false;
    }

    public boolean hasCategoryFolder(int n) {
        if (this.source == 6) {
            return this.hddCategoryFolderStacks[n] != null;
        }
        return false;
    }

    public boolean changeToRootFolder(int n) {
        this.logger.main.log(1000000, 131674, (Object)this.CONTENT_NAME);
        this.restartBrowsingTimeout(n);
        if (this.browsingFolderStack.length < 2) {
            return true;
        }
        this.explicitFolderChange = true;
        this.jumpToCurrentTrackOnChange = false;
        this.mainList.resetKeepTooltipFlag();
        this.combiList.resetKeepTooltipFlag();
        ListEntry[] listEntryArray = new ListEntry[1];
        listEntryArray[0] = this.browsingFolderStack[0];
        return this.changeFolder(listEntryArray);
    }

    public boolean changeToCategoryFolder(int n, int n2) {
        this.logger.main.log(1000000, 131675, (Object)this.CONTENT_NAME, (long)n2);
        if (this.source == 6) {
            this.restartBrowsingTimeout(n);
            this.explicitFolderChange = true;
            this.jumpToCurrentTrackOnChange = false;
            this.mainList.resetKeepTooltipFlag();
            this.combiList.resetKeepTooltipFlag();
            ListEntry[] listEntryArray = this.hddCategoryFolderStacks[n2];
            if (listEntryArray != null) {
                return this.changeFolder(listEntryArray);
            }
            this.logger.main.log(1000, 131676, (Object)this.CONTENT_NAME);
            return false;
        }
        this.logger.main.log(1000, 131677, (Object)this.CONTENT_NAME);
        return false;
    }

    public boolean changeToParentFolder(int n) {
        this.logger.main.log(1000000, 131678, (Object)this.CONTENT_NAME);
        if (this.browsingFolderStack.length < 2) {
            this.logger.main.log(1000000, 131679, (Object)this.CONTENT_NAME);
            return false;
        }
        this.restartBrowsingTimeout(n);
        this.explicitFolderChange = true;
        this.jumpToCurrentTrackOnChange = false;
        this.mainList.resetKeepTooltipFlag();
        this.combiList.resetKeepTooltipFlag();
        ListEntry[] listEntryArray = new ListEntry[this.browsingFolderStack.length - 1];
        for (int i = 0; i < this.browsingFolderStack.length - 1; ++i) {
            listEntryArray[i] = this.browsingFolderStack[i];
        }
        return this.changeFolder(listEntryArray);
    }

    public boolean changeToSubFolder(ListEntry listEntry) {
        this.logger.main.log(1000000, 131680, (Object)this.CONTENT_NAME);
        this.explicitFolderChange = true;
        this.jumpToCurrentTrackOnChange = false;
        this.mainList.resetKeepTooltipFlag();
        this.combiList.resetKeepTooltipFlag();
        ListEntry[] listEntryArray = new ListEntry[this.browsingFolderStack.length + 1];
        for (int i = 0; i < this.browsingFolderStack.length; ++i) {
            listEntryArray[i] = this.browsingFolderStack[i];
        }
        listEntryArray[listEntryArray.length - 1] = listEntry;
        return this.changeFolder(listEntryArray);
    }

    private boolean changeFolder(ListEntry[] listEntryArray) {
        if (listEntryArray.length == 0) {
            this.logger.main.log(1000, 131681, (Object)this.CONTENT_NAME);
            return false;
        }
        this.logger.dsi.log(10000000, 131682, (Object)this.CONTENT_NAME, (Object)listEntryArray[listEntryArray.length - 1].getFilename(), listEntryArray[listEntryArray.length - 1].getEntryID());
        try {
            this.sourceDSI.changeFolder(listEntryArray);
            this.changingFolder = true;
            this.listRequestQueue.clearPending();
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logger.dsi.log(10000, 131683, (Object)this.CONTENT_NAME, (Throwable)dSINonFatalException);
            return false;
        }
        catch (DSIFatalException dSIFatalException) {
            this.logger.dsi.log(10000, 131684, (Object)this.CONTENT_NAME, (Throwable)dSIFatalException);
            return false;
        }
        this.modelBank.dataDynamicList.setStatus(0);
        this.modelBank.combiDataDynamicList.setStatus(0);
        this.listModelGroup.flush();
        this.logger.sm.log(1000000, 131685, (Object)this.CONTENT_NAME);
        this.modelBank.dataDynamicList.fireEvent(0);
        this.logger.sm.log(1000000, 131686, (Object)this.CONTENT_NAME);
        this.modelBank.combiDataDynamicList.fireEvent(1);
        return true;
    }

    boolean isChangingFolder() {
        return this.changingFolder;
    }

    public String getBrowsingFolderString() {
        StringBuffer stringBuffer = new StringBuffer(64);
        stringBuffer.append("fd").append(this.browsingFolderStack.length - 1);
        for (int i = 0; i < this.browsingFolderStack.length; ++i) {
            stringBuffer.append(" / ");
            stringBuffer.append("[e");
            stringBuffer.append(this.browsingFolderStack[i].getEntryID());
            stringBuffer.append("|t");
            stringBuffer.append(this.browsingFolderStack[i].getContentType());
            stringBuffer.append("]'");
            stringBuffer.append(this.browsingFolderStack[i].getFilename());
            stringBuffer.append("'");
        }
        return stringBuffer.toString();
    }

    public String getPlaybackFolderString() {
        StringBuffer stringBuffer = new StringBuffer(64);
        stringBuffer.append("fd").append(this.playbackFolderStack.length - 1);
        for (int i = 0; i < this.playbackFolderStack.length; ++i) {
            stringBuffer.append(" / ");
            stringBuffer.append("[e");
            stringBuffer.append(this.playbackFolderStack[i].getEntryID());
            stringBuffer.append("|t");
            stringBuffer.append(this.playbackFolderStack[i].getContentType());
            stringBuffer.append("]'");
            stringBuffer.append(this.playbackFolderStack[i].getFilename());
            stringBuffer.append("'");
        }
        return stringBuffer.toString();
    }

    public boolean setRepeatMode(int n) {
        if (this.settings.updateRepeatMode(n)) {
            return this.repeatModeChanged();
        }
        return false;
    }

    public int getRepeatMode() {
        int n = this.settings.getRepeatMode();
        if (this.isPlayingPlaylist()) {
            n = 3;
        }
        return n;
    }

    boolean repeatModeChanged() {
        int n = this.getRepeatMode();
        this.logger.main.log(1000000, 131538, (Object)this.CONTENT_NAME, (long)n);
        if (!this.isActive()) {
            return false;
        }
        this.mediaSrc.playbackModeChanged();
        int n2 = -1;
        switch (n) {
            case 0: 
            case 1: 
            case 2: 
            case 3: {
                n2 = this.getPlaybackModeID(n, this.mixing);
                break;
            }
            case 4: {
                n2 = this.getPlaybackModeID(n, false);
                break;
            }
            default: {
                this.logger.main.log(10000, 131539, (Object)this.CONTENT_NAME, (long)n);
                return false;
            }
        }
        if (n2 == -1) {
            this.logger.main.log(10000, 131540, (Object)this.CONTENT_NAME, (long)n);
            return false;
        }
        return this.setPlaybackMode(n2);
    }

    void setTrackDisplayMode(int n) {
        if (this.source == 9 || this.source == 6) {
            this.logger.main.log(1000000, 131687, (Object)this.CONTENT_NAME, (Object)this.mediaSrc.getSourceName(), (long)n);
            return;
        }
        this.logger.main.log(1000000, 131688, (Object)this.CONTENT_NAME, (long)n);
        DataListRow.displayMode = n;
        this.mainList.displayModeChanged();
        this.combiList.displayModeChanged();
        this.listModelGroup.flush();
    }

    void enableFileInfoTooltip(boolean bl) {
        this.mainList.enableTooltip(bl);
        this.combiList.enableTooltip(bl);
    }

    public boolean setPictureFormat(int n) {
        int n2;
        this.logger.main.log(1000000, 131689, (Object)this.CONTENT_NAME, (long)n);
        if (!this.isActive()) {
            return false;
        }
        switch (n) {
            case 0: {
                n2 = 5;
                break;
            }
            case 1: {
                n2 = 1;
                break;
            }
            case 2: {
                n2 = 2;
                break;
            }
            case 3: {
                n2 = 3;
                break;
            }
            case 4: {
                n2 = 4;
                break;
            }
            default: {
                n2 = 5;
            }
        }
        try {
            this.logger.dsi.log(10000000, 131690, (Object)this.CONTENT_NAME, (long)n2);
            this.sourceDSI.setVideoFormat(n2);
            return true;
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logger.dsi.log(10000, 131691, (Object)this.CONTENT_NAME, (Throwable)dSINonFatalException);
            return false;
        }
        catch (DSIFatalException dSIFatalException) {
            this.logger.dsi.log(10000, 131692, (Object)this.CONTENT_NAME, (Throwable)dSIFatalException);
            return false;
        }
    }

    boolean requestTrackList(ListRequest listRequest) {
        if (this.trackListLength == -1L) {
            this.logger.main.log(1000000, 131693, (Object)this.CONTENT_NAME);
            this.listRequestQueue.requestProcessed();
            return false;
        }
        try {
            if (listRequest.getEntryID() == 0L || this.listEntryIDAnchorsSupported) {
                this.logger.dsi.log(10000000, 131694, (Object)this.CONTENT_NAME, listRequest.getEntryID(), (long)listRequest.getIndex());
                this.sourceDSI.requestList(listRequest.getEntryID(), DataContent.getDSEntryType(listRequest.getEntryType()), listRequest.getIndex(), listRequest.getCount());
            } else {
                this.logger.dsi.log(10000000, "[MC %1] request complete track list (i0 l%2) as anchor entry IDs are not supported", (Object)this.CONTENT_NAME, this.trackListLength);
                this.sourceDSI.requestList(0L, 0, 0, this.trackListLength);
            }
            this.listRequestPending = true;
            return true;
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logger.dsi.log(10000, 131566, (Object)this.CONTENT_NAME, (Throwable)dSINonFatalException);
            this.listRequestPending = false;
            this.listRequestQueue.requestProcessed();
        }
        catch (DSIFatalException dSIFatalException) {
            this.logger.dsi.log(10000, 131567, (Object)this.CONTENT_NAME, (Throwable)dSIFatalException);
            this.listRequestPending = false;
            this.listRequestQueue.requestProcessed();
        }
        return false;
    }

    boolean requestDetailInfo() {
        if (this.currentTrackID == 0L) {
            this.logger.main.log(1000000, 131695, (Object)this.CONTENT_NAME);
            return false;
        }
        return this.requestDetailInfo(this.currentTrackID);
    }

    boolean requestDetailInfo(long l) {
        this.logger.main.log(1000000, 131696, (Object)this.CONTENT_NAME, l);
        if (l == 0L) {
            this.logger.main.log(1000000, 131697, (Object)this.CONTENT_NAME);
            return false;
        }
        try {
            this.logger.dsi.log(10000000, 131698, (Object)this.CONTENT_NAME, l);
            this.sourceDSI.requestDetailInfo(l);
            return true;
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logger.dsi.log(10000, 131699, (Object)this.CONTENT_NAME, (Throwable)dSINonFatalException);
            return false;
        }
        catch (DSIFatalException dSIFatalException) {
            this.logger.dsi.log(10000, 131700, (Object)this.CONTENT_NAME, (Throwable)dSIFatalException);
            return false;
        }
    }

    private void configureSource() {
        this.repeatModeChanged();
    }

    private void setTrackTime(String string) {
        if (string == null) {
            string = "";
        } else if (string.length() > 0) {
            if (!string.equals(this.modelBank.mp3TimeLabel.getText())) {
                this.modelBank.mp3TimeLabel.setText(string);
            }
        } else {
            this.modelBank.mp3TimeLabel.setText("-:-");
        }
        this.mainList.updatePlaytime(string);
        this.combiList.updatePlaytime(string);
    }

    protected void setFastBwButtonPressed(boolean bl) {
        this.modelBank.mp3SeekBackwardButton.setPressed(bl);
    }

    protected boolean isFastBwButtonPressed() {
        return this.modelBank.mp3SeekBackwardButton.getPressed();
    }

    protected void setFastFwButtonPressed(boolean bl) {
        this.modelBank.mp3SeekForwardButton.setPressed(bl);
    }

    protected boolean isFastFwButtonPressed() {
        return this.modelBank.mp3SeekForwardButton.getPressed();
    }

    protected void setMixButtonPressed(boolean bl) {
        this.modelBank.mp3MixModeButton.setPressed(bl);
    }

    protected void setScanButtonPressed(boolean bl) {
        this.modelBank.mp3ScanModeButton.setPressed(bl);
    }

    static boolean isFile(int n) {
        switch (n) {
            case 23: 
            case 24: 
            case 25: 
            case 26: {
                return true;
            }
        }
        return false;
    }

    static boolean isSpecialFolder(int n) {
        switch (n) {
            case 0: 
            case 1: 
            case 2: 
            case 3: 
            case 4: 
            case 5: 
            case 6: 
            case 7: 
            case 8: 
            case 9: 
            case 10: 
            case 11: 
            case 12: 
            case 13: 
            case 14: 
            case 15: 
            case 16: 
            case 17: 
            case 18: 
            case 19: 
            case 20: {
                return true;
            }
        }
        return false;
    }

    static int getDSEntryType(int n) {
        switch (n) {
            case 0: {
                return 6;
            }
            case 17: {
                return 11;
            }
            case 1: 
            case 2: 
            case 3: 
            case 4: 
            case 5: 
            case 6: 
            case 7: 
            case 8: 
            case 9: 
            case 10: 
            case 11: 
            case 12: 
            case 13: 
            case 18: 
            case 19: 
            case 20: {
                return 4;
            }
            case 21: {
                return 5;
            }
            case 22: {
                return 4;
            }
            case 14: {
                return 7;
            }
            case 15: {
                return 8;
            }
            case 16: {
                return 9;
            }
            case 24: {
                return 1;
            }
            case 25: {
                return 2;
            }
            case 26: {
                return 3;
            }
            case 27: {
                return 10;
            }
        }
        return 0;
    }

    static int getAppEntryType(int n) {
        switch (n) {
            case 6: {
                return 0;
            }
            case 5: {
                return 21;
            }
            case 11: {
                return 17;
            }
            case 4: {
                return 22;
            }
            case 7: {
                return 14;
            }
            case 8: {
                return 15;
            }
            case 9: {
                return 16;
            }
            case 0: 
            case 1: {
                return 24;
            }
            case 2: {
                return 25;
            }
            case 3: {
                return 26;
            }
            case 10: {
                return 27;
            }
        }
        return -1;
    }

    boolean isBrowsing() {
        return this.mainList.isBrowsing() || this.combiList.isBrowsing();
    }

    private void restartBrowsingTimeout(int n) {
        if (n == 1) {
            this.combiList.restartBrowsingTimeout();
        } else {
            this.mainList.restartBrowsingTimeout();
        }
    }

    private void cancelBrowsingTimeout() {
        this.mainList.cancelBrowsingTimeout();
        this.combiList.cancelBrowsingTimeout();
    }

    void restartFullscreenTimeout() {
        this.logger.main.log(1000000, 131701, (Object)this.CONTENT_NAME);
        this.fullScreenTimer.restart();
    }

    void fireFullscreenTimeout() {
        this.logger.main.log(1000000, 131702, (Object)this.CONTENT_NAME);
        this.timerListener.fireTimer(this.fullScreenTimer);
    }

    boolean hasBrowsingFolderChanged() {
        return this.browsingFolderChanged;
    }

    public boolean isBrowsingRootFolder() {
        return this.browsingFolderStack.length <= 1;
    }

    public boolean isBrowsingSubfolder() {
        return this.browsingFolderStack.length > 1;
    }

    public boolean isBrowsingPlaybackFolder() {
        return this.browsingPlaybackFolder;
    }

    public boolean isPlayingPlaylist() {
        return this.modelBank.dataPlayingPlaylistChoice.getValue() == 1;
    }

    public boolean isPlayingVideo() {
        return this.videoActive;
    }

    void jumpToCurrentTrack() {
        if (!this.isActive()) {
            return;
        }
        this.logger.main.log(1000000, 131703, (Object)this.CONTENT_NAME);
        if (this.currentTrackID == 0L) {
            this.logger.main.log(1000000, 131704, (Object)this.CONTENT_NAME);
            return;
        }
        this.cancelBrowsingTimeout();
        if (this.isBrowsingPlaybackFolder()) {
            DataListRow dataListRow = this.mainList.getRow(this.currentTrackComparator);
            DataListRow dataListRow2 = this.combiList.getRow(this.currentTrackComparator);
            if (dataListRow == null || dataListRow2 == null) {
                if (this.trackListLength > (long)(WINDOW_RADIUS << 1)) {
                    this.listRequestQueue.createListRequest(0, this.currentTrackID, 23, WINDOW_RADIUS);
                } else {
                    this.listRequestQueue.createListRequest(0, 0, this.trackListLength);
                }
            } else {
                this.mainList.setFocusedRow(dataListRow);
                this.combiList.setFocusedRow(dataListRow2);
                this.listModelGroup.flush();
            }
        } else {
            this.changeFolder(this.playbackFolderStack);
        }
    }

    private void updateFolderData() {
        String string;
        int n = 0;
        int n2 = 22;
        if (this.isBrowsingSubfolder()) {
            string = this.browsingFolderStack[this.browsingFolderStack.length - 1].getFilename();
            boolean bl = (this.browsingFolderStack[this.browsingFolderStack.length - 1].getFlags() & 0x10) == 16;
            n2 = DataContent.getAppEntryType(this.browsingFolderStack[this.browsingFolderStack.length - 1].getContentType());
            n = n2 + 1;
            if (bl) {
                int n3 = I18NEntryTypeMap.getEntryType(string);
                if (n3 != -1) {
                    n2 = n3;
                    n = n3 + 1;
                    string = I18NEntryTypeMap.getEntryString(n3);
                }
            } else if (DataContent.isSpecialFolder(n2)) {
                string = I18NEntryTypeMap.getEntryString(n2);
            }
        } else {
            string = this.modelBank.mediaNameLabel.getText();
        }
        this.modelBank.folderNameLabel.setText(string);
        this.modelBank.folderNameChoice.setValue(n);
        this.modelBank.dataFolderTypeChoice.setValue(n2);
        this.modelBank.folderDepthChoice.setValue(this.browsingFolderStack.length - 1);
        this.modelBank.combiDataFolderSymbolChoice.setValue(CombiDataListRow.getCombiFolderSymbol(n2));
        this.mediaPlayer.combiHandler.updateTitleLines();
    }



    private class TimerEventListener
    implements TimerListener {
        private TimerEventListener() {
        }

        public void cancelTimer(Timer timer) {
        }

        public void fireTimer(Timer timer) {
            if (timer == DataContent.this.fullScreenTimer) {
                timer.cancel();
                DataContent.this.logger.main.log(1000000, 131705, (Object)DataContent.this.CONTENT_NAME);
                ((DataContent)DataContent.this).modelBank.fullscreenEnabledChoice.setValue(1);
                DataContent.this.logger.sm.log(1000000, 131706, (Object)DataContent.this.CONTENT_NAME);
                ATIPServices.getHMIService().fireSMEvent(0, 20038);
            } else if (timer == DataContent.this.hkNextButtonTimer) {
                DataContent.this.logger.hmi.log(10000000, 131542, (Object)DataContent.this.CONTENT_NAME);
                if (DataContent.this.videoActive && !DataContent.this.playing) {
                    DataContent.this.slowFwd();
                } else {
                    DataContent.this.audioMgr.demute();
                    DataContent.this.fastFwd();
                }
            } else if (timer == DataContent.this.hkPrevButtonTimer) {
                DataContent.this.logger.hmi.log(10000000, 131543, (Object)DataContent.this.CONTENT_NAME);
                if (DataContent.this.videoActive && !DataContent.this.playing) {
                    DataContent.this.slowBwd();
                } else {
                    DataContent.this.audioMgr.demute();
                    DataContent.this.fastBwd();
                }
            } else {
                DataContent.this.logger.main.log(1000, 131707, (Object)DataContent.this.CONTENT_NAME, (Object)timer.getName());
            }
        }
    }

    private class ModelListener
    implements ButtonListener,
    ChoiceListener,
    RangeListener {
        private ModelListener() {
        }

        public void keyPressed(int n) {
            DataContent.this.logger.hmi.log(10000000, 131546, (Object)DataContent.this.CONTENT_NAME, (long)n);
            switch (n) {
                case 20040: {
                    DataContent.this.logger.hmi.log(10000000, 131547, (Object)DataContent.this.CONTENT_NAME);
                    break;
                }
                case 20147: {
                    DataContent.this.logger.hmi.log(10000000, 131548, (Object)DataContent.this.CONTENT_NAME);
                    if (!DataContent.this.seeking()) {
                        DataContent.this.audioMgr.demute();
                        DataContent.this.fastFwd();
                    }
                    break;
                }
                case 20146: {
                    DataContent.this.logger.hmi.log(10000000, 131549, (Object)DataContent.this.CONTENT_NAME);
                    if (!DataContent.this.seeking()) {
                        DataContent.this.audioMgr.demute();
                        DataContent.this.fastBwd();
                    }
                    break;
                }
                case 20107: {
                    DataContent.this.logger.hmi.log(10000000, 131550, (Object)DataContent.this.CONTENT_NAME);
                    if (!DataContent.this.seeking()) {
                        DataContent.this.hkNextButtonTimer.restart();
                    }
                    break;
                }
                case 20108: {
                    DataContent.this.logger.hmi.log(10000000, 131551, (Object)DataContent.this.CONTENT_NAME);
                    if (!DataContent.this.seeking()) {
                        DataContent.this.hkPrevButtonTimer.restart();
                    }
                    break;
                }
                case 20141: {
                    ((DataContent)DataContent.this).modelBank.mp3NextTrackButton.setPressed(true);
                    break;
                }
                case 20143: {
                    ((DataContent)DataContent.this).modelBank.mp3PrevTrackButton.setPressed(true);
                    break;
                }
                case 20039: {
                    DataContent.this.logger.hmi.log(10000000, 131708, (Object)DataContent.this.CONTENT_NAME);
                    DataContent.this.leaveFullScreen();
                    break;
                }
                case 20138: 
                case 20139: 
                case 20145: {
                    break;
                }
                default: {
                    DataContent.this.logger.hmi.log(100000, 131552, (Object)DataContent.this.CONTENT_NAME, (long)n);
                }
            }
        }

        public void keyTyped(int n) {
            DataContent.this.logger.hmi.log(10000000, 131531, (Object)DataContent.this.CONTENT_NAME, (long)n);
            switch (n) {
                case 20040: {
                    DataContent.this.logger.hmi.log(10000000, 131553, (Object)DataContent.this.CONTENT_NAME);
                    if (((DataContent)DataContent.this).modelBank.dataPlayPauseButton.getPressed() || DataContent.this.audioMgr.isMuted()) {
                        DataContent.this.audioMgr.demute();
                        break;
                    }
                    DataContent.this.audioMgr.mute();
                    break;
                }
                case 20141: {
                    DataContent.this.logger.hmi.log(10000000, 131554, (Object)DataContent.this.CONTENT_NAME);
                    if (DataContent.this.skipFwd()) {
                        DataContent.this.audioMgr.demute();
                        DataContent.this.play();
                    }
                    break;
                }
                case 20143: {
                    DataContent.this.logger.hmi.log(10000000, 131709, (Object)DataContent.this.CONTENT_NAME);
                    if (DataContent.this.skipBwd()) {
                        DataContent.this.audioMgr.demute();
                        DataContent.this.play();
                    }
                    break;
                }
                case 20139: {
                    DataContent.this.logger.hmi.log(10000000, 131556, (Object)DataContent.this.CONTENT_NAME);
                    if (DataContent.this.mixing) {
                        DataContent.this.stopMix();
                        break;
                    }
                    DataContent.this.startMix();
                    break;
                }
                case 20145: {
                    DataContent.this.logger.hmi.log(10000000, 131557, (Object)DataContent.this.CONTENT_NAME);
                    if (DataContent.this.scanning) {
                        DataContent.this.stopScan();
                        break;
                    }
                    DataContent.this.startScan();
                    break;
                }
                case 20138: {
                    DataContent.this.logger.hmi.log(10000000, 131710, (Object)DataContent.this.CONTENT_NAME);
                    DataContent.this.logger.sm.log(1000000, 131711, (Object)DataContent.this.CONTENT_NAME);
                    ((DataContent)DataContent.this).modelBank.mp3InfoButton.fireEvent(0);
                    break;
                }
                case 20028: {
                    DataContent.this.logger.hmi.log(10000000, 131712, (Object)DataContent.this.CONTENT_NAME);
                    if (DataContent.this.changeToParentFolder(1)) {
                        DataContent.this.combiList.restartBrowsingTimeout();
                    }
                    break;
                }
                case 20039: 
                case 20107: 
                case 20108: 
                case 20146: 
                case 20147: {
                    break;
                }
                default: {
                    DataContent.this.logger.hmi.log(100000, 131532, (Object)DataContent.this.CONTENT_NAME, (long)n);
                }
            }
        }

        public void keyReleased(int n) {
            DataContent.this.logger.hmi.log(10000000, 131533, (Object)DataContent.this.CONTENT_NAME, (long)n);
            switch (n) {
                case 20040: {
                    DataContent.this.logger.hmi.log(10000000, 131558, (Object)DataContent.this.CONTENT_NAME);
                    break;
                }
                case 20147: {
                    DataContent.this.logger.hmi.log(10000000, 131559, (Object)DataContent.this.CONTENT_NAME);
                    if (DataContent.this.seekingFwd()) {
                        DataContent.this.play();
                    }
                    break;
                }
                case 20146: {
                    DataContent.this.logger.hmi.log(10000000, 131560, (Object)DataContent.this.CONTENT_NAME);
                    if (DataContent.this.seekingBwd()) {
                        DataContent.this.play();
                    }
                    break;
                }
                case 20107: {
                    DataContent.this.logger.hmi.log(10000000, 131561, (Object)DataContent.this.CONTENT_NAME);
                    if (DataContent.this.hkNextButtonTimer.isRunning()) {
                        DataContent.this.hkNextButtonTimer.cancel();
                        if (DataContent.this.skipFwd()) {
                            DataContent.this.mainList.resetKeepTooltipFlag();
                            DataContent.this.mainList.clearTooltipData();
                            DataContent.this.jumpToCurrentTrackOnChange = true;
                            DataContent.this.audioMgr.demute();
                            DataContent.this.play();
                        }
                    }
                    else if (DataContent.this.seekingFwd()) {
                        DataContent.this.play();
                    }
                    break;
                }
                case 20108: {
                    DataContent.this.logger.hmi.log(10000000, 131562, (Object)DataContent.this.CONTENT_NAME);
                    if (DataContent.this.hkPrevButtonTimer.isRunning()) {
                        DataContent.this.hkPrevButtonTimer.cancel();
                        if (DataContent.this.skipBwd()) {
                            DataContent.this.mainList.resetKeepTooltipFlag();
                            DataContent.this.mainList.clearTooltipData();
                            DataContent.this.jumpToCurrentTrackOnChange = true;
                            DataContent.this.audioMgr.demute();
                            DataContent.this.play();
                        }
                    }
                    else if (DataContent.this.seekingBwd()) {
                        DataContent.this.play();
                    }
                    break;
                }
                case 20141: {
                    ((DataContent)DataContent.this).modelBank.mp3NextTrackButton.setPressed(false);
                    break;
                }
                case 20143: {
                    ((DataContent)DataContent.this).modelBank.mp3PrevTrackButton.setPressed(false);
                    break;
                }
                case 20039: 
                case 20138: 
                case 20139: 
                case 20145: {
                    break;
                }
                default: {
                    DataContent.this.logger.hmi.log(100000, 131534, (Object)DataContent.this.CONTENT_NAME, (long)n);
                }
            }
        }

        public void increment(int n, int n2) {
            DataContent.this.logger.hmi.log(10000000, 131713, (Object)DataContent.this.CONTENT_NAME, (long)n);
            switch (n) {
                case 20039: {
                    DataContent.this.logger.hmi.log(10000000, 131714, (Object)DataContent.this.CONTENT_NAME);
                    DataContent.this.leaveFullScreen();
                    break;
                }
                default: {
                    DataContent.this.logger.hmi.log(100000, 131715, (Object)DataContent.this.CONTENT_NAME, (long)n);
                }
            }
        }

        public void decrement(int n, int n2) {
            DataContent.this.logger.hmi.log(10000000, 131716, (Object)DataContent.this.CONTENT_NAME, (long)n);
            switch (n) {
                case 20039: {
                    DataContent.this.logger.hmi.log(10000000, 131717, (Object)DataContent.this.CONTENT_NAME);
                    DataContent.this.leaveFullScreen();
                    break;
                }
                default: {
                    DataContent.this.logger.hmi.log(100000, 131718, (Object)DataContent.this.CONTENT_NAME, (long)n);
                }
            }
        }

        public void itemSelected(int n, int n2, int n3) {
            DataContent.this.logger.hmi.log(10000000, 131535, (Object)DataContent.this.CONTENT_NAME, (long)n, (long)n2);
            switch (n) {
                default: 
            }
            DataContent.this.logger.hmi.log(100000, 131536, (Object)DataContent.this.CONTENT_NAME, (long)n);
        }
    }

    class SourceListener
    extends AbstractMultiMediaContent.MultiMediaDSIListener {
        static final int MAX_JUMP_TO_CURRENT_TRACK_RETRIES = 5;
        private int jumpToCurrentTrackRetries = 0;

        SourceListener() {
            super();
        }

        public void updateActiveMedia(long l, long l2, int n) {
            DataContent.this.cancelBrowsingTimeout();
            DataContent.this.browsingFolderStack = FOLDER_STACK_EMPTY;
            DataContent.this.playbackFolderStack = FOLDER_STACK_EMPTY;
            DataContent.this.mediaSrc.setDataState(true, false);
            DataContent.this.resetData();
            super.updateActiveMedia(l, l2, n);
            if (DataContent.this.settings.areInitialised()) {
                DataContent.this.configureSource();
            }
        }

        public void updateListSize(long l, int n) {
            DataContent.this.trackListLength = l & 0xFFFFFFFL;
            long l2 = l & 0xFFFFFFFFF0000000L;
            this.updateListSize(DataContent.this.trackListLength, (int)l2, n);
        }

        public void updateListSize(long l, int n, int n2) {
            DataContent.this.trackListLength = l;
            DataContent.this.listEntryIDAnchorsSupported = ((long)n & 0x20000000L) == 0L;
            DataContent.this.logger.dsi.log(10000000, 131564, (Object)DataContent.this.CONTENT_NAME, DataContent.this.trackListLength);
            DataContent.this.mainList.setLength(DataContent.this.trackListLength);
            DataContent.this.combiList.setLength(DataContent.this.trackListLength);
            if (DataContent.this.initialListUpdate && !DataContent.this.currentTrackComparator.isInitialised() && !DataContent.this.audioMgr.isAudioSuspended(DataContent.this.source)) {
                if (DataContent.this.isBrowsingSubfolder() || DataContent.this.trackListLength > 0L) {
                    DataContent.this.enableControls();
                }
                DataContent.this.updateFolderData();
                DataContent.this.browsingFolderChanged = false;
                return;
            }
            if (DataContent.this.trackListLength > 0L) {
                if (DataContent.this.browsingFolderChanged) {
                    if (DataContent.this.trackListLength > (long)(WINDOW_RADIUS << 1)) {
                        if (DataContent.this.isBrowsing()) {
                            if (DataContent.this.previousSubfolderComparator.isInitialised()) {
                                DataContent.this.listRequestQueue.createListRequest(0, DataContent.this.previousSubfolderComparator.getEntryID(), DataContent.this.previousSubfolderComparator.getEntryType(), WINDOW_RADIUS / 2);
                            } else {
                                DataContent.this.listRequestQueue.createListRequest(0, 0, WINDOW_RADIUS);
                            }
                        } else if (DataContent.this.currentTrackID != 0L) {
                            DataContent.this.listRequestQueue.createListRequest(0, DataContent.this.currentTrackID, 23, WINDOW_RADIUS);
                        } else {
                            DataContent.this.listRequestQueue.createListRequest(0, 0, WINDOW_RADIUS << 1);
                        }
                    } else {
                        DataContent.this.listRequestQueue.createListRequest(0, 0, DataContent.this.trackListLength);
                    }
                } else {
                    this.processListUpdate();
                }
                if (!DataContent.this.controlsEnabled) {
                    DataContent.this.enableControls();
                }
            } else {
                ListEntry[] listEntryArray = new ListEntry[]{};
                DataContent.this.mainList.updateList(listEntryArray, 0);
                DataContent.this.combiList.updateList(listEntryArray, 0);
                ((DataContent)DataContent.this).modelBank.playableFilesAvailableChoice.setValue(0);
                DataContent.this.updateFolderData();
                DataContent.this.listModelGroup.flush();
                if (DataContent.this.isBrowsingRootFolder()) {
                    DataContent.this.mediaSrc.setDataState(false, false);
                    DataContent.this.disableControls();
                    DataContent.this.setVideoMode(false);
                } else {
                    DataContent.this.mediaSrc.setDataState(false, true);
                    DataContent.this.enableControls();
                }
                DataContent.this.mediaPlayer.sourceCtrl.flushActiveMediaGroup();
                DataContent.this.browsingFolderChanged = false;
            }
        }

        private void processListUpdate() {
            if (DataContent.this.listRequestPending) {
                DataContent.this.listUpdated = true;
                return;
            }
            DataContent.this.listUpdated = false;
            if (DataContent.this.trackListLength > (long)(WINDOW_RADIUS << 1)) {
                if (DataContent.this.isBrowsing()) {
                    if (DataContent.this.mainList.focusEquals(DataContent.this.combiList)) {
                        DataContent.this.listRequestQueue.createListRequest(0, ((DataContent)DataContent.this).mainList.focusedRowComparator.getEntryID(), ((DataContent)DataContent.this).mainList.focusedRowComparator.getEntryType(), WINDOW_RADIUS);
                    } else {
                        DataContent.this.listRequestQueue.createListRequest(1, ((DataContent)DataContent.this).mainList.focusedRowComparator.getEntryID(), ((DataContent)DataContent.this).mainList.focusedRowComparator.getEntryType(), WINDOW_RADIUS);
                        DataContent.this.listRequestQueue.createListRequest(2, ((DataContent)DataContent.this).combiList.focusedRowComparator.getEntryID(), ((DataContent)DataContent.this).combiList.focusedRowComparator.getEntryType(), WINDOW_RADIUS);
                    }
                } else if (DataContent.this.currentTrackID != 0L) {
                    DataContent.this.listRequestQueue.createListRequest(0, DataContent.this.currentTrackID, 23, WINDOW_RADIUS);
                } else {
                    DataContent.this.listRequestQueue.createListRequest(0, 0, WINDOW_RADIUS << 1);
                }
            } else {
                DataContent.this.listRequestQueue.createListRequest(0, 0, DataContent.this.trackListLength);
            }
        }

        /*
         * WARNING - Removed try catching itself - possible behaviour change.
         */
        public void responseList(ListEntry[] listEntryArray, int n) {
            DataContent.this.logDSIEvent("track list update", false);
            ListRequest listRequest = DataContent.this.listRequestQueue.requestProcessed();
            if (DataContent.this.changingFolder) {
                DataContent.this.logger.dsi.log(10000000, 131719, (Object)DataContent.this.CONTENT_NAME);
                return;
            }
            if (listRequest == null) {
                DataContent.this.logger.dsi.log(10000000, "[MC %1] ignore track list as no request was running", (Object)DataContent.this.CONTENT_NAME);
                return;
            }
            if (listRequest.isDiscarded()) {
                DataContent.this.logger.dsi.log(10000000, "[MC %1] ignore track list as request was discarded", (Object)DataContent.this.CONTENT_NAME);
                return;
            }
            DataContent.this.listRequestPending = false;
            DataContent.this.initialListUpdate = false;
            try {
                DataContent.this.logger.dsi.log(100000000, 131571, (Object)DataContent.this.CONTENT_NAME, (long)n, (long)listEntryArray.length);
                if (VMOptions.isContentDebugOutputEnabled()) {
                    synchronized (System.err) {
                        System.err.println();
                        System.err.println("track list (i" + n + ", l" + listEntryArray.length + "):");
                        for (int i = 0; i < listEntryArray.length; ++i) {
                            System.err.println("e" + listEntryArray[i].getEntryID() + " t" + listEntryArray[i].getContentType() + " f" + listEntryArray[i].getFlags() + " '" + listEntryArray[i].getFilename() + "' | '" + listEntryArray[i].getTitle() + "'");
                        }
                        System.err.println();
                    }
                }
                if (listRequest.getClient() == 3 || listRequest.getClient() == 4) {
                    if (listEntryArray == null || listEntryArray.length <= 0) {
                        return;
                    }
                    int n2 = 0;
                    if (DataContent.this.source == 9 || DataContent.this.source == 6) {
                        n2 = 1;
                    } else {
                        n2 = DataContent.this.settings.getTrackDisplayMode();
                    }
                    String string = "";
                    String string2 = listEntryArray[0].getFilename();
                    String string3 = listEntryArray[0].getTitle();
                    boolean bl = (listEntryArray[0].getFlags() & 0x10) == 16;
                    int n3 = DataContent.getAppEntryType(listEntryArray[0].getContentType());
                    if (!DataContent.isFile(n3)) {
                        string = string2;
                        if (bl) {
                            int n4 = I18NEntryTypeMap.getEntryType(string2);
                            if (n4 != -1) {
                                string = I18NEntryTypeMap.getEntryString(n4);
                            }
                        } else if (DataContent.isSpecialFolder(n3)) {
                            string = I18NEntryTypeMap.getEntryString(n3);
                        }
                    } else {
                        if (string3 == null || string3.length() == 0) {
                            string3 = string2;
                        }
                        if (n2 == 1) {
                            string = string3;
                        } else {
                            string = string2;
                        }
                    }
                    DataContent.this.mainList.getFastScrollingHandler().setLabel(n, string);
                    DataContent.this.combiList.getFastScrollingHandler().setLabel(n, string);
                    return;
                }
                if ((long)(n + listEntryArray.length) > DataContent.this.trackListLength) {
                    int n5 = (int)DataContent.this.trackListLength - listEntryArray.length;
                    if (n5 < 0) {
                        n5 = 0;
                    }
                    DataContent.this.logger.dsi.log(10000, "[MC %1] received corrupt device track list index i%2, index corrected to %3", (Object)DataContent.this.CONTENT_NAME, (long)n, (long)n5);
                    n = n5;
                }
                ((DataContent)DataContent.this).modelBank.playableFilesAvailableChoice.setValue(listEntryArray.length > 0 ? 1 : 0);
                if (listRequest.getClient() == 1 || listRequest.getClient() == 0) {
                    DataContent.this.mainList.updateList(listEntryArray, n);
                }
                if (listRequest.getClient() == 2 || listRequest.getClient() == 0) {
                    DataContent.this.combiList.updateList(listEntryArray, n);
                }
                if (DataContent.this.browsingFolderChanged) {
                    DataContent.this.updateFolderData();
                }
                DataContent.this.listModelGroup.flush();
                DataContent.this.listModelGroup.remove(((DataContent)DataContent.this).modelBank.dataTrackInfoTooltip);
                if (!DataContent.this.isBrowsingSubfolder() && listEntryArray.length == 0) {
                    DataContent.this.mediaSrc.setDataState(false, false);
                    DataContent.this.disableControls();
                } else {
                    DataContent.this.mediaSrc.setDataState(false, true);
                }
                DataContent.this.mediaPlayer.sourceCtrl.flushActiveMediaGroup();
            }
            catch (NullPointerException nullPointerException) {
                DataContent.this.logger.dsi.log(10000, 131573, (Object)DataContent.this.CONTENT_NAME, (Throwable)nullPointerException);
            }
            DataContent.this.browsingFolderChanged = false;
            DataContent.this.previousSubfolderComparator.clear();
            if (DataContent.this.listUpdated) {
                this.processListUpdate();
            }
        }

        public void updateBrowseFolder(ListEntry[] listEntryArray, int n) {
            DataContent.this.logDSIEvent("active browsing folder update", false);
            if (listEntryArray.length < 1) {
                DataContent.this.logger.dsi.log(10000, 131721, (Object)DataContent.this.CONTENT_NAME);
                return;
            }
            ListEntry listEntry = listEntryArray[listEntryArray.length - 1];
            DataContent.this.logger.dsi.log(100000000, 131722, (Object)DataContent.this.CONTENT_NAME, listEntry.getEntryID(), (long)(listEntryArray.length - 1));
            if (DataContent.this.explicitFolderChange && listEntryArray.length == DataContent.this.browsingFolderStack.length - 1) {
                ListEntry listEntry2 = DataContent.this.browsingFolderStack[DataContent.this.browsingFolderStack.length - 1];
                boolean bl = (listEntry2.getFlags() & 0x10) == 16;
                int n3 = DataContent.getAppEntryType(listEntry2.getContentType());
                int n2;
                if (!DataContent.isFile(n3) && bl && (n2 = I18NEntryTypeMap.getEntryType(listEntry2.getFilename())) != -1) {
                    n3 = n2;
                }
                DataContent.this.previousSubfolderComparator.setEntry(listEntry2.getEntryID(), n3);
            } else {
                DataContent.this.previousSubfolderComparator.clear();
            }
            DataContent.this.browsingFolderStack = listEntryArray;
            DataContent.this.changingFolder = false;
            DataContent.this.explicitFolderChange = false;
            DataContent.this.browsingFolderChanged = true;
            DataContent.this.mainList.resetVisibleLineOffset();
            DataContent.this.combiList.resetVisibleLineOffset();
            DataContent.this.listUpdated = false;
            if (DataContent.this.playbackFolderStack.length < 1) {
                DataContent.this.playbackFolderStack = DataContent.this.browsingFolderStack;
            }
            this.checkIfBrowsingPlaybackFolder();
        }

        public void updatePlaybackFolder(ListEntry[] listEntryArray, int n) {
            DataContent.this.logDSIEvent("active playback folder update", false);
            if (listEntryArray.length == 0) {
                DataContent.this.logger.dsi.log(10000, 131723, (Object)DataContent.this.CONTENT_NAME);
                DataContent.this.playbackFolderStack = DataContent.this.browsingFolderStack;
            } else {
                ListEntry listEntry = listEntryArray[listEntryArray.length - 1];
                DataContent.this.logger.dsi.log(100000000, 131724, (Object)DataContent.this.CONTENT_NAME, listEntry.getEntryID(), (long)(listEntryArray.length - 1));
                DataContent.this.playbackFolderStack = listEntryArray;
            }
            DataContent.this.playbackFolderChanged = true;
            this.checkIfBrowsingPlaybackFolder();
        }

        /*
         * WARNING - Removed try catching itself - possible behaviour change.
         */
        public void responseDetailInfo(EntryInfo entryInfo) {
            String string = "";
            DataContent.this.logDSIEvent("detailInfo update", false);
            long l = entryInfo.getEntryID();
            String string2 = entryInfo.getTitle();
            if (string2 == null || string2.length() == 0) {
                string2 = entryInfo.getFilename();
            }
            boolean bl = false;
            if (l == DataContent.this.currentTrackID) {
                int n = entryInfo.getContentType();
                if (n == 2) {
                    DataContent.this.logger.dsi.log(100000000, 131725, (Object)DataContent.this.CONTENT_NAME, (long)n);
                    DataContent.this.setVideoMode(true);
                    ((DataContent)DataContent.this).modelBank.dataFiletypeChoice.setValue(1);
                } else {
                    DataContent.this.logger.dsi.log(100000000, 131726, (Object)DataContent.this.CONTENT_NAME, (long)n);
                    DataContent.this.setVideoMode(false);
                    ((DataContent)DataContent.this).modelBank.dataFiletypeChoice.setValue(0);
                }
                ((DataContent)DataContent.this).modelBank.dataFilenameLabel.setText(entryInfo.getFilename());
                ((DataContent)DataContent.this).modelBank.dataTitleLabel.setText(string2);
                ((DataContent)DataContent.this).modelBank.trackNameLabel.setText(string2);
                DataContent.this.mediaPlayer.combiHandler.updateTitleLines();
                ((DataContent)DataContent.this).tagBuffer[0] = string2;
                String string3 = entryInfo.getArtist();
                if (string3 == null || string3.length() == 0) {
                    string3 = "";
                } else {
                    bl = true;
                }
                ((DataContent)DataContent.this).tagBuffer[1] = string3;
                String string4 = entryInfo.getAlbum();
                if (string4 == null || string4.length() == 0) {
                    string4 = "";
                } else {
                    bl = true;
                }
                ((DataContent)DataContent.this).tagBuffer[2] = string4;
                long l2 = entryInfo.getTrackNo();
                if (l2 > 0L) {
                    ((DataContent)DataContent.this).tagBuffer[3] = String.valueOf(l2);
                    long l3 = entryInfo.getNumTracks();
                    if (l3 > 0L) {
                        ((DataContent)DataContent.this).tagBuffer[3] = DataContent.this.tagBuffer[3] + '/' + String.valueOf(l3);
                    }
                } else {
                    ((DataContent)DataContent.this).tagBuffer[3] = null;
                }
                String string5 = entryInfo.getYear();
                if (string5 == null || string5.length() == 0 || string5.equals("0")) {
                    string5 = "";
                } else {
                    bl = true;
                }
                ((DataContent)DataContent.this).tagBuffer[4] = string5;
                String string6 = entryInfo.getGenre();
                if (string6 == null || string6.length() == 0) {
                    string6 = "";
                } else {
                    bl = true;
                }
                ((DataContent)DataContent.this).tagBuffer[5] = string6;
                String string7 = entryInfo.getComments();
                if (string7 == null || string7.length() == 0) {
                    string7 = "";
                } else {
                    bl = true;
                }
                ((DataContent)DataContent.this).tagBuffer[6] = string7;
                long l4 = entryInfo.getPlaytime();
                if (l4 > 0L) {
                    ((DataContent)DataContent.this).tagBuffer[7] = AbstractMultiMediaContent.toTimeString(l4);
                } else {
                    ((DataContent)DataContent.this).tagBuffer[7] = null;
                }
                long l5 = entryInfo.getAvgBitrate();
                if (l5 > 0L) {
                    ((DataContent)DataContent.this).tagBuffer[8] = String.valueOf(l5) + " kBit/s";
                } else {
                    ((DataContent)DataContent.this).tagBuffer[8] = null;
                }
                long l6 = entryInfo.getSamplingrate();
                if (l6 > 0L) {
                    ((DataContent)DataContent.this).tagBuffer[9] = String.valueOf(l6) + " kHz";
                } else {
                    ((DataContent)DataContent.this).tagBuffer[9] = null;
                }
                if (VMOptions.isContentDebugOutputEnabled()) {
                    synchronized (System.err) {
                        System.err.println();
                        System.err.println("track detail Info (e" + entryInfo.getEntryID() + ")");
                        for (int i = 0; i < DataContent.this.tagBuffer.length; ++i) {
                            System.err.println("..." + DataContent.this.tagBuffer[i]);
                        }
                        System.err.println();
                    }
                }
                ((DataContent)DataContent.this).modelBank.mediaId3ArtistLabel.setText(DataContent.this.tagBuffer[1]);
                ((DataContent)DataContent.this).modelBank.mediaId3AlbumLabel.setText(DataContent.this.tagBuffer[2]);
                ((DataContent)DataContent.this).modelBank.mediaId3YearLabel.setText(DataContent.this.tagBuffer[4]);
                ((DataContent)DataContent.this).modelBank.mediaId3GenreLabel.setText(DataContent.this.tagBuffer[5]);
                ((DataContent)DataContent.this).modelBank.mediaId3CommentLabel.setText(DataContent.this.tagBuffer[6]);
                ListModelApp listModelApp = ((DataContent)DataContent.this).modelBank.id3TagList;
                if (bl) {
                    String string8 = DataContent.this.tagBuffer[0];
                    ListCell[] listCellArray = new ListCell[listModelApp.getMaxColumns()];
                    int n2 = listModelApp.getLength();
                    if (string8 != null && string8.length() > 0) {
                        if (0 < n2) {
                            listModelApp.getRow(0, listCellArray);
                            ((IntegerListCell)listCellArray[0]).setValue(0);
                            ((TextListCell)listCellArray[1]).setText(string8);
                            listModelApp.setRow(0, listCellArray);
                        } else {
                            listCellArray[0] = new IntegerListCell(0);
                            listCellArray[1] = new TextListCell(string8);
                            listModelApp.addRow(listCellArray);
                        }
                    }
                } else {
                    listModelApp.clear();
                }
                listModelApp.setStatus(1);
                DataListRow dataListRow;
                if (DataContent.this.mainList.focusedCurrentTrack() && (dataListRow = DataContent.this.mainList.getFocusedRow()) != null && dataListRow.isAudioEntry() && !dataListRow.isCorrupted() && !dataListRow.isDRMprotected()) {
                    string3 = entryInfo.getArtist();
                    if (string3 != null && string3.length() == 0) {
                        string3 = null;
                    }
                    if (string4 != null && string4.length() == 0) {
                        string4 = null;
                    }
                    DataContent.this.mainList.updateTooltipData(string2, string3, string4, ((DataContent)DataContent.this).modelBank.mp3TimeLabel.getText());
                }
            }
        }

        public void updatePlaybackState(int n, int n2) {
            super.updatePlaybackState(n, n2);
            switch (n) {
                case 5: 
                case 6: 
                case 7: {
                    ((DataContent)DataContent.this).modelBank.dataPlayPauseButton.setPressed(true);
                    break;
                }
                case 3: {
                    if (DataContent.this.initialListUpdate) {
                        DataContent.this.logger.benchmark.log(100000, "[Startup] first playbackstate playing of media");
                    }
                }
                case 8: 
                case 9: 
                case 10: {
                    ((DataContent)DataContent.this).modelBank.dataPlayPauseButton.setPressed(false);
                    break;
                }
                default:
            }
        }

        public void updatePlayPosition(long l, int n, int n2) {
            this.updatePlayPosition(l, n, n, n2);
        }

        public void updatePlayPosition(long l, int n, int n2, int n3) {
            DataContent.this.logDSIEvent("play position update", true);
            try {
                long l2 = l;
                String string = null;
                boolean bl = false;
                if (n >= 0) {
                    bl = l == DataContent.this.currentTrackID && !DataContent.this.playbackFolderChanged && n < DataContent.this.currentPlayTime;
                    DataContent.this.currentPlayTime = n;
                    string = AbstractMultiMediaContent.toTimeString(DataContent.this.currentPlayTime);
                    DataContent.this.logger.dsiPeriodic.log(100000000, 131574, (Object)DataContent.this.CONTENT_NAME, (Object)string, l2);
                } else {
                    DataContent.this.logger.dsiPeriodic.log(10000, 131575, (Object)DataContent.this.CONTENT_NAME, (long)n);
                    DataContent.this.logger.dsiPeriodic.log(100000000, 131576, (Object)DataContent.this.CONTENT_NAME, l2);
                }
                if (l2 == 0L) {
                    DataContent.this.logger.dsiPeriodic.log(10000, 131727, (Object)DataContent.this.CONTENT_NAME, l2);
                    return;
                }
                if (DataContent.this.initialListUpdate) {
                    DataContent.this.logger.benchmark.log(100000, "[Startup] first play position of media");
                }
                if (l2 != DataContent.this.currentTrackID || DataContent.this.playbackFolderChanged) {
                    this.jumpToCurrentTrackRetries = 0;
                    DataContent.this.playbackFolderChanged = false;
                    DataContent.this.logger.main.log(1000000, 131728, (Object)DataContent.this.CONTENT_NAME, l2);
                    if (DataContent.this.currentTrackID != 0L) {
                        DataContent.this.setTrackTime(null);
                    }
                    boolean bl4 = DataContent.this.mainList.focusedCurrentTrack();
                    boolean bl5 = DataContent.this.combiList.focusedCurrentTrack();
                    boolean bl6 = !DataContent.this.currentTrackComparator.isInitialised();
                    DataContent.this.currentTrackID = l2;
                    DataContent.this.currentTrackComparator.setID(DataContent.this.currentTrackID);
                    DataListRow dataListRow2 = null;
                    DataListRow dataListRow3 = null;
                    if (!DataContent.this.browsingFolderChanged) {
                        if (bl4 && bl5 || bl6 || DataContent.this.jumpToCurrentTrackOnChange) {
                            if (!DataContent.this.combiList.isBrowsing() || !DataContent.this.isBrowsingPlaybackFolder()) {
                                DataContent.this.jumpToCurrentTrack();
                            } else {
                                DataContent.this.joinListCursors(0);
                            }
                            DataContent.this.jumpToCurrentTrackOnChange = false;
                            dataListRow2 = DataContent.this.mainList.setSelection(DataContent.this.currentTrackComparator);
                            dataListRow3 = DataContent.this.combiList.setSelection(DataContent.this.currentTrackComparator);
                        } else if (!DataContent.this.isBrowsingPlaybackFolder()) {
                            DataContent.this.mainList.setSelection(null);
                            DataContent.this.combiList.setSelection(null);
                            if (!DataContent.this.isBrowsing()) {
                                DataContent.this.jumpToCurrentTrack();
                            }
                        } else if (!DataContent.this.isBrowsing()) {
                            DataContent.this.jumpToCurrentTrack();
                            dataListRow2 = DataContent.this.mainList.setSelection(DataContent.this.currentTrackComparator);
                            dataListRow3 = DataContent.this.combiList.setSelection(DataContent.this.currentTrackComparator);
                        } else {
                            if (bl4) {
                                DataContent.this.mainList.joinListCursors();
                            }
                            if (bl5) {
                                DataContent.this.combiList.joinListCursors();
                            }
                            dataListRow2 = DataContent.this.mainList.setSelection(DataContent.this.currentTrackComparator);
                            dataListRow3 = DataContent.this.combiList.setSelection(DataContent.this.currentTrackComparator);
                        }
                    }
                    if (dataListRow2 != null) {
                        DataContent.this.listModelGroup.add(((DataContent)DataContent.this).modelBank.dataFilenameLabel);
                        DataContent.this.listModelGroup.add(((DataContent)DataContent.this).modelBank.dataTitleLabel);
                        DataContent.this.listModelGroup.add(((DataContent)DataContent.this).modelBank.trackNameLabel);
                        ((DataContent)DataContent.this).modelBank.dataFilenameLabel.setText(dataListRow2.getFileName());
                        ((DataContent)DataContent.this).modelBank.dataTitleLabel.setText(dataListRow2.getTitle());
                        ((DataContent)DataContent.this).modelBank.trackNameLabel.setText(dataListRow2.getTitle());
                    } else if (dataListRow3 != null) {
                        DataContent.this.listModelGroup.add(((DataContent)DataContent.this).modelBank.dataFilenameLabel);
                        DataContent.this.listModelGroup.add(((DataContent)DataContent.this).modelBank.dataTitleLabel);
                        DataContent.this.listModelGroup.add(((DataContent)DataContent.this).modelBank.trackNameLabel);
                        ((DataContent)DataContent.this).modelBank.dataFilenameLabel.setText(dataListRow3.getFileName());
                        ((DataContent)DataContent.this).modelBank.dataTitleLabel.setText(dataListRow3.getTitle());
                        ((DataContent)DataContent.this).modelBank.trackNameLabel.setText(dataListRow3.getTitle());
                    }
                    if (DataContent.this.isBrowsingPlaybackFolder()) {
                        DataListRow dataListRow = DataContent.this.mainList.getRow(DataContent.this.currentTrackComparator);
                        if (dataListRow != null) {
                            DataContent.this.listModelGroup.add(((DataContent)DataContent.this).modelBank.dataTrackInfoTooltip);
                            String string2 = dataListRow.getTitle();
                            if (string2 == null || string2.length() == 0) {
                                string2 = dataListRow.getFileName();
                            }
                            DataContent.this.mainList.updateTooltipData(string2, null, null, null);
                        }
                    }
                    DataContent.this.continueScan();
                    DataContent.this.requestDetailInfo();
                    if (DataContent.this.mainList.focusedCurrentTrack()) {
                        DataContent.this.mainList.cancelBrowsingTimeout();
                    }
                    if (DataContent.this.combiList.focusedCurrentTrack()) {
                        DataContent.this.combiList.cancelBrowsingTimeout();
                    }
                    boolean bl3 = DataContent.this.isPlayingPlaylist();
                    boolean bl2 = this.checkIfPlayingPlaylist();
                    if (bl3 != bl2) {
                        DataContent.this.repeatModeChanged();
                    }
                } else if (bl) {
                    DataContent.this.logger.main.log(1000000, 131729, (Object)DataContent.this.CONTENT_NAME, l2);
                    DataContent.this.combiList.setSelection(DataContent.this.currentTrackComparator);
                    if (DataContent.this.jumpToCurrentTrackOnChange) {
                        if (!DataContent.this.combiList.isBrowsing() || !DataContent.this.isBrowsingPlaybackFolder()) {
                            DataContent.this.jumpToCurrentTrack();
                        } else {
                            DataContent.this.joinListCursors(0);
                        }
                        DataContent.this.jumpToCurrentTrackOnChange = false;
                    }
                } else if (!(DataContent.this.isBrowsing() || DataContent.this.mainList.focusedCurrentTrack() && DataContent.this.combiList.focusedCurrentTrack())) {
                    if (this.jumpToCurrentTrackRetries < 5) {
                        ++this.jumpToCurrentTrackRetries;
                        DataContent.this.jumpToCurrentTrack();
                    }
                } else {
                    this.jumpToCurrentTrackRetries = 0;
                }
                if (string != null) {
                    DataContent.this.setTrackTime(string);
                }
                DataContent.this.listModelGroup.flush();
                DataContent.this.listModelGroup.remove(((DataContent)DataContent.this).modelBank.dataTrackInfoTooltip);
                DataContent.this.listModelGroup.remove(((DataContent)DataContent.this).modelBank.dataFilenameLabel);
                DataContent.this.listModelGroup.remove(((DataContent)DataContent.this).modelBank.dataTitleLabel);
                DataContent.this.listModelGroup.remove(((DataContent)DataContent.this).modelBank.trackNameLabel);
            }
            catch (NullPointerException nullPointerException) {
                DataContent.this.logger.dsiPeriodic.log(10000, 131730, (Object)DataContent.this.CONTENT_NAME, (Throwable)nullPointerException);
            }
        }

        public void updatePlaybackModeList(PlaybackMode[] playbackModeArray, int n) {
            super.updatePlaybackModeList(playbackModeArray, n);
            DataContent.this.settings.scopeListChanged();
            DataContent.this.repeatModeChanged();
        }

        public void updatePlaybackMode(int n, int n2) {
            ((DataContent)DataContent.this).logDSIEvent((String)((String)"playback mode update"), (boolean)((boolean)false));
            int n3 = 0;
            while (n3 < ((DataContent)DataContent.this).playbackModes.length) {
                PlaybackMode playbackMode = ((DataContent)DataContent.this).playbackModes[n3];
                if (playbackMode.getModeID() == n) {
                    int n5 = 0;
                    if (!DataContent.this.isPlayingPlaylist()) {
                        int n4 = playbackMode.getScope();
                        switch (n4) {
                            case 2: {
                                n5 = 0;
                                ((DataContent)DataContent.this).settings.updateRepeatMode((int)n5);
                                break;
                            }
                            case 3: {
                                n5 = 1;
                                ((DataContent)DataContent.this).settings.updateRepeatMode((int)n5);
                                break;
                            }
                            case 5: {
                                n5 = 2;
                                ((DataContent)DataContent.this).settings.updateRepeatMode((int)n5);
                                break;
                            }
                            case 4: {
                                n5 = 3;
                                ((DataContent)DataContent.this).settings.updateRepeatMode((int)n5);
                                break;
                            }
                            case 1: {
                                n5 = 4;
                                ((DataContent)DataContent.this).settings.updateRepeatMode((int)n5);
                                break;
                            }
                            default: {
                                DataContent.this.logger.dsi.log((int)10000, (int)131579, (Object)DataContent.this.CONTENT_NAME, (long)((long)n5));
                                break;
                            }
                        }
                    } else {
                        n5 = 3;
                    }
                    int n6;
                    if (((n6 = playbackMode.getModeFlag()) & 2) == 2) {
                        DataContent.this.mediaPlayer.getContentManager().setMixState((boolean)true);
                    } else {
                        DataContent.this.mediaPlayer.getContentManager().setMixState((boolean)false);
                    }
                    if (((DataContent)DataContent.this).getPlaybackModeID((int)((int)n5), (boolean)((boolean)true)) == -1) {
                        ((DataContent)DataContent.this).modelBank.mp3MixModeButton.setStatus((int)3);
                    }
                    else {
                        ((DataContent)DataContent.this).modelBank.mp3MixModeButton.setStatus((int)1);
                    }
                    break;
                }
                ++n3;
            }
        }

        public void updateVideoFormat(long l, int n) {
            int n2;
            DataContent.this.logDSIEvent("video format update", false);
            switch ((int)l) {
                case 5: {
                    n2 = 0;
                    break;
                }
                case 1: {
                    n2 = 1;
                    break;
                }
                case 2: {
                    n2 = 2;
                    break;
                }
                case 3: {
                    n2 = 3;
                    break;
                }
                case 4: {
                    n2 = 4;
                    break;
                }
                default: {
                    n2 = -1;
                }
            }
            DataContent.this.settings.updatePictureFormat(n2);
        }

        private boolean checkIfBrowsingPlaybackFolder() {
            boolean bl = true;
            if (DataContent.this.browsingFolderStack != DataContent.this.playbackFolderStack) {
                bl = false;
                if (DataContent.this.browsingFolderStack.length == DataContent.this.playbackFolderStack.length) {
                    bl = true;
                    for (int i = DataContent.this.browsingFolderStack.length - 1; i >= 0; --i) {
                        if (DataContent.this.browsingFolderStack[i].getContentType() != DataContent.this.playbackFolderStack[i].getContentType()) {
                            bl = false;
                            break;
                        }
                        if (DataContent.this.browsingFolderStack[i].getEntryID() != DataContent.this.playbackFolderStack[i].getEntryID()) {
                            bl = false;
                            break;
                        }
                    }
                }
            }
            DataContent.this.browsingPlaybackFolder = bl;
            return DataContent.this.browsingPlaybackFolder;
        }

        private boolean checkIfPlayingPlaylist() {
            boolean bl = DataContent.this.playbackFolderStack.length > 0 && DataContent.this.playbackFolderStack[DataContent.this.playbackFolderStack.length - 1].getContentType() == 5;
            ((DataContent)DataContent.this).modelBank.dataPlayingPlaylistChoice.setValue(bl ? 1 : 0);
            return bl;
        }

        public void asyncException(int n, String string, int n2) {
            DataContent.this.logger.dsi.log(10000, "[MS %1] received asynchronous exception (e%3: %2) for r" + n2, (Object)DataContent.this.CONTENT_NAME, (Object)string, (long)n);
            if (n2 == 1021 || n2 == 2004) {
                DataContent.this.listRequestPending = false;
                DataContent.this.listRequestQueue.requestProcessed();
                if (DataContent.this.listUpdated) {
                    DataContent.this.listUpdated = false;
                    this.processListUpdate();
                }
            }
            if (n2 == 1018) {
                DataContent.this.changingFolder = false;
            }
        }
    }
}

