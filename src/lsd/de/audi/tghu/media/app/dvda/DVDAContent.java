/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.dvda;

import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.ChoiceListener;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.model.ListModel;
import de.audi.atip.hmi.model.LongListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.media.app.MediaPlayer;
import de.audi.tghu.media.app.MediaSource;
import de.audi.tghu.media.app.content.AbstractMultiMediaContent;
import de.audi.tghu.media.app.dvda.DVDASettings;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.media.ListEntry;
import org.dsi.ifc.media.PlaybackMode;

public class DVDAContent
extends AbstractMultiMediaContent {
    private static final ListEntry[] FOLDER_STACK_EMPTY = new ListEntry[0];
    public static final int GROUP_LIST_COLUMNS = 3;
    public static final int TRACK_LIST_COLUMNS = 5;
    public static final int COL_ENTRY_TYPE = 0;
    public static final int COL_ENTRY_ID = 1;
    public static final int COL_GROUP = 2;
    public static final int COL_TRACK = 2;
    public static final int COL_PLAY_TIME = 3;
    public static final int COL_RECORD_SET = 4;
    public static final int REC_SET_GO_UP = 0;
    public static final int REC_SET_TRACK = 1;
    private static final ListCell[] GO_UP_ROW = new ListCell[5];
    private DVDASettings settings;
    private ModelListener modelListener = new ModelListener();
    private TimerEventListener timerListener = new TimerEventListener();
    private Timer hkNextButtonTimer = new Timer("mediaHKNextButtonTimer", 5, null, this.timerListener, 500L, true);
    private Timer hkPrevButtonTimer = new Timer("mediaHKPrevButtonTimer", 5, null, this.timerListener, 500L, true);
    private ListEntry[] browsingFolderStack = FOLDER_STACK_EMPTY;
    private ListEntry[] playbackFolderStack = FOLDER_STACK_EMPTY;
    private ListEntry[] groupListFolderStack = null;
    private ListEntry[] lastGroupFolderStack = null;
    private boolean browsingPlaybackGroup = false;
    private ListModelApp playbackTrackList = new ListModel(-1);

    public DVDAContent(MediaPlayer mediaPlayer) {
        super(mediaPlayer, 3, "DVD-audio", false);
        this.sourceListener = new SourceListener();
        this.initModels();
        this.settings = new DVDASettings(this);
    }

    private void initModels() {
        this.modelBank.dvdaGroupList.setListListener(this.modelListener);
        this.modelBank.dvdaGroupList.setMaxColumns(3);
        this.modelBank.dvdaGroupList.setMaxRows(10);
        this.modelBank.dvdaGroupList.setStatus(0);
        this.modelBank.dvdaTrackList.setListListener(this.modelListener);
        this.modelBank.dvdaTrackList.setMaxColumns(5);
        this.modelBank.dvdaTrackList.setMaxRows(100);
        this.modelBank.dvdaTrackList.setStatus(0);
        this.modelBank.dvdaPlayPauseButton.setButtonListener(this.modelListener);
        this.modelBank.dvdaNextTrackButton.setButtonListener(this.modelListener);
        this.modelBank.dvdaPrevTrackButton.setButtonListener(this.modelListener);
        this.modelBank.dvdaSeekForwardButton.setButtonListener(this.modelListener);
        this.modelBank.dvdaSeekBackwardButton.setButtonListener(this.modelListener);
        this.modelBank.dvdaMixModeButton.setButtonListener(this.modelListener);
        this.modelBank.dvdaMenuButton.setButtonListener(this.modelListener);
        this.modelBank.dvdaGroupLabel.setText("");
        this.modelBank.dvdaTrackLabel.setText("");
        this.modelBank.dvdaTrackNumberLabel.setText("-");
        this.modelBank.dvdaTimeLabel.setText("-:-");
    }

    public void resetData() {
        this.browsingFolderStack = FOLDER_STACK_EMPTY;
        this.playbackFolderStack = FOLDER_STACK_EMPTY;
        this.groupListFolderStack = null;
        this.lastGroupFolderStack = null;
        this.modelBank.dvdaGroupList.clear();
        this.modelBank.dvdaGroupList.setStatus(0);
        this.modelBank.dvdaTrackList.clear();
        this.modelBank.dvdaTrackList.setStatus(0);
        this.playbackTrackList.clear();
        this.modelBank.dvdaTrackLabel.setText("");
        this.modelBank.dvdaTrackNumberLabel.setText("-");
        this.modelBank.dvdaTimeLabel.setText("-:-");
        this.currentTrackID = 0L;
        this.currentTrackNo = -1;
        this.modelBank.dvdaPlayPauseButton.setPressed(false);
        this.modelBank.dvdaNextTrackButton.setPressed(false);
        this.modelBank.dvdaPrevTrackButton.setPressed(false);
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

    public void activate(MediaSource mediaSource) {
        if (this.source != mediaSource.getSource()) {
            super.activate(mediaSource);
            int n = this.settings.getRepeatMode();
            this.settings.updateRepeatMode(n);
            this.mediaSrc.setDataState(true, false);
            this.mediaPlayer.sourceCtrl.flushActiveMediaGroup();
            this.resetData();
        } else {
            super.activate(mediaSource);
        }
    }

    public void deactivate() {
        super.deactivate();
        this.resetData();
    }

    public void resetControls() {
        this.logger.main.log(1000000, 131537, (Object)this.CONTENT_NAME);
        this.play();
        this.modelBank.dvdaNextTrackButton.setPressed(false);
        this.modelBank.dvdaPrevTrackButton.setPressed(false);
    }

    public ButtonListener getHardKeyListener() {
        return this.modelListener;
    }

    public boolean hasTrack(int n) {
        return n < this.playbackTrackList.getLength();
    }

    public boolean setTrackNo(int n) {
        long l = this.getTrackID(n);
        if (l != 0L) {
            return this.setTrack(l);
        }
        return false;
    }

    public boolean setRepeatMode(int n) {
        if (this.settings.updateRepeatMode(n)) {
            return this.repeatModeChanged();
        }
        return false;
    }

    public int getRepeatMode() {
        return this.settings.getRepeatMode();
    }

    boolean repeatModeChanged() {
        int n = this.settings.getRepeatMode();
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

    private void configureSource() {
    }

    private int getTrackNumber(long l) {
        int n = this.playbackTrackList.getLength();
        int n2 = 0;
        while (n2 < n) {
            LongListCell longListCell = (LongListCell)this.playbackTrackList.getCell((int)n2, (int)1);
            if (longListCell.getValue() == l) {
                return n2;
            }
            ++n2;
        }
        return -1;
    }

    private long getTrackID(int n) {
        if (n < this.playbackTrackList.getLength()) {
            LongListCell longListCell = (LongListCell)this.playbackTrackList.getCell(n, 1);
            return longListCell.getValue();
        }
        return 0L;
    }

    private String getTrackName(int n) {
        if (this.playbackTrackList.getLength() == 0) {
            return "";
        }
        try {
            TextListCell textListCell = (TextListCell)this.playbackTrackList.getCell(n, 2);
            return textListCell.getText();
        }
        catch (IndexOutOfBoundsException indexOutOfBoundsException) {
            this.logger.main.log(10000, 131541, (Object)this.CONTENT_NAME, (long)n, (long)this.playbackTrackList.getLength(), (Throwable)indexOutOfBoundsException);
            return "Titel " + n;
        }
    }

    private void setTrackTime(int n, String string) {
        if (string.length() > 0) {
            this.modelBank.dvdaTimeLabel.setText(string);
        } else {
            this.modelBank.dvdaTimeLabel.setText("-:-");
        }
        if (this.playbackTrackList.getLength() == 0) {
            return;
        }
        try {
            TextListCell textListCell = (TextListCell)this.playbackTrackList.getCell(n, 3);
            textListCell.setText(string);
            this.playbackTrackList.setCell(n, 3, textListCell);
            if (this.browsingPlaybackGroup) {
                this.modelBank.dvdaTrackList.setCell(n + this.modelBank.dvdaTrackList.getLength() - this.playbackTrackList.getLength(), 3, textListCell);
            }
        }
        catch (IndexOutOfBoundsException indexOutOfBoundsException) {
            this.logger.main.log(10000, 131541, (Object)this.CONTENT_NAME, (long)n, (long)this.playbackTrackList.getLength(), (Throwable)indexOutOfBoundsException);
        }
    }

    private boolean changeFolder(ListEntry[] listEntryArray) {
        this.logger.dsi.log(10000000, 131682, (Object)this.CONTENT_NAME, (Object)listEntryArray[listEntryArray.length - 1].getFilename(), listEntryArray[listEntryArray.length - 1].getEntryID());
        try {
            this.sourceDSI.changeFolder(listEntryArray);
            return true;
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logger.dsi.log(10000, 131683, (Object)this.CONTENT_NAME, (Throwable)dSINonFatalException);
        }
        catch (DSIFatalException dSIFatalException) {
            this.logger.dsi.log(10000, 131684, (Object)this.CONTENT_NAME, (Throwable)dSIFatalException);
        }
        return false;
    }

    private boolean changeGroup(ListEntry listEntry) {
        if (this.browsingFolderStack.length < 2 || this.browsingFolderStack[1].getEntryID() != listEntry.getEntryID()) {
            ListEntry[] listEntryArray = new ListEntry[2];
            listEntryArray[0] = this.groupListFolderStack[0];
            listEntryArray[1] = listEntry;
            if (this.changeFolder(listEntryArray)) {
                this.modelBank.dvdaTrackList.setStatus(0);
                return true;
            }
            return false;
        }
        return true;
    }

    private boolean requestGroupList() {
        if (this.groupListFolderStack != null) {
            return this.changeFolder(this.groupListFolderStack);
        }
        return false;
    }

    private boolean requestLastGroup() {
        if (this.lastGroupFolderStack != null) {
            return this.changeFolder(this.lastGroupFolderStack);
        }
        return false;
    }

    protected void setFastFwButtonPressed(boolean bl) {
        this.modelBank.dvdaSeekForwardButton.setPressed(bl);
    }

    protected boolean isFastFwButtonPressed() {
        return this.modelBank.dvdaSeekForwardButton.getPressed();
    }

    protected void setFastBwButtonPressed(boolean bl) {
        this.modelBank.dvdaSeekBackwardButton.setPressed(bl);
    }

    protected boolean isFastBwButtonPressed() {
        return this.modelBank.dvdaSeekBackwardButton.getPressed();
    }

    protected void setMixButtonPressed(boolean bl) {
        this.modelBank.dvdaMixModeButton.setPressed(bl);
    }

    protected void setScanButtonPressed(boolean bl) {
    }





    static {
        DVDAContent.GO_UP_ROW[4] = new IntegerListCell(0);
        DVDAContent.GO_UP_ROW[1] = new LongListCell(0L);
        DVDAContent.GO_UP_ROW[0] = new IntegerListCell(0);
        DVDAContent.GO_UP_ROW[2] = new TextListCell("Go up");
        DVDAContent.GO_UP_ROW[3] = new TextListCell("");
    }

    private class TimerEventListener
    implements TimerListener {
        private TimerEventListener() {
        }

        public void cancelTimer(Timer timer) {
        }

        public void fireTimer(Timer timer) {
            if (timer == DVDAContent.this.hkNextButtonTimer) {
                DVDAContent.this.logger.hmi.log(10000000, 131542, (Object)DVDAContent.this.CONTENT_NAME);
                DVDAContent.this.fastFwd();
            } else if (timer == DVDAContent.this.hkPrevButtonTimer) {
                DVDAContent.this.logger.hmi.log(10000000, 131543, (Object)DVDAContent.this.CONTENT_NAME);
                DVDAContent.this.fastBwd();
            }
        }
    }

    private class ModelListener
    implements ListListener,
    ChoiceListener,
    ButtonListener {
        private ModelListener() {
        }

        public void keyPressed(int n) {
            DVDAContent.this.logger.hmi.log(10000000, 131546, (Object)DVDAContent.this.CONTENT_NAME, (long)n);
            switch (n) {
                case 20084: {
                    DVDAContent.this.logger.hmi.log(10000000, 131547, (Object)DVDAContent.this.CONTENT_NAME);
                    break;
                }
                case 20089: {
                    DVDAContent.this.logger.hmi.log(10000000, 131548, (Object)DVDAContent.this.CONTENT_NAME);
                    DVDAContent.this.audioMgr.demute();
                    DVDAContent.this.fastFwd();
                    break;
                }
                case 20088: {
                    DVDAContent.this.logger.hmi.log(10000000, 131549, (Object)DVDAContent.this.CONTENT_NAME);
                    DVDAContent.this.audioMgr.demute();
                    DVDAContent.this.fastBwd();
                    break;
                }
                case 20107: {
                    DVDAContent.this.logger.hmi.log(10000000, 131550, (Object)DVDAContent.this.CONTENT_NAME);
                    DVDAContent.this.audioMgr.demute();
                    DVDAContent.this.hkNextButtonTimer.restart();
                    break;
                }
                case 20108: {
                    DVDAContent.this.logger.hmi.log(10000000, 131551, (Object)DVDAContent.this.CONTENT_NAME);
                    DVDAContent.this.audioMgr.demute();
                    DVDAContent.this.hkPrevButtonTimer.restart();
                    break;
                }
                case 20083: {
                    ((DVDAContent)DVDAContent.this).modelBank.dvdaNextTrackButton.setPressed(true);
                    break;
                }
                case 20085: {
                    ((DVDAContent)DVDAContent.this).modelBank.dvdaPrevTrackButton.setPressed(true);
                    break;
                }
                case 20082: {
                    break;
                }
                case 20081: {
                    break;
                }
                default: {
                    DVDAContent.this.logger.hmi.log(100000, 131552, (Object)DVDAContent.this.CONTENT_NAME, (long)n);
                }
            }
        }

        public void keyTyped(int n) {
            DVDAContent.this.logger.hmi.log(10000000, 131531, (Object)DVDAContent.this.CONTENT_NAME, (long)n);
            switch (n) {
                case 20084: {
                    DVDAContent.this.logger.hmi.log(10000000, 131553, (Object)DVDAContent.this.CONTENT_NAME);
                    if (((DVDAContent)DVDAContent.this).modelBank.dvdaPlayPauseButton.getPressed()) {
                        DVDAContent.this.audioMgr.demute();
                        break;
                    }
                    DVDAContent.this.audioMgr.mute();
                    break;
                }
                case 20083: {
                    DVDAContent.this.logger.hmi.log(10000000, 131554, (Object)DVDAContent.this.CONTENT_NAME);
                    if (DVDAContent.this.skipFwd()) {
                        DVDAContent.this.audioMgr.demute();
                        DVDAContent.this.play();
                    }
                    break;
                }
                case 20085: {
                    DVDAContent.this.logger.hmi.log(10000000, 131709, (Object)DVDAContent.this.CONTENT_NAME);
                    if (DVDAContent.this.skipBwd()) {
                        DVDAContent.this.audioMgr.demute();
                        DVDAContent.this.play();
                    }
                    break;
                }
                case 20082: {
                    DVDAContent.this.logger.hmi.log(10000000, 131556, (Object)DVDAContent.this.CONTENT_NAME);
                    if (DVDAContent.this.mixing) {
                        DVDAContent.this.stopMix();
                        break;
                    }
                    DVDAContent.this.startMix();
                    break;
                }
                case 20081: {
                    break;
                }
                case 20088: 
                case 20089: 
                case 20107: 
                case 20108: {
                    break;
                }
                default: {
                    DVDAContent.this.logger.hmi.log(100000, 131532, (Object)DVDAContent.this.CONTENT_NAME, (long)n);
                }
            }
        }

        public void keyReleased(int n) {
            DVDAContent.this.logger.hmi.log(10000000, 131533, (Object)DVDAContent.this.CONTENT_NAME, (long)n);
            switch (n) {
                case 20084: {
                    DVDAContent.this.logger.hmi.log(10000000, 131558, (Object)DVDAContent.this.CONTENT_NAME);
                    break;
                }
                case 20089: {
                    DVDAContent.this.logger.hmi.log(10000000, 131559, (Object)DVDAContent.this.CONTENT_NAME);
                    if (DVDAContent.this.seeking()) {
                        DVDAContent.this.play();
                    }
                    break;
                }
                case 20088: {
                    DVDAContent.this.logger.hmi.log(10000000, 131560, (Object)DVDAContent.this.CONTENT_NAME);
                    if (DVDAContent.this.seeking()) {
                        DVDAContent.this.play();
                    }
                    break;
                }
                case 20107: {
                    DVDAContent.this.logger.hmi.log(10000000, 131561, (Object)DVDAContent.this.CONTENT_NAME);
                    if (DVDAContent.this.hkNextButtonTimer.isRunning()) {
                        DVDAContent.this.hkNextButtonTimer.cancel();
                        if (DVDAContent.this.skipFwd()) {
                            DVDAContent.this.play();
                        }
                        break;
                    }
                    if (DVDAContent.this.seeking()) {
                        DVDAContent.this.play();
                    }
                    break;
                }
                case 20108: {
                    DVDAContent.this.logger.hmi.log(10000000, 131562, (Object)DVDAContent.this.CONTENT_NAME);
                    if (DVDAContent.this.hkPrevButtonTimer.isRunning()) {
                        DVDAContent.this.hkPrevButtonTimer.cancel();
                        if (DVDAContent.this.skipBwd()) {
                            DVDAContent.this.play();
                        }
                        break;
                    }
                    if (DVDAContent.this.seeking()) {
                        DVDAContent.this.play();
                    }
                    break;
                }
                case 20083: {
                    ((DVDAContent)DVDAContent.this).modelBank.dvdaNextTrackButton.setPressed(false);
                    break;
                }
                case 20085: {
                    ((DVDAContent)DVDAContent.this).modelBank.dvdaPrevTrackButton.setPressed(false);
                    break;
                }
                case 20082: {
                    break;
                }
                case 20081: {
                    break;
                }
                default: {
                    DVDAContent.this.logger.hmi.log(100000, 131534, (Object)DVDAContent.this.CONTENT_NAME, (long)n);
                }
            }
        }

        public void itemFocused(int n, int n2, int n3) {
            DVDAContent.this.logger.hmi.log(10000000, 131829, (Object)DVDAContent.this.CONTENT_NAME, (long)n, (long)n2);
            switch (n) {
                case 20077: 
                case 20091: {
                    break;
                }
                default: {
                    DVDAContent.this.logger.hmi.log(100000, 131536, (Object)DVDAContent.this.CONTENT_NAME, (long)n);
                }
            }
        }

        public void itemSelected(int n, int n2, int n3) {
            DVDAContent.this.logger.hmi.log(10000000, 131535, (Object)DVDAContent.this.CONTENT_NAME, (long)n, (long)n2);
            switch (n) {
                case 20077: {
                    ListEntry listEntry = new ListEntry();
                    listEntry.entryID = ((LongListCell)((DVDAContent)DVDAContent.this).modelBank.dvdaGroupList.getCell(n2, 1)).getValue();
                    listEntry.contentType = ((IntegerListCell)((DVDAContent)DVDAContent.this).modelBank.dvdaGroupList.getCell(n2, 0)).getValue();
                    listEntry.filename = ((TextListCell)((DVDAContent)DVDAContent.this).modelBank.dvdaGroupList.getCell(n2, 2)).getText();
                    if (DVDAContent.this.changeGroup(listEntry)) {
                        ((DVDAContent)DVDAContent.this).modelBank.dvdaGroupList.fireEvent(0);
                    }
                    break;
                }
                case 20091: {
                    if (((IntegerListCell)((DVDAContent)DVDAContent.this).modelBank.dvdaTrackList.getCell(n2, 4)).getValue() == 0) {
                        ((DVDAContent)DVDAContent.this).modelBank.dvdaTrackList.fireEvent(0);
                        break;
                    }
                    DVDAContent.this.setTrack(((LongListCell)DVDAContent.this.modelBank.dvdaTrackList.getCell(n2, 1)).getValue());
                    DVDAContent.this.audioMgr.demute();
                    break;
                }
                default: {
                    DVDAContent.this.logger.hmi.log(100000, 131536, (Object)DVDAContent.this.CONTENT_NAME, (long)n);
                }
            }
        }

        public void itemReleased(int n, int n2, int n3) {
            DVDAContent.this.logger.hmi.log(10000000, 131830, (Object)DVDAContent.this.CONTENT_NAME, (long)n, (long)n2);
            switch (n) {
                case 20077: 
                case 20091: {
                    break;
                }
                default: {
                    DVDAContent.this.logger.hmi.log(100000, 131536, (Object)DVDAContent.this.CONTENT_NAME, (long)n);
                }
            }
        }
    }

    private class SourceListener
    extends AbstractMultiMediaContent.MultiMediaDSIListener {
        private SourceListener() {
            super();
        }

        public void updateActiveMedia(long l, long l2, int n) {
            DVDAContent.this.mediaSrc.setDataState(true, false);
            DVDAContent.this.resetData();
            super.updateActiveMedia(l, l2, n);
            if (DVDAContent.this.settings.areInitialised()) {
                DVDAContent.this.configureSource();
            }
        }

        public void updateListSize(long l, int n) {
            DVDAContent.this.logger.dsi.log(10000000, 131564, (Object)DVDAContent.this.CONTENT_NAME, l);
            if (l > 0L) {
                try {
                    DVDAContent.this.logger.dsi.log(10000000, 131565, (Object)DVDAContent.this.CONTENT_NAME);
                    DVDAContent.this.sourceDSI.requestList(0L, 0, 0, l);
                }
                catch (DSINonFatalException dSINonFatalException) {
                    DVDAContent.this.logger.dsi.log(10000, 131566, (Object)DVDAContent.this.CONTENT_NAME, (Throwable)dSINonFatalException);
                }
                catch (DSIFatalException dSIFatalException) {
                    DVDAContent.this.logger.dsi.log(10000, 131567, (Object)DVDAContent.this.CONTENT_NAME, (Throwable)dSIFatalException);
                }
            } else {
                if (this.isGroupListUpdate()) {
                    ((DVDAContent)DVDAContent.this).modelBank.dvdaGroupList.clear();
                    ((DVDAContent)DVDAContent.this).modelBank.dvdaGroupList.setStatus(0);
                    DVDAContent.this.requestLastGroup();
                } else {
                    ((DVDAContent)DVDAContent.this).modelBank.dvdaTrackList.clear();
                    if (((DVDAContent)DVDAContent.this).modelBank.dvdaGroupList.getLength() > 1) {
                        ((DVDAContent)DVDAContent.this).modelBank.dvdaTrackList.addRow(GO_UP_ROW);
                    }
                    if (DVDAContent.this.browsingPlaybackGroup) {
                        DVDAContent.this.playbackTrackList.clear();
                        if (((DVDAContent)DVDAContent.this).modelBank.dvdaGroupList.getLength() > 1) {
                            DVDAContent.this.playbackTrackList.addRow(GO_UP_ROW);
                        }
                    }
                }
                DVDAContent.this.mediaSrc.setDataState(false, true);
                DVDAContent.this.mediaPlayer.sourceCtrl.flushActiveMediaGroup();
            }
        }

        public void responseList(ListEntry[] listEntryArray, int n) {
            DVDAContent.this.logDSIEvent("track list update", false);
            try {
                DVDAContent.this.logger.dsi.log(100000000, 131571, (Object)DVDAContent.this.CONTENT_NAME, (long)n, (long)listEntryArray.length);
                if (listEntryArray.length == 0) {
                    if (this.isGroupListUpdate()) {
                        ((DVDAContent)DVDAContent.this).modelBank.dvdaGroupList.clear();
                        ((DVDAContent)DVDAContent.this).modelBank.dvdaGroupList.setStatus(0);
                        DVDAContent.this.requestLastGroup();
                    } else {
                        ((DVDAContent)DVDAContent.this).modelBank.dvdaTrackList.clear();
                        if (((DVDAContent)DVDAContent.this).modelBank.dvdaGroupList.getLength() > 1) {
                            ((DVDAContent)DVDAContent.this).modelBank.dvdaTrackList.addRow(GO_UP_ROW);
                        }
                        if (DVDAContent.this.browsingPlaybackGroup) {
                            DVDAContent.this.playbackTrackList.clear();
                            if (((DVDAContent)DVDAContent.this).modelBank.dvdaGroupList.getLength() > 1) {
                                DVDAContent.this.playbackTrackList.addRow(GO_UP_ROW);
                            }
                        }
                        ((DVDAContent)DVDAContent.this).modelBank.dvdaTrackList.setStatus(1);
                    }
                } else if (this.isGroupListUpdate()) {
                    ListModelApp listModelApp = ((DVDAContent)DVDAContent.this).modelBank.dvdaGroupList;
                    listModelApp.beginTransaction();
                    listModelApp.clear();
                    ListCell[] listCellArray = new ListCell[listModelApp.getMaxColumns()];
                    for (int i = 0; i < listEntryArray.length; ++i) {
                        if (listEntryArray[i] == null) {
                            DVDAContent.this.logger.dsi.log(10000, 131572, (Object)DVDAContent.this.CONTENT_NAME, (long)i);
                            return;
                        }
                        long l = listEntryArray[i].getEntryID();
                        int n2 = listEntryArray[i].getContentType();
                        String string = listEntryArray[i].getFilename();
                        listCellArray[1] = new LongListCell(l);
                        listCellArray[0] = new IntegerListCell(n2);
                        listCellArray[2] = new TextListCell(string);
                        listModelApp.addRow(listCellArray);
                    }
                    listModelApp.setStatus(1);
                    listModelApp.endTransaction();
                    DVDAContent.this.requestLastGroup();
                } else {
                    ListModelApp listModelApp;
                    if (DVDAContent.this.browsingPlaybackGroup) {
                        listModelApp = DVDAContent.this.playbackTrackList;
                    } else {
                        listModelApp = ((DVDAContent)DVDAContent.this).modelBank.dvdaTrackList;
                        listModelApp.beginTransaction();
                    }
                    listModelApp.clear();
                    if (((DVDAContent)DVDAContent.this).modelBank.dvdaGroupList.getLength() > 1) {
                        listModelApp.addRow(GO_UP_ROW);
                    }
                    ListCell[] listCellArray = new ListCell[listModelApp.getMaxColumns()];
                    int n3;
                    for (n3 = 0; n3 < listEntryArray.length; ++n3) {
                        if (listEntryArray[n3] == null) {
                            DVDAContent.this.logger.dsi.log(10000, 131572, (Object)DVDAContent.this.CONTENT_NAME, (long)n3);
                            return;
                        }
                        long l = listEntryArray[n3].getEntryID();
                        int n4 = listEntryArray[n3].getContentType();
                        int n5 = n3 + 1;
                        String string = listEntryArray[n3].getTitle();
                        listCellArray[4] = new IntegerListCell(1);
                        listCellArray[1] = new LongListCell(l);
                        listCellArray[0] = new IntegerListCell(n4);
                        listCellArray[2] = new TextListCell((n5 < 10 ? "0" : "") + n5 + " - " + string);
                        listCellArray[3] = new TextListCell("");
                        listModelApp.addRow(listCellArray);
                    }
                    if (DVDAContent.this.browsingPlaybackGroup) {
                        listModelApp = ((DVDAContent)DVDAContent.this).modelBank.dvdaTrackList;
                        listModelApp.beginTransaction();
                        listModelApp.clear();
                        n3 = DVDAContent.this.playbackTrackList.getLength();
                        for (int i = 0; i < n3; ++i) {
                            DVDAContent.this.playbackTrackList.getRow(i, listCellArray);
                            listModelApp.addRow(listCellArray);
                        }
                        listModelApp.setSelected(DVDAContent.this.currentTrackNo);
                        listModelApp.endTransaction();
                    } else {
                        listModelApp.setSelected(-1);
                        listModelApp.endTransaction();
                    }
                    ((DVDAContent)DVDAContent.this).modelBank.dvdaTrackList.setStatus(1);
                }
                DVDAContent.this.mediaSrc.setDataState(false, true);
                DVDAContent.this.mediaPlayer.sourceCtrl.flushActiveMediaGroup();
            }
            catch (NullPointerException nullPointerException) {
                DVDAContent.this.logger.dsi.log(10000, 131573, (Object)DVDAContent.this.CONTENT_NAME, (Throwable)nullPointerException);
            }
            if (((DVDAContent)DVDAContent.this).modelBank.dvdaGroupList.getLength() == 0) {
                DVDAContent.this.requestGroupList();
            }
        }

        public void updateBrowseFolder(ListEntry[] listEntryArray, int n) {
            DVDAContent.this.logDSIEvent("active browsing folder update", false);
            if (listEntryArray.length < 1 || listEntryArray.length > 2) {
                DVDAContent.this.logger.dsi.log(10000, 131831, (Object)DVDAContent.this.CONTENT_NAME, (Object)(listEntryArray.length < 1 ? "empty stack" : "depth > 2"));
                return;
            }
            if (DVDAContent.this.groupListFolderStack == null) {
                DVDAContent.this.groupListFolderStack = new ListEntry[1];
            }
            ((DVDAContent)DVDAContent.this).groupListFolderStack[0] = listEntryArray[0];
            if (listEntryArray.length == 2) {
                DVDAContent.this.lastGroupFolderStack = listEntryArray;
            }
            ListEntry listEntry = listEntryArray[listEntryArray.length - 1];
            DVDAContent.this.logger.dsi.log(100000000, 131722, (Object)DVDAContent.this.CONTENT_NAME, listEntry.getEntryID(), (long)(listEntryArray.length - 1));
            DVDAContent.this.browsingFolderStack = listEntryArray;
            if (DVDAContent.this.playbackFolderStack.length < 1) {
                DVDAContent.this.playbackFolderStack = DVDAContent.this.browsingFolderStack;
            }
            this.checkIfBrowsingPlaybackGroup();
        }

        public void updatePlaybackFolder(ListEntry[] listEntryArray, int n) {
            DVDAContent.this.logDSIEvent("active playback folder update", false);
            ListEntry listEntry = listEntryArray[listEntryArray.length - 1];
            DVDAContent.this.logger.dsi.log(100000000, 131724, (Object)DVDAContent.this.CONTENT_NAME, listEntry.getEntryID(), (long)(listEntryArray.length - 1));
            DVDAContent.this.playbackFolderStack = listEntryArray;
            if (DVDAContent.this.lastGroupFolderStack == null) {
                DVDAContent.this.lastGroupFolderStack = DVDAContent.this.playbackFolderStack;
            }
            this.checkIfBrowsingPlaybackGroup();
            if (DVDAContent.this.browsingPlaybackGroup) {
                int n2 = 0;
                if (((DVDAContent)DVDAContent.this).modelBank.dvdaGroupList.getLength() > 1) {
                    n2 = 1;
                }
                int n3 = ((DVDAContent)DVDAContent.this).modelBank.dvdaTrackList.getLength();
                ListCell[] listCellArray = new ListCell[((DVDAContent)DVDAContent.this).modelBank.dvdaTrackList.getMaxColumns()];
                for (int i = 0; i < n3 - n2; ++i) {
                    ((DVDAContent)DVDAContent.this).modelBank.dvdaTrackList.getRow(i + n2, listCellArray);
                    if (i < DVDAContent.this.playbackTrackList.getLength()) {
                        DVDAContent.this.playbackTrackList.setRow(i, listCellArray);
                        continue;
                    }
                    DVDAContent.this.playbackTrackList.addRow(listCellArray);
                }
            }
        }

        public void updatePlaybackState(int n, int n2) {
            super.updatePlaybackState(n, n2);
            switch (n) {
                case 5: 
                case 6: 
                case 7: {
                    ((DVDAContent)DVDAContent.this).modelBank.dvdaPlayPauseButton.setPressed(true);
                    break;
                }
                case 3: 
                case 8: 
                case 9: 
                case 10: {
                    ((DVDAContent)DVDAContent.this).modelBank.dvdaPlayPauseButton.setPressed(false);
                    break;
                }
                default:
            }
        }

        public void updatePlaybackModeList(PlaybackMode[] playbackModeArray, int n) {
            super.updatePlaybackModeList(playbackModeArray, n);
            DVDAContent.this.settings.scopeListChanged();
            DVDAContent.this.repeatModeChanged();
        }

        public void updatePlaybackMode(int n, int n2) {
            DVDAContent.this.logDSIEvent("playback mode update", false);
            for (int i = 0; i < DVDAContent.this.playbackModes.length; ++i) {
                PlaybackMode playbackMode = DVDAContent.this.playbackModes[i];
                if (playbackMode.getModeID() == n) {
                    int n3 = playbackMode.getScope();
                    switch (n3) {
                        case 2: {
                            DVDAContent.this.settings.updateRepeatMode(0);
                            break;
                        }
                        case 3: {
                            DVDAContent.this.settings.updateRepeatMode(1);
                            break;
                        }
                        case 5: {
                            DVDAContent.this.settings.updateRepeatMode(2);
                            break;
                        }
                        case 4: {
                            DVDAContent.this.settings.updateRepeatMode(3);
                            break;
                        }
                        case 1: {
                            DVDAContent.this.settings.updateRepeatMode(4);
                            break;
                        }
                        default: {
                            DVDAContent.this.logger.dsi.log(10000, 131579, (Object)DVDAContent.this.CONTENT_NAME, (long)n3);
                        }
                    }
                    int n4 = playbackMode.getModeFlag();
                    if ((n4 & 2) == 2) {
                        DVDAContent.this.mediaPlayer.getContentManager().setMixState(true);
                        break;
                    }
                    DVDAContent.this.mediaPlayer.getContentManager().setMixState(false);
                    break;
                }
            }
        }

        public void updatePlayPosition(long l, int n, int n2) {
            DVDAContent.this.logDSIEvent("play position update", true);
            String string = null;
            if (n >= 0) {
                DVDAContent.this.currentPlayTime = n;
                string = AbstractMultiMediaContent.toTimeString(DVDAContent.this.currentPlayTime);
                DVDAContent.this.logger.dsi.log(100000000, 131574, (Object)DVDAContent.this.CONTENT_NAME, (Object)string, l);
            } else {
                DVDAContent.this.logger.dsi.log(10000, 131575, (Object)DVDAContent.this.CONTENT_NAME, (long)n);
                DVDAContent.this.logger.dsi.log(100000000, 131576, (Object)DVDAContent.this.CONTENT_NAME, l);
            }
            if (l != DVDAContent.this.currentTrackID) {
                int n3 = DVDAContent.this.getTrackNumber(l);
                if (n3 < 0) {
                    DVDAContent.this.logger.dsi.log(10000, 131577, (Object)DVDAContent.this.CONTENT_NAME, l);
                    return;
                }
                DVDAContent.this.logger.main.log(1000000, 131578, (Object)DVDAContent.this.CONTENT_NAME, (long)n3);
                if (DVDAContent.this.currentTrackNo >= 0) {
                    DVDAContent.this.setTrackTime(DVDAContent.this.currentTrackNo, "");
                }
                DVDAContent.this.currentTrackID = l;
                DVDAContent.this.currentTrackNo = n3;
                ((DVDAContent)DVDAContent.this).modelBank.dvdaTrackLabel.setText(DVDAContent.this.getTrackName(DVDAContent.this.currentTrackNo));
                ((DVDAContent)DVDAContent.this).modelBank.dvdaTrackNumberLabel.setText("Ti. " + Integer.toString(DVDAContent.this.currentTrackNo + 1));
                ((DVDAContent)DVDAContent.this).modelBank.dvdaTrackList.setSelected(DVDAContent.this.currentTrackNo);
                DVDAContent.this.continueScan();
            }
            if (string != null) {
                DVDAContent.this.setTrackTime(DVDAContent.this.currentTrackNo, string);
            }
        }

        private boolean isGroupListUpdate() {
            return DVDAContent.this.browsingFolderStack.length < 2;
        }

        private boolean checkIfBrowsingPlaybackGroup() {
            boolean bl = true;
            if (DVDAContent.this.browsingFolderStack != DVDAContent.this.playbackFolderStack) {
                bl = false;
                if (DVDAContent.this.browsingFolderStack.length == DVDAContent.this.playbackFolderStack.length) {
                    bl = true;
                    for (int i = DVDAContent.this.browsingFolderStack.length - 1; i >= 0; --i) {
                        if (DVDAContent.this.browsingFolderStack[i].getContentType() != DVDAContent.this.playbackFolderStack[i].getContentType()) {
                            bl = false;
                            break;
                        }
                        if (DVDAContent.this.browsingFolderStack[i].getEntryID() != DVDAContent.this.playbackFolderStack[i].getEntryID()) {
                            bl = false;
                            break;
                        }
                    }
                }
            }
            DVDAContent.this.browsingPlaybackGroup = bl;
            return DVDAContent.this.browsingPlaybackGroup;
        }

        public void updateListSize(long l, int n, int n2) {
        }

        public void updatePlayPosition(long l, int n, int n2, int n3) {
        }
    }
}

