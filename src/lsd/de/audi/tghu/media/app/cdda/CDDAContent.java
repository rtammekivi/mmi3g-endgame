/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.cdda;

import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.ChoiceListener;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.model.LongListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.media.app.ATIPServices;
import de.audi.tghu.media.app.MediaPlayer;
import de.audi.tghu.media.app.MediaSource;
import de.audi.tghu.media.app.cdda.CDDASettings;
import de.audi.tghu.media.app.content.AbstractMultiMediaContent;
import de.audi.tghu.media.app.content.FastScrollingHandler;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.media.ListEntry;
import org.dsi.ifc.media.PlaybackMode;
import de.audi.atip.hmi.modelaccess.ButtonModelApp;
import de.audi.atip.hmi.modelaccess.FastScrollingModelApp;
import de.audi.atip.hmi.modelaccess.LabelModelApp;
import de.audi.tghu.media.app.Logger;
import de.audi.tghu.media.app.MediaContent;

public class CDDAContent
extends AbstractMultiMediaContent {
    private static final int CD_TEXT_AVAILABLE = 1;
    private static final int REC_SET_TRACK = 0;
    private static final int REC_SET_CD_TEXT = 1;
    private static final int TRACKLIST_COLUMNS = 6;
    private static final int COL_RECORD_SET = 0;
    private static final int COL_TRACK = 1;
    private static final int COL_CD_TEXT = 2;
    private static final int COL_TRACK_TIME = 3;
    private static final int COL_TRACK_ID = 4;
    private static final int COL_TRACK_NO = 5;
    private CDDASettings settings;
    private ModelListener modelListener = new ModelListener();
    private FastScrollingListener fastScrollingListener = new FastScrollingListener();
    private TimerEventListener timerListener = new TimerEventListener();
    private Timer hkNextButtonTimer = new Timer("mediaHKNextButtonTimer", 5, null, this.timerListener, 500L, true);
    private Timer hkPrevButtonTimer = new Timer("mediaHKPrevButtonTimer", 5, null, this.timerListener, 500L, true);
    private final FastScrollingHandler mainFSHandler;
    private final FastScrollingHandler combiFSHandler;
    private boolean userInteracted = false;
    private long trackListSize = -1L;

    public CDDAContent(MediaPlayer mediaPlayer) {
        super(mediaPlayer, 0, "CDDA", true);
        this.sourceListener = new SourceListener();
        this.initModels();
        this.settings = new CDDASettings(this);
        this.mainFSHandler = new FastScrollingHandler(0, this.fastScrollingListener, this, this.logger, 20121, 20122, this.modelBank.cddaFastScrolling, this.modelBank.cddaFastscrollLabel, this.modelBank.cddaFastScrollingTriggerButton, this.modelBank.cddaFastScrollingReturnButton);
        this.combiFSHandler = new FastScrollingHandler(1, this.fastScrollingListener, this, this.logger, 20125, 20126, this.modelBank.combiCddaFastScrolling, this.modelBank.combiCddaFastScrollingLabel, this.modelBank.combiCddaFastScrollingTriggerButton, this.modelBank.combiCddaFastScrollingReturnButton);
    }

    private void initModels() {
        this.modelBank.trackList.setListListener(this.modelListener);
        this.modelBank.trackList.setMaxColumns(6);
        this.modelBank.trackList.setMaxRows(100);
        this.modelBank.trackNameLabel.setText("");
        this.modelBank.trackNumberLabel.setText("-");
        this.modelBank.trackTimeLabel.setText("-:-");
        this.modelBank.cddaPlayPauseButton.setButtonListener(this.modelListener);
        this.modelBank.nextTrackButton.setButtonListener(this.modelListener);
        this.modelBank.previousTrackButton.setButtonListener(this.modelListener);
        this.modelBank.seekForwardButton.setButtonListener(this.modelListener);
        this.modelBank.seekBackwardButton.setButtonListener(this.modelListener);
        this.modelBank.mixModeButton.setButtonListener(this.modelListener);
        this.modelBank.scanModeButton.setButtonListener(this.modelListener);
        this.modelBank.nameButton.setButtonListener(this.modelListener);
        this.modelBank.cddaTextChoice.setValue(1);
        this.modelBank.cddaFunctionAbortButton.setButtonListener(this.modelListener);
    }

    public void resetData() {
        this.modelBank.trackList.clear();
        this.modelBank.trackNameLabel.setText("---");
        this.modelBank.trackNumberLabel.setText("-");
        this.modelBank.trackTimeLabel.setText("-:-");
        this.currentTrackID = 0L;
        this.currentTrackNo = -1;
        this.trackListSize = -1L;
        this.modelBank.cddaPlayPauseButton.setPressed(false);
        this.modelBank.nextTrackButton.setPressed(false);
        this.modelBank.previousTrackButton.setPressed(false);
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

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void languageChanged(int n, String string) {
        ListModelApp listModelApp;
        synchronized (listModelApp = this.modelBank.trackList) {
            listModelApp.beginTransaction();
            int n2 = listModelApp.getLength();
            ListCell[] listCellArray = new ListCell[listModelApp.getMaxColumns()];
            StringBuffer stringBuffer = new StringBuffer();
            for (int i = 0; i < n2; ++i) {
                listModelApp.getRow(i, listCellArray);
                int n3 = i + 1;
                String string2 = ATIPServices.getHMIService().getText(7026) + " " + n3;
                ((TextListCell)listCellArray[1]).setText(string2);
                int n4 = ((IntegerListCell)listCellArray[0]).getValue();
                if (n4 == 0) {
                    stringBuffer.setLength(0);
                    String string3 = string2;
                    ((TextListCell)listCellArray[2]).setText(string3);
                }
            }
            listModelApp.endTransaction();
            this.modelBank.trackNameLabel.setText(this.getTrackName(this.currentTrackNo));
        }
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
        this.modelBank.nextTrackButton.setPressed(false);
        this.modelBank.previousTrackButton.setPressed(false);
    }

    public ButtonListener getHardKeyListener() {
        return this.modelListener;
    }

    public boolean hasTrack(int n) {
        return n < this.modelBank.trackList.getLength();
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
            case 1: {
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
        this.repeatModeChanged();
    }

    private int getTrackNumber(long l) {
        int n = this.modelBank.trackList.getLength();
        int n2 = 0;
        while (n2 < n) {
            LongListCell longListCell = (LongListCell)this.modelBank.trackList.getCell((int)n2, (int)4);
            if (longListCell.getValue() == l) {
                return n2;
            }
            ++n2;
        }
        return -1;
    }

    private long getTrackID(int n) {
        if (n < this.modelBank.trackList.getLength()) {
            LongListCell longListCell = (LongListCell)this.modelBank.trackList.getCell(n, 4);
            return longListCell.getValue();
        }
        return 0L;
    }

    private String getTrackName(int n) {
        if (this.modelBank.trackList.getLength() == 0) {
            return "";
        }
        try {
            IntegerListCell integerListCell = (IntegerListCell)this.modelBank.trackList.getCell(n, 0);
            if (integerListCell.getValue() == 1) {
                TextListCell textListCell = (TextListCell)this.modelBank.trackList.getCell(n, 2);
                return textListCell.getText();
            }
            TextListCell textListCell = (TextListCell)this.modelBank.trackList.getCell(n, 1);
            return textListCell.getText();
        }
        catch (IndexOutOfBoundsException indexOutOfBoundsException) {
            this.logger.main.log(10000, 131541, (Object)this.CONTENT_NAME, (long)n, (long)this.modelBank.trackList.getLength(), (Throwable)indexOutOfBoundsException);
            return ATIPServices.getHMIService().getText(7026) + " " + n;
        }
    }

    private void setTrackTime(int n, String string) {
        if (this.modelBank.trackList.getLength() == 0) {
            return;
        }
        TextListCell textListCell = null;
        try {
            textListCell = (TextListCell)this.modelBank.trackList.getCell(n, 3);
            if (!string.equals(textListCell.getText())) {
                textListCell.setText(string);
                this.modelBank.trackList.setCell(n, 3, textListCell);
            }
        }
        catch (IndexOutOfBoundsException indexOutOfBoundsException) {
            this.logger.main.log(10000, 131541, (Object)this.CONTENT_NAME, (long)n, (long)this.modelBank.trackList.getLength(), (Throwable)indexOutOfBoundsException);
        }
        catch (NullPointerException nullPointerException) {
            this.logger.main.log(10000, "CDDAContent.setTrackTime(%3, %1) timeCell:%2", (Object)string, (Object)textListCell, (long)n);
        }
        if (string.length() > 0) {
            if (!string.equals(this.modelBank.trackTimeLabel.getText())) {
                this.modelBank.trackTimeLabel.setText(string);
            }
        } else {
            this.modelBank.trackTimeLabel.setText("-:-");
        }
    }

    protected void setFastBwButtonPressed(boolean bl) {
        this.modelBank.seekBackwardButton.setPressed(bl);
    }

    protected boolean isFastBwButtonPressed() {
        return this.modelBank.seekBackwardButton.getPressed();
    }

    protected void setFastFwButtonPressed(boolean bl) {
        this.modelBank.seekForwardButton.setPressed(bl);
    }

    protected boolean isFastFwButtonPressed() {
        return this.modelBank.seekForwardButton.getPressed();
    }

    protected void setMixButtonPressed(boolean bl) {
        this.modelBank.mixModeButton.setPressed(bl);
    }

    protected void setScanButtonPressed(boolean bl) {
        this.modelBank.scanModeButton.setPressed(bl);
    }

    private class TimerEventListener
    implements TimerListener {
        private TimerEventListener() {
        }

        public void cancelTimer(Timer timer) {
        }

        public void fireTimer(Timer timer) {
            if (timer == CDDAContent.this.hkNextButtonTimer) {
                CDDAContent.this.logger.hmi.log(10000000, 131542, (Object)CDDAContent.this.CONTENT_NAME);
                CDDAContent.this.audioMgr.demute();
                CDDAContent.this.fastFwd();
            } else if (timer == CDDAContent.this.hkPrevButtonTimer) {
                CDDAContent.this.logger.hmi.log(10000000, 131543, (Object)CDDAContent.this.CONTENT_NAME);
                CDDAContent.this.audioMgr.demute();
                CDDAContent.this.fastBwd();
            }
        }
    }

    private class FastScrollingListener
    implements FastScrollingHandler.Listener {
        private FastScrollingListener() {
        }

        public void fastScrollingTriggered(FastScrollingHandler fastScrollingHandler) {
        }

        public void fastScrollingFinished(FastScrollingHandler fastScrollingHandler, int n) {
            if (fastScrollingHandler == CDDAContent.this.mainFSHandler) {
                CDDAContent.this.logger.main.log(1000000, 131544, (Object)CDDAContent.this.CONTENT_NAME, (long)(n + 1));
            }
            if (fastScrollingHandler == CDDAContent.this.combiFSHandler) {
                CDDAContent.this.logger.main.log(1000000, 131545, (Object)CDDAContent.this.CONTENT_NAME, (long)(n + 1));
            }
        }

        public void selectionChanged(FastScrollingHandler fastScrollingHandler, int n) {
        }

        public void requestEntryLabel(FastScrollingHandler fastScrollingHandler, int n) {
            String string = CDDAContent.this.getTrackName(n);
            if (fastScrollingHandler == CDDAContent.this.mainFSHandler) {
                CDDAContent.this.mainFSHandler.setLabel(n, string);
            }
            if (fastScrollingHandler == CDDAContent.this.combiFSHandler) {
                CDDAContent.this.combiFSHandler.setLabel(n, string);
            }
        }
    }

    private class ModelListener
    implements ButtonListener,
    ChoiceListener,
    ListListener {
        private ModelListener() {
        }

        public void keyPressed(int n) {
            CDDAContent.this.logger.hmi.log(10000000, 131546, (Object)CDDAContent.this.CONTENT_NAME, (long)n);
            switch (n) {
                case 20023: {
                    CDDAContent.this.logger.hmi.log(10000000, 131547, (Object)CDDAContent.this.CONTENT_NAME);
                    break;
                }
                case 20165: {
                    CDDAContent.this.logger.hmi.log(10000000, 131548, (Object)CDDAContent.this.CONTENT_NAME);
                    if (!CDDAContent.this.seeking()) {
                        CDDAContent.this.audioMgr.demute();
                        CDDAContent.this.fastFwd();
                    }
                    break;
                }
                case 20164: {
                    CDDAContent.this.logger.hmi.log(10000000, 131549, (Object)CDDAContent.this.CONTENT_NAME);
                    if (!CDDAContent.this.seeking()) {
                        CDDAContent.this.audioMgr.demute();
                        CDDAContent.this.fastBwd();
                    }
                    break;
                }
                case 20107: {
                    CDDAContent.this.logger.hmi.log(10000000, 131550, (Object)CDDAContent.this.CONTENT_NAME);
                    if (!CDDAContent.this.seeking()) {
                        CDDAContent.this.hkNextButtonTimer.restart();
                    }
                    break;
                }
                case 20108: {
                    CDDAContent.this.logger.hmi.log(10000000, 131551, (Object)CDDAContent.this.CONTENT_NAME);
                    if (!CDDAContent.this.seeking()) {
                        CDDAContent.this.hkPrevButtonTimer.restart();
                    }
                    break;
                }
                case 20152: {
                    ((CDDAContent)CDDAContent.this).modelBank.nextTrackButton.setPressed(true);
                    break;
                }
                case 20154: {
                    ((CDDAContent)CDDAContent.this).modelBank.previousTrackButton.setPressed(true);
                    break;
                }
                case 20136: 
                case 20157: {
                    break;
                }
                default: {
                    CDDAContent.this.logger.hmi.log(100000, 131552, (Object)CDDAContent.this.CONTENT_NAME, (long)n);
                }
            }
        }

        public void keyTyped(int n) {
            CDDAContent.this.logger.hmi.log(10000000, 131531, (Object)CDDAContent.this.CONTENT_NAME, (long)n);
            switch (n) {
                case 20023: {
                    CDDAContent.this.logger.hmi.log(10000000, 131553, (Object)CDDAContent.this.CONTENT_NAME);
                    if (((CDDAContent)CDDAContent.this).modelBank.cddaPlayPauseButton.getPressed()) {
                        CDDAContent.this.audioMgr.demute();
                        break;
                    }
                    CDDAContent.this.audioMgr.mute();
                    break;
                }
                case 20152: {
                    CDDAContent.this.logger.hmi.log(10000000, 131554, (Object)CDDAContent.this.CONTENT_NAME);
                    if (CDDAContent.this.skipFwd()) {
                        CDDAContent.this.audioMgr.demute();
                        CDDAContent.this.play();
                    }
                    break;
                }
                case 20154: {
                    CDDAContent.this.logger.hmi.log(10000000, 131555, (Object)CDDAContent.this.CONTENT_NAME);
                    if (CDDAContent.this.skipBwd()) {
                        CDDAContent.this.audioMgr.demute();
                        CDDAContent.this.play();
                    }
                    break;
                }
                case 20136: {
                    CDDAContent.this.logger.hmi.log(10000000, 131556, (Object)CDDAContent.this.CONTENT_NAME);
                    if (CDDAContent.this.mixing) {
                        CDDAContent.this.stopMix();
                        break;
                    }
                    CDDAContent.this.startMix();
                    break;
                }
                case 20157: {
                    CDDAContent.this.logger.hmi.log(10000000, 131557, (Object)CDDAContent.this.CONTENT_NAME);
                    if (CDDAContent.this.scanning) {
                        CDDAContent.this.stopScan();
                        break;
                    }
                    CDDAContent.this.startScan();
                    break;
                }
                case 20151: {
                    ((CDDAContent)CDDAContent.this).modelBank.nameButton.fireEvent(0);
                    break;
                }
                case 20107: 
                case 20108: 
                case 20164: 
                case 20165: {
                    break;
                }
                default: {
                    CDDAContent.this.logger.hmi.log(100000, 131532, (Object)CDDAContent.this.CONTENT_NAME, (long)n);
                }
            }
        }

        public void keyReleased(int n) {
            CDDAContent.this.logger.hmi.log(10000000, 131533, (Object)CDDAContent.this.CONTENT_NAME, (long)n);
            switch (n) {
                case 20023: {
                    CDDAContent.this.logger.hmi.log(10000000, 131558, (Object)CDDAContent.this.CONTENT_NAME);
                    break;
                }
                case 20165: {
                    CDDAContent.this.logger.hmi.log(10000000, 131559, (Object)CDDAContent.this.CONTENT_NAME);
                    if (CDDAContent.this.seekingFwd()) {
                        CDDAContent.this.play();
                    }
                    break;
                }
                case 20164: {
                    CDDAContent.this.logger.hmi.log(10000000, 131560, (Object)CDDAContent.this.CONTENT_NAME);
                    if (CDDAContent.this.seekingBwd()) {
                        CDDAContent.this.play();
                    }
                    break;
                }
                case 20107: {
                    CDDAContent.this.logger.hmi.log(10000000, 131561, (Object)CDDAContent.this.CONTENT_NAME);
                    if (CDDAContent.this.hkNextButtonTimer.isRunning()) {
                        CDDAContent.this.hkNextButtonTimer.cancel();
                        if (CDDAContent.this.skipFwd()) {
                            CDDAContent.this.userInteracted = true;
                            CDDAContent.this.audioMgr.demute();
                            CDDAContent.this.play();
                        }
                        break;
                    }
                    if (CDDAContent.this.seekingFwd()) {
                        CDDAContent.this.play();
                    }
                    break;
                }
                case 20108: {
                    CDDAContent.this.logger.hmi.log(10000000, 131562, (Object)CDDAContent.this.CONTENT_NAME);
                    if (CDDAContent.this.hkPrevButtonTimer.isRunning()) {
                        CDDAContent.this.hkPrevButtonTimer.cancel();
                        if (CDDAContent.this.skipBwd()) {
                            CDDAContent.this.userInteracted = true;
                            CDDAContent.this.audioMgr.demute();
                            CDDAContent.this.play();
                        }
                        break;
                    }
                    if (CDDAContent.this.seekingBwd()) {
                        CDDAContent.this.play();
                    }
                    break;
                }
                case 20152: {
                    ((CDDAContent)CDDAContent.this).modelBank.nextTrackButton.setPressed(false);
                    break;
                }
                case 20154: {
                    ((CDDAContent)CDDAContent.this).modelBank.previousTrackButton.setPressed(false);
                    break;
                }
                case 20136: 
                case 20157: {
                    break;
                }
                default: {
                    CDDAContent.this.logger.hmi.log(100000, 131534, (Object)CDDAContent.this.CONTENT_NAME, (long)n);
                }
            }
        }

        public void itemFocused(int n, int n2, int n3) {
        }

        public void itemSelected(int n, int n2, int n3) {
            CDDAContent.this.logger.hmi.log(10000000, 131563, (Object)CDDAContent.this.CONTENT_NAME, (long)n2, (long)n);
            switch (n) {
                case 20171: {
                    CDDAContent.this.userInteracted = true;
                    CDDAContent.this.setTrack(((LongListCell)CDDAContent.this.modelBank.trackList.getCell(n2, 4)).getValue());
                    CDDAContent.this.audioMgr.demute();
                    break;
                }
                default: {
                    CDDAContent.this.logger.hmi.log(100000, 131536, (Object)CDDAContent.this.CONTENT_NAME, (long)n);
                }
            }
        }

        public void itemReleased(int n, int n2, int n3) {
        }
    }

    private class SourceListener
    extends AbstractMultiMediaContent.MultiMediaDSIListener {
        private SourceListener() {
            super();
        }

        public void updateActiveMedia(long l, long l2, int n) {
            CDDAContent.this.mediaSrc.setDataState(true, false);
            CDDAContent.this.resetData();
            super.updateActiveMedia(l, l2, n);
            if (CDDAContent.this.settings.areInitialised()) {
                CDDAContent.this.configureSource();
            }
        }

        public void updateListSize(long l, int n) {
            CDDAContent.this.trackListSize = l & 0xFFFFFFFL;
            this.updateListSize(CDDAContent.this.trackListSize, 0, n);
        }

        public void updateListSize(long l, int n, int n2) {
            CDDAContent.this.trackListSize = l;
            CDDAContent.this.logger.dsi.log(10000000, 131564, (Object)CDDAContent.this.CONTENT_NAME, CDDAContent.this.trackListSize);
            if (CDDAContent.this.trackListSize > 0L) {
                if (!CDDAContent.this.controlsEnabled) {
                    CDDAContent.this.enableControls();
                }
            } else {
                CDDAContent.this.disableControls();
            }
            if (CDDAContent.this.currentTrackID != 0L) {
                this.updateList(CDDAContent.this.trackListSize);
            }
        }

        private void updateList(long l) {
            try {
                if (l > 0L) {
                    try {
                        CDDAContent.this.logger.dsi.log(10000000, 131565, (Object)CDDAContent.this.CONTENT_NAME);
                        CDDAContent.this.sourceDSI.requestList(0L, 0, 0, l);
                    }
                    catch (DSINonFatalException dSINonFatalException) {
                        CDDAContent.this.logger.dsi.log(10000, 131566, (Object)CDDAContent.this.CONTENT_NAME, (Throwable)dSINonFatalException);
                    }
                    catch (DSIFatalException dSIFatalException) {
                        CDDAContent.this.logger.dsi.log(10000, 131567, (Object)CDDAContent.this.CONTENT_NAME, (Throwable)dSIFatalException);
                    }
                } else if (l == 0L) {
                    CDDAContent.this.mediaSrc.setDataState(false, false);
                    CDDAContent.this.mediaPlayer.sourceCtrl.flushActiveMediaGroup();
                    CDDAContent.this.resetData();
                } else {
                    CDDAContent.this.logger.main.log(1000000, 131568, (Object)CDDAContent.this.CONTENT_NAME);
                }
            }
            catch (NullPointerException nullPointerException) {
                if (CDDAContent.this.mediaSrc == null) {
                    CDDAContent.this.logger.main.log(1000, 131569, (Object)CDDAContent.this.CONTENT_NAME, (Throwable)nullPointerException);
                }
                if (CDDAContent.this.sourceDSI == null) {
                    CDDAContent.this.logger.main.log(1000, 131570, (Object)CDDAContent.this.CONTENT_NAME, (Throwable)nullPointerException);
                }
                throw nullPointerException;
            }
        }

        public void responseList(ListEntry[] listEntryArray, int n) {
            CDDAContent.this.logDSIEvent("track list update", false);
            try {
                CDDAContent.this.logger.dsi.log(100000000, 131571, (Object)CDDAContent.this.CONTENT_NAME, (long)n, (long)listEntryArray.length);
                ListModelApp listModelApp = ((CDDAContent)CDDAContent.this).modelBank.trackList;
                if (listEntryArray.length == 0) {
                    listModelApp.clear();
                    CDDAContent.this.mediaSrc.setDataState(false, false);
                } else {
                    listModelApp.beginTransaction();
                    int n3 = listModelApp.getLength();
                    ListCell[] listCellArray = new ListCell[listModelApp.getMaxColumns()];
                    long l;
                    int n4;
                    StringBuffer stringBuffer = new StringBuffer();
                    String string;
                    int n2;
                    for (n2 = 0; n2 < listEntryArray.length; ++n2) {
                        if (listEntryArray[n2] == null) {
                            CDDAContent.this.logger.dsi.log(10000, 131572, (Object)CDDAContent.this.CONTENT_NAME, (long)n2);
                            return;
                        }
                        l = listEntryArray[n2].getEntryID();
                        if (CDDAContent.this.currentTrackID == l) {
                            CDDAContent.this.currentTrackNo = n2;
                        }
                        n4 = n2 + 1;
                        string = listEntryArray[n2].getTitle();
                        boolean bl = true;
                        if (string == null || string.length() == 0) {
                            bl = false;
                            stringBuffer.setLength(0);
                            string = stringBuffer.append(ATIPServices.getHMIService().getText(7026)).append(" ").append(n4).toString();
                        }
                        if (n2 < n3) {
                            listModelApp.getRow(n2, listCellArray);
                            ((IntegerListCell)listCellArray[0]).setValue(bl ? 1 : 0);
                            ((TextListCell)listCellArray[2]).setText(string);
                            if (n2 == CDDAContent.this.currentTrackNo) {
                                ((TextListCell)listCellArray[3]).setText(AbstractMultiMediaContent.toTimeString(CDDAContent.this.currentPlayTime));
                            } else {
                                ((TextListCell)listCellArray[3]).setText("");
                            }
                            ((LongListCell)listCellArray[4]).setValue(l);
                            continue;
                        }
                        listCellArray[0] = new IntegerListCell(bl ? 1 : 0);
                        listCellArray[1] = new TextListCell(ATIPServices.getHMIService().getText(7026) + " " + n4);
                        listCellArray[2] = new TextListCell(string);
                        listCellArray[3] = new TextListCell("");
                        listCellArray[4] = new LongListCell(l);
                        listCellArray[5] = new TextListCell(String.valueOf(n4));
                        listModelApp.addRow(listCellArray);
                    }
                    for (n2 = n3 - 1; n2 >= listEntryArray.length; --n2) {
                        listModelApp.removeRow(n2);
                    }
                    listModelApp.setSelected(CDDAContent.this.currentTrackNo);
                    listModelApp.endTransaction();
                    CDDAContent.this.mediaSrc.setDataState(false, true);
                    if (CDDAContent.this.currentTrackNo >= 0) {
                        ((CDDAContent)CDDAContent.this).modelBank.trackNameLabel.setText(CDDAContent.this.getTrackName(CDDAContent.this.currentTrackNo));
                        ((CDDAContent)CDDAContent.this).modelBank.trackNumberLabel.setText(Integer.toString(CDDAContent.this.currentTrackNo + 1));
                        CDDAContent.this.mediaPlayer.combiHandler.updateTitleLines();
                    }
                }
                CDDAContent.this.mediaPlayer.sourceCtrl.flushActiveMediaGroup();
            }
            catch (NullPointerException nullPointerException) {
                CDDAContent.this.logger.dsi.log(10000, 131573, (Object)CDDAContent.this.CONTENT_NAME, (Throwable)nullPointerException);
            }
        }

        public void updatePlaybackState(int n, int n2) {
            super.updatePlaybackState(n, n2);
            switch (n) {
                case 5: 
                case 6: 
                case 7: {
                    ((CDDAContent)CDDAContent.this).modelBank.cddaPlayPauseButton.setPressed(true);
                    break;
                }
                case 3: 
                case 8: 
                case 9: 
                case 10: {
                    ((CDDAContent)CDDAContent.this).modelBank.cddaPlayPauseButton.setPressed(false);
                    break;
                }
                default:
            }
        }

        public void updatePlayPosition(long l, int n, int n2, int n3) {
            this.updatePlayPosition(l, n, n3);
        }

        public void updatePlayPosition(long l, int n, int n2) {
            CDDAContent.this.logDSIEvent("play position update", true);
            long l2 = l;
            String string = null;
            if (n >= 0) {
                CDDAContent.this.currentPlayTime = n;
                string = AbstractMultiMediaContent.toTimeString(CDDAContent.this.currentPlayTime);
                CDDAContent.this.logger.dsiPeriodic.log(100000000, 131574, (Object)CDDAContent.this.CONTENT_NAME, (Object)string, l2);
            } else {
                CDDAContent.this.logger.dsi.log(10000, 131575, (Object)CDDAContent.this.CONTENT_NAME, (long)n);
                CDDAContent.this.logger.dsiPeriodic.log(100000000, 131576, (Object)CDDAContent.this.CONTENT_NAME, l2);
            }
            if (l2 != CDDAContent.this.currentTrackID) {
                CDDAContent.this.currentTrackID = l2;
                if (CDDAContent.this.trackListSize != (long)((CDDAContent)CDDAContent.this).modelBank.trackList.getLength() || CDDAContent.this.trackListSize == 0L) {
                    this.updateList(CDDAContent.this.trackListSize);
                    return;
                }
                if (CDDAContent.this.userInteracted) {
                    CDDAContent.this.userInteracted = false;
                    ((CDDAContent)CDDAContent.this).modelBank.trackList.addHint(1);
                }
                int n3 = CDDAContent.this.getTrackNumber(CDDAContent.this.currentTrackID);
                if (n3 < 0) {
                    if (((CDDAContent)CDDAContent.this).modelBank.trackList.getLength() > 0) {
                        CDDAContent.this.logger.dsi.log(10000, "[MC %1] received invalid play position, track (e%2) not in track list", (Object)CDDAContent.this.CONTENT_NAME, l2);
                    } else {
                        CDDAContent.this.logger.main.log(1000000, "[MC %1] track list not requested yet", (Object)CDDAContent.this.CONTENT_NAME);
                    }
                    return;
                }
                CDDAContent.this.logger.main.log(1000000, 131578, (Object)CDDAContent.this.CONTENT_NAME, (long)n3);
                if (CDDAContent.this.currentTrackNo >= 0) {
                    CDDAContent.this.setTrackTime(CDDAContent.this.currentTrackNo, "");
                }
                CDDAContent.this.currentTrackNo = n3;
                ((CDDAContent)CDDAContent.this).modelBank.trackNameLabel.setText(CDDAContent.this.getTrackName(CDDAContent.this.currentTrackNo));
                ((CDDAContent)CDDAContent.this).modelBank.trackNumberLabel.setText(Integer.toString(CDDAContent.this.currentTrackNo + 1));
                ((CDDAContent)CDDAContent.this).modelBank.trackList.setSelected(CDDAContent.this.currentTrackNo);
                CDDAContent.this.mediaPlayer.combiHandler.updateTitleLines();
                CDDAContent.this.continueScan();
            } else if (n == 0 && CDDAContent.this.userInteracted) {
                CDDAContent.this.userInteracted = false;
                ((CDDAContent)CDDAContent.this).modelBank.trackList.addHint(1);
                ((CDDAContent)CDDAContent.this).modelBank.trackList.setSelected(CDDAContent.this.currentTrackNo);
            }
            if (string != null) {
                if (CDDAContent.this.currentTrackNo < 0) {
                    if (((CDDAContent)CDDAContent.this).modelBank.trackList.getLength() > 0) {
                        CDDAContent.this.logger.dsi.log(10000, "[MC %1] received invalid play position, track (e%2) not in track list", (Object)CDDAContent.this.CONTENT_NAME, l2);
                    } else {
                        CDDAContent.this.logger.main.log(1000000, "[MC %1] track list not requested yet", (Object)CDDAContent.this.CONTENT_NAME);
                    }
                } else {
                    CDDAContent.this.setTrackTime(CDDAContent.this.currentTrackNo, string);
                }
            }
        }

        public void updatePlaybackModeList(PlaybackMode[] playbackModeArray, int n) {
            super.updatePlaybackModeList(playbackModeArray, n);
            CDDAContent.this.settings.scopeListChanged();
            CDDAContent.this.repeatModeChanged();
        }

        public void updatePlaybackMode(int n, int n2) {
            CDDAContent.this.logDSIEvent("playback mode update", false);
            for (int i = 0; i < CDDAContent.this.playbackModes.length; ++i) {
                PlaybackMode playbackMode = CDDAContent.this.playbackModes[i];
                if (playbackMode.getModeID() == n) {
                    int n3 = playbackMode.getScope();
                    switch (n3) {
                        case 2: {
                            CDDAContent.this.settings.updateRepeatMode(0);
                            break;
                        }
                        case 3: 
                        case 4: 
                        case 5: {
                            CDDAContent.this.settings.updateRepeatMode(1);
                            break;
                        }
                        case 1: {
                            CDDAContent.this.settings.updateRepeatMode(4);
                            break;
                        }
                        default: {
                            CDDAContent.this.logger.dsi.log(10000, 131579, (Object)CDDAContent.this.CONTENT_NAME, (long)n3);
                        }
                    }
                    int n4 = playbackMode.getModeFlag();
                    if ((n4 & 2) == 2) {
                        CDDAContent.this.mediaPlayer.getContentManager().setMixState(true);
                        break;
                    }
                    CDDAContent.this.mediaPlayer.getContentManager().setMixState(false);
                    break;
                }
            }
        }
    }
}

