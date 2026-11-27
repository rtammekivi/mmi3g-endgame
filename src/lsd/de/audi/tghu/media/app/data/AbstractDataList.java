/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.data;

import de.audi.atip.hmi.model.DynamicListModelListener;
import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.model.ListRowComparator;
import de.audi.atip.hmi.modelaccess.DynamicListModelApp;
import de.audi.atip.hmi.modelaccess.HMIModelApp;
import de.audi.atip.hmi.modelaccess.TooltipModelApp;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.media.app.ATIPServices;
import de.audi.tghu.media.app.MediaModelBank;
import de.audi.tghu.media.app.content.FastScrollingHandler;
import de.audi.tghu.media.app.data.DataContent;
import de.audi.tghu.media.app.data.DataFileInfoTooltip;
import de.audi.tghu.media.app.data.DataListRow;
import de.audi.tghu.media.app.data.I18NEntryTypeMap;
import org.dsi.ifc.media.ListEntry;
import de.audi.atip.log.LogChannel;

abstract class AbstractDataList {
    private static final int WINDOW_RADIUS = Integer.getInteger((String)"media.debug.datacontent.windowradius", (int)20).intValue();
    private static final int WINDOW_THRESHOLD = Integer.getInteger((String)"media.debug.datacontent.windowthreshold", (int)5).intValue();
    public static final long ABORT_BROWSING_TIME = 30000L;
    private static final int RUNNING_OUT_OF_DATA_COUNTER_MAX = 6;
    private final int terminalID;
    protected final String tag;
    protected final int tlClient;
    protected final DataContent content;
    protected final MediaModelBank modelBank;
    protected final DynamicListModelApp listModel;
    protected DataFileInfoTooltip tooltip = null;
    private final TimerEventListener timerListener = this.new TimerEventListener();
    protected final ModelListener modelListener = this.new ModelListener();
    protected final Timer abortBrowsingTimer;
    protected long listLength = -1L;
    protected DataListRow.EntryComparator focusedRowComparator = new DataListRow.EntryComparator();
    protected int lineOffset = 0;
    protected boolean focusLastRow = false;
    private boolean listScrolling = false;
    private boolean listUpdated = false;
    private int runningOutOfDataCounter = 0;
    private boolean runningOutOfData = false;
    private int runningOutOfDataEnding = -1;

    public AbstractDataList(int n, String string, int n2, DataContent dataContent, DynamicListModelApp dynamicListModelApp) {
        this.terminalID = n;
        this.tag = string;
        this.tlClient = n2;
        this.content = dataContent;
        this.modelBank = this.content.getModelBank();
        this.listModel = dynamicListModelApp;
        this.abortBrowsingTimer = new Timer((String)(this.tag + "AbortBrowsingTimer"), (int)5, null, (TimerListener)this.timerListener, (long)30000L, (boolean)true);
    }

    public void setLength(long l) {
        this.listLength = l;
        this.getFastScrollingHandler().setEntries((int)((int)this.listLength));
    }

    public void updateList(final ListEntry[] array, final int n) {
        if (this.listScrolling) {
            this.content.logger.main.log(1000000, 131737, this.content.CONTENT_NAME, this.tag);
            this.listUpdated = true;
            return;
        }
        this.runningOutOfData = false;
        this.content.logger.main.log(1000000, 131738, this.content.CONTENT_NAME, this.tag);
        DataListRow[] array2;
        if (this.content.isBrowsingSubfolder() && n == 0) {
            array2 = new DataListRow[array.length + 1];
        }
        else {
            array2 = new DataListRow[array.length];
        }
        int n2 = 0;
        int n3 = 0;
        try {
            this.listModel.beginTransaction();
            this.listModel.enableFastScrolling(this.listLength > 50L);
            this.content.logger.hmi.log(10000000, 131739, this.content.CONTENT_NAME, this.tag);
            this.listModel.setSelected(null);
            int n4 = (n == 0) ? -1 : AbstractDataList.WINDOW_THRESHOLD;
            int n5 = (n + array.length < this.listLength) ? (array.length - 1 - AbstractDataList.WINDOW_THRESHOLD) : -1;
            this.listModel.setThreshold(n4, n5);
            DataListRow selected = null;
            DataListRow dataListRow = null;
            int n6 = -1;
            if (this.content.isBrowsingSubfolder()) {
                if (n == 0) {
                    array2[n2] = this.getGoUpRow();
                    if (!this.content.hasBrowsingFolderChanged() && this.focusedRowComparator.equals(array2[n2])) {
                        dataListRow = array2[n2];
                        n6 = this.focusedRowComparator.getVisibleLine();
                    }
                    if (array.length == 0) {
                        dataListRow = array2[n2];
                    }
                    ++n2;
                }
                else {
                    n3 = 1;
                }
            }
            for (int i = 0; i < array.length; ++i) {
                if (array[i] == null) {
                    this.content.logger.dsi.log(10000, 131572, this.content.CONTENT_NAME, i);
                    array2[n2] = this.getDummyRow();
                    ++n2;
                }
                else {
                    final long entryID = array[i].getEntryID();
                    final int flags = array[i].getFlags();
                    String filename = array[i].getFilename();
                    final String title = array[i].getTitle();
                    final boolean b = (flags & 0x10) == 0x10;
                    int appEntryType = DataContent.getAppEntryType(array[i].getContentType());
                    if (!DataContent.isFile(appEntryType)) {
                        if (b) {
                            final int entryType = I18NEntryTypeMap.getEntryType(filename);
                            if (entryType != -1) {
                                appEntryType = entryType;
                                filename = null;
                            }
                        }
                        else if (DataContent.isSpecialFolder(appEntryType)) {
                            filename = null;
                        }
                    }
                    DataListRow dataListRow2;
                    try {
                        String text = "";
                        if (this.content.isBrowsingPlaybackFolder() && DataContent.isFile(appEntryType) && this.content.currentTrackComparator.getID() == entryID && (!this.isTooltipVisible() || !this.focusedRowComparator.equalsFileEntry(this.content.currentTrackComparator.getID()))) {
                            text = this.modelBank.mp3TimeLabel.getText();
                        }
                        dataListRow2 = this.createRow(n + n2 + n3, appEntryType, entryID, flags, filename, title, text);
                    }
                    catch (final DataListRow.InvalidDataException ex) {
                        this.content.logger.dsi.log(10000, 131740, this.content.CONTENT_NAME, ex.getMessage(), i + 1);
                        dataListRow2 = this.getDummyRow();
                    }
                    array2[n2] = dataListRow2;
                    if (this.content.isBrowsingPlaybackFolder() && this.content.currentTrackComparator.equals(dataListRow2)) {
                        selected = dataListRow2;
                    }
                    if (this.focusLastRow) {
                        if (i == array.length - 1) {
                            dataListRow = dataListRow2;
                            n6 = -1;
                        }
                    }
                    else if (this.content.hasBrowsingFolderChanged() && this.content.previousSubfolderComparator.equals(dataListRow2)) {
                        dataListRow = dataListRow2;
                        n6 = -1;
                    }
                    else if (this.content.hasBrowsingFolderChanged() && this.content.isBrowsingSubfolder() && n == 0 && dataListRow2.getRecordIndex() == 1) {
                        dataListRow = dataListRow2;
                        n6 = 1;
                    }
                    else if (!this.content.hasBrowsingFolderChanged() && this.focusedRowComparator.equals(dataListRow2)) {
                        dataListRow = dataListRow2;
                        n6 = this.focusedRowComparator.getVisibleLine();
                    }
                    ++n2;
                }
            }
            this.listModel.fill(array2);
            this.content.logger.hmi.log(10000000, 131741, this.content.CONTENT_NAME, (selected == null) ? -1L : ((long)selected.getRecordIndex()));
            this.listModel.setSelected(selected);
            if (!this.isBrowsing() && selected != null) {
                this.focusedRowComparator.setEntry(selected.getEntryID(), selected.getEntryType(), (selected.getRecordIndex() + this.lineOffset) % this.getVisibleLines());
                this.content.logger.hmi.log(10000000, 131742, this.content.CONTENT_NAME, this.listModel.getID(), selected.getRecordIndex());
                this.listModel.setFocusedCursorPosition(selected, (selected.getRecordIndex() + this.lineOffset) % this.getVisibleLines());
            }
            else if (dataListRow != null) {
                this.focusedRowComparator.setEntry(dataListRow.isGoUpEntry(), dataListRow.getEntryID(), dataListRow.getEntryType());
                this.content.logger.hmi.log(10000000, 131742, this.content.CONTENT_NAME, this.listModel.getID(), dataListRow.getRecordIndex());
                this.listModel.setFocusedCursorPosition(dataListRow, (n6 > -1) ? n6 : (dataListRow.getRecordIndex() % this.getVisibleLines()));
            }
            else {
                this.resetKeepTooltipFlag();
                if (array2.length > 0) {
                    this.content.logger.hmi.log(10000000, 131743, this.content.CONTENT_NAME, this.listModel.getID());
                    final DataListRow dataListRow3 = array2[0];
                    this.focusedRowComparator.setEntry(dataListRow3.getEntryID(), dataListRow3.getEntryType());
                    this.content.logger.hmi.log(10000000, 131742, this.content.CONTENT_NAME, this.listModel.getID(), dataListRow3.getRecordIndex());
                    this.listModel.setFocusedCursorPosition(dataListRow3, 0);
                }
            }
            if (this.runningOutOfData == true && this.runningOutOfDataCounter > 6) {
                if (this.runningOutOfDataEnding == 0) {
                    n4 = -1;
                }
                else if (this.runningOutOfDataEnding == 1) {
                    n5 = -1;
                }
                this.listModel.setThreshold(n4, n5);
                this.runningOutOfData = false;
            }
            this.listModel.setStatus(1);
            this.listModel.endTransaction();
            if (!this.runningOutOfData) {
                this.runningOutOfDataCounter = 0;
            }
            if (this.hasTooltip() && this.content.hasBrowsingFolderChanged()) {
                this.content.listModelGroup.add(this.getTooltipModel());
                if (selected == null || !this.focusedRowComparator.equals(selected)) {
                    this.clearTooltipData();
                }
                else {
                    String s = selected.getTitle();
                    if (s == null || s.length() == 0) {
                        s = selected.getFileName();
                    }
                    this.updateTooltipData(s, null, null, null);
                    this.content.requestDetailInfo();
                }
            }
        }
        catch (final IllegalStateException ex2) {
            this.content.mediaPlayer.handleFailedTransaction(this.listModel, ex2);
        }
        this.focusLastRow = false;
    }

    protected abstract int getVisibleLines();

    public boolean hasTooltip() {
        return this.tooltip != null;
    }

    public void enableTooltip(boolean bl) {
        if (this.tooltip != null) {
            this.tooltip.setEnabled((boolean)bl);
        }
    }

    public abstract TooltipModelApp getTooltipModel();

    protected boolean isTooltipVisible() {
        return this.tooltip != null && this.tooltip.isVisible();
    }

    protected void clearTooltipData() {
        if (this.tooltip != null) {
            this.content.logger.hmi.log((int)10000000, (int)131744, (Object)this.content.CONTENT_NAME, (Object)this.tag);
            this.tooltip.clear();
        }
    }

    protected void updateTooltipData(String string, String string2, String string3, String string4) {
        if (this.tooltip != null) {
            this.content.logger.hmi.log((int)10000000, (int)131745, (Object)this.content.CONTENT_NAME, (Object)this.tag);
            this.tooltip.setTrackInfo((String)string, (String)string2, (String)string3, (String)string4);
        }
    }

    public void setKeepTooltipFlag() {
        if (this.hasTooltip()) {
            this.content.logger.hmi.log((int)10000000, (int)131746, (Object)this.content.CONTENT_NAME, (Object)this.tag);
            this.listModel.addHint((int)4);
        }
    }

    public void resetKeepTooltipFlag() {
        if (this.hasTooltip()) {
            this.content.logger.hmi.log((int)10000000, (int)131747, (Object)this.content.CONTENT_NAME, (Object)this.tag);
            this.listModel.removeHint((int)4);
        }
    }

    public abstract void updatePlaytime(String var1);

    protected abstract DataListRow getDummyRow();

    protected abstract DataListRow getGoUpRow();

    protected abstract DataListRow createRow(int var1, int var2, long var3, int var5, String var6, String var7, String var8) throws DataListRow.InvalidDataException;

    public boolean isBrowsing() {
        return this.abortBrowsingTimer.isRunning();
    }

    public void restartBrowsingTimeout() {
        if (this.content.isHMIVisible((int)this.terminalID)) {
            this.content.logger.main.log((int)1000000, (int)131748, (Object)this.content.CONTENT_NAME, (Object)this.tag);
            this.abortBrowsingTimer.restart();
            this.resetKeepTooltipFlag();
        }
    }

    public void cancelBrowsingTimeout() {
        this.content.logger.main.log((int)1000000, (int)131749, (Object)this.content.CONTENT_NAME, (Object)this.tag);
        this.abortBrowsingTimer.cancel();
    }

    public void joinListCursors() {
        if (!this.content.isBrowsing()) {
            this.content.jumpToCurrentTrack();
        }
        else if (this.content.isBrowsingPlaybackFolder() && !this.focusedRowComparator.equals(this.content.currentTrackComparator)) {
            this.content.logger.main.log(1000000, 131750, this.content.CONTENT_NAME, this.tag);
            this.cancelBrowsingTimeout();
            final long id = this.content.currentTrackComparator.getID();
            if (id == 0L) {
                this.content.logger.main.log(1000000, 131704, this.content.CONTENT_NAME);
                return;
            }
            final DataListRow dataListRow = (DataListRow)this.listModel.getRow(this.content.currentTrackComparator);
            if (dataListRow == null) {
                this.content.listRequestQueue.createListRequest(this.tlClient, id, 23, AbstractDataList.WINDOW_RADIUS);
            }
            else {
                final int n = (dataListRow.getRecordIndex() + this.lineOffset) % this.getVisibleLines();
                this.focusedRowComparator.setEntry(dataListRow.getEntryID(), dataListRow.getEntryType(), n);
                this.listModel.setFocusedCursorPosition(dataListRow, n);
            }
            this.content.listModelGroup.flush();
        }
    }

    public boolean focusEquals(AbstractDataList abstractDataList) {
        return this.focusedRowComparator.equals((DataListRow.EntryComparator)abstractDataList.focusedRowComparator);
    }

    public boolean focusedCurrentTrack() {
        return this.content.isBrowsingPlaybackFolder() && this.content.currentTrackComparator.isInitialised() && this.content.currentTrackComparator.equals(this.focusedRowComparator);
    }

    public abstract FastScrollingHandler getFastScrollingHandler();

    public DataListRow setSelection(ListRowComparator listRowComparator) {
        DataListRow dataListRow = null;
        if (listRowComparator != null) {
            dataListRow = (DataListRow)this.listModel.getRow((ListRowComparator)listRowComparator);
        }
        this.listModel.setSelected(dataListRow);
        return dataListRow;
    }

    public void setFocusedRow(DataListRow dataListRow) {
        int n = (this.lineOffset + dataListRow.getRecordIndex()) % this.getVisibleLines();
        this.focusedRowComparator.setEntry((long)dataListRow.getEntryID(), (int)dataListRow.getEntryType(), (int)n);
        this.listModel.setFocusedCursorPosition((ListRow)dataListRow, (int)n);
    }

    public DataListRow getFocusedRow() {
        return (DataListRow)this.listModel.getRow((ListRowComparator)this.focusedRowComparator);
    }

    public DataListRow getRow(ListRowComparator listRowComparator) {
        return (DataListRow)this.listModel.getRow((ListRowComparator)listRowComparator);
    }

    public void updateRow(DataListRow dataListRow) {
        this.listModel.updateRow((ListRow)dataListRow);
    }

    public void resetData() {
        try {
            this.listModel.beginTransaction();
            this.listModel.clear();
            if (this.content.isBrowsingSubfolder()) {
                this.listModel.fill(new ListRow[]{this.getGoUpRow()});
                this.listModel.setThreshold((int)-1, (int)-1);
            }
            this.listModel.setStatus((int)1);
            this.listModel.endTransaction();
        }
        catch (IllegalStateException illegalStateException) {
            this.content.mediaPlayer.handleFailedTransaction((HMIModelApp)this.listModel, (Exception)illegalStateException);
        }
        this.resetVisibleLineOffset();
        this.listLength = -1L;
        this.focusedRowComparator.clear();
    }

    public void displayModeChanged() {
        try {
            this.listModel.beginTransaction();
            for (DataListRow dataListRow = (DataListRow)this.listModel.getFirstRow(); dataListRow != null; dataListRow = (DataListRow)this.listModel.getNextRow(dataListRow)) {
                if (dataListRow.displayModeChanged()) {
                    this.listModel.updateRow(dataListRow);
                }
            }
            this.listModel.endTransaction();
        }
        catch (final IllegalStateException ex) {
            this.content.mediaPlayer.handleFailedTransaction(this.listModel, ex);
        }
    }

    public void resetVisibleLineOffset() {
        this.lineOffset = 0;
    }

    protected class FastScrollingListener
    implements FastScrollingHandler.Listener {
        protected FastScrollingListener() {
        }

        public void fastScrollingTriggered(FastScrollingHandler fastScrollingHandler) {
            AbstractDataList.this.restartBrowsingTimeout();
        }

        public void fastScrollingFinished(FastScrollingHandler fastScrollingHandler, int n) {
            AbstractDataList.this.content.logger.main.log((int)1000000, (int)131751, (Object)AbstractDataList.this.content.CONTENT_NAME, (Object)AbstractDataList.this.tag, (long)((long)(n + 1)));
            int n2 = n - WINDOW_RADIUS;
            if (n2 < 0) {
                n2 = 0;
            }
            int n3 = n + (AbstractDataList.this.content.isBrowsingSubfolder() ? 1 : 0);
            AbstractDataList.this.focusedRowComparator.setEntry((int)n3, (int)1);
            AbstractDataList.this.listModel.setStatus((int)0);
            AbstractDataList.this.content.listModelGroup.flush();
            AbstractDataList.this.content.listRequestQueue.discardRequests((int)((AbstractDataList)AbstractDataList.this).terminalID);
            AbstractDataList.this.content.listRequestQueue.createListRequest((int)AbstractDataList.this.tlClient, (int)n2, (long)((long)(WINDOW_RADIUS << 1)));
        }

        public void selectionChanged(FastScrollingHandler fastScrollingHandler, int n) {
            AbstractDataList.this.restartBrowsingTimeout();
        }

        public void requestEntryLabel(FastScrollingHandler fastScrollingHandler, int n) {
            if (!AbstractDataList.this.content.isChangingFolder()) {
                if (0 == ((AbstractDataList)AbstractDataList.this).terminalID) {
                    AbstractDataList.this.content.listRequestQueue.createListRequest((int)3, (int)n, (long)1L);
                }
                else {
                    if (1 == ((AbstractDataList)AbstractDataList.this).terminalID) {
                        AbstractDataList.this.content.listRequestQueue.createListRequest((int)4, (int)n, (long)1L);
                    }
                }
            }
        }
    }

    private class TimerEventListener
    implements TimerListener {
        private TimerEventListener() {
        }

        public void cancelTimer(Timer timer) {
        }

        public void fireTimer(Timer timer) {
            if (timer == AbstractDataList.this.abortBrowsingTimer) {
                timer.cancel();
                AbstractDataList.this.content.logger.main.log((int)1000000, (int)131752, (Object)AbstractDataList.this.content.CONTENT_NAME, (Object)AbstractDataList.this.tag);
                AbstractDataList.this.joinListCursors();
            }
            else {
                AbstractDataList.this.content.logger.main.log((int)1000, (int)131707, (Object)AbstractDataList.this.content.CONTENT_NAME, (Object)timer.getName());
            }
        }
    }

    protected class ModelListener
    implements DynamicListModelListener {
        protected ModelListener() {
        }

        public void itemFocused(final int n, final ListRow listRow, final int n2, final int n3) {
            AbstractDataList.this.content.logger.hmi.log(10000000, 131753, AbstractDataList.this.content.CONTENT_NAME, n);
            if (n == AbstractDataList.this.listModel.getID()) {
                if (listRow == null) {
                    AbstractDataList.this.content.logger.hmi.log(10000000, 131754, AbstractDataList.this.content.CONTENT_NAME, n);
                    AbstractDataList.this.resetKeepTooltipFlag();
                    return;
                }
                AbstractDataList.this.content.logger.hmi.log(10000000, 131755, AbstractDataList.this.content.CONTENT_NAME, n, ((DataListRow)listRow).getEntryID());
                final DataListRow dataListRow = (DataListRow)listRow;
                if (AbstractDataList.this.hasTooltip()) {
                    if (!AbstractDataList.this.focusedRowComparator.equals(listRow)) {
                        AbstractDataList.this.clearTooltipData();
                        if (AbstractDataList.this.terminalID == 0) {
                            AbstractDataList.this.content.jumpToCurrentTrackOnChange = false;
                        }
                    }
                    if (AbstractDataList.this.content.isBrowsingPlaybackFolder() && AbstractDataList.this.content.currentTrackComparator.equals(listRow)) {
                        AbstractDataList.this.setKeepTooltipFlag();
                    }
                    else {
                        AbstractDataList.this.resetKeepTooltipFlag();
                    }
                }
                if (AbstractDataList.this.terminalID == 0 && AbstractDataList.this.content.isPlayingVideo()) {
                    AbstractDataList.this.content.restartFullscreenTimeout();
                }
                AbstractDataList.this.lineOffset = AbstractDataList.this.getVisibleLines() + n2 - dataListRow.getRecordIndex() % AbstractDataList.this.getVisibleLines();
                AbstractDataList.this.getFastScrollingHandler().setFocusedEntry(dataListRow.getRecordIndex() - (AbstractDataList.this.content.isBrowsingSubfolder() ? 1 : 0));
                if (!AbstractDataList.this.focusedRowComparator.equals(listRow)) {
                    if (!AbstractDataList.this.content.isBrowsingPlaybackFolder() || (AbstractDataList.this.content.currentTrackComparator.isInitialised() && !AbstractDataList.this.content.currentTrackComparator.equals(listRow))) {
                        AbstractDataList.this.restartBrowsingTimeout();
                    }
                    else if (AbstractDataList.this.isBrowsing()) {
                        AbstractDataList.this.cancelBrowsingTimeout();
                    }
                }
                if (dataListRow == null) {
                    AbstractDataList.this.focusedRowComparator.clear();
                }
                else {
                    AbstractDataList.this.focusedRowComparator.setEntry(dataListRow.isGoUpEntry(), dataListRow.getEntryID(), dataListRow.getEntryType(), n2);
                }
            }
            else {
                AbstractDataList.this.content.logger.hmi.log(100000, 131756, AbstractDataList.this.content.CONTENT_NAME, n);
            }
        }

        public void itemSelected(int n, ListRow listRow, int n2) {
            AbstractDataList.this.content.logger.hmi.log((int)10000000, (int)131757, (Object)AbstractDataList.this.content.CONTENT_NAME, (long)((long)n));
            if (n == AbstractDataList.this.listModel.getID()) {
                DataListRow dataListRow = (DataListRow)listRow;
                int n3 = dataListRow.getEntryType();
                long l = dataListRow.getEntryID();
                if (dataListRow.isFileEntry()) {
                    if (dataListRow.isEnabled()) {
                        if (!AbstractDataList.this.content.isBrowsingPlaybackFolder() || !AbstractDataList.this.content.currentTrackComparator.equals((ListRow)dataListRow)) {
                            AbstractDataList.this.restartBrowsingTimeout();
                        }
                        if (AbstractDataList.this.content.setTrack((long)l)) {
                            if (((AbstractDataList)AbstractDataList.this).terminalID == 1) {
                                AbstractDataList.this.content.mediaPlayer.combiHandler.unblockAutoExit();
                            }
                            if (!AbstractDataList.this.content.isBrowsingPlaybackFolder() || !AbstractDataList.this.content.currentTrackComparator.equals((ListRow)dataListRow)) {
                                AbstractDataList.this.resetKeepTooltipFlag();
                            }
                            if (((AbstractDataList)AbstractDataList.this).terminalID == 0) {
                                AbstractDataList.this.content.jumpToCurrentTrackOnChange = true;
                            }
                            AbstractDataList.this.content.mediaPlayer.getAudioManager().demute();
                            AbstractDataList.this.content.play();
                            if (((AbstractDataList)AbstractDataList.this).terminalID == 0 && dataListRow.isVideoEntry()) {
                                AbstractDataList.this.content.setVideoMode((boolean)true);
                                AbstractDataList.this.modelBank.dataFiletypeChoice.setValue((int)1);
                                AbstractDataList.this.content.fireFullscreenTimeout();
                            } else if (dataListRow.isImageEntry()) {
                                AbstractDataList.this.modelBank.dataFiletypeChoice.setValue((int)2);
                                AbstractDataList.this.content.logger.main.log((int)1000000, (int)131705, (Object)AbstractDataList.this.content.CONTENT_NAME);
                                AbstractDataList.this.modelBank.fullscreenEnabledChoice.setValue((int)1);
                                AbstractDataList.this.content.logger.sm.log((int)1000000, (int)131706, (Object)AbstractDataList.this.content.CONTENT_NAME);
                                ATIPServices.getHMIService().fireSMEvent((int)0, (int)20038);
                            } else {
                                AbstractDataList.this.modelBank.dataFiletypeChoice.setValue((int)0);
                                AbstractDataList.this.content.setVideoMode((boolean)false);
                            }
                        }
                    } else {
                        AbstractDataList.this.content.logger.main.log((int)1000000, (int)131758, (Object)AbstractDataList.this.content.CONTENT_NAME);
                        if (n == 20026) {
                            AbstractDataList.this.content.mediaPlayer.combiHandler.showHintNotPlayable();
                        }
                    }
                } else {
                    if (((AbstractDataList)AbstractDataList.this).terminalID == 1) {
                        AbstractDataList.this.content.mediaPlayer.combiHandler.blockAutoExit();
                    }
                    if (dataListRow.isGoUpEntry()) {
                        if (AbstractDataList.this.content.changeToParentFolder((int)((AbstractDataList)AbstractDataList.this).terminalID)) {
                            AbstractDataList.this.restartBrowsingTimeout();
                        }
                    } else if (dataListRow.isEnabled()) {
                        String string = dataListRow.getFileName();
                        if (dataListRow.isSpecialFolderEntry()) {
                            string = I18NEntryTypeMap.getI18NKey((int)dataListRow.getEntryType());
                        }
                        ListEntry listEntry = new ListEntry((long)l, (String)string, (String)dataListRow.getTitle(), (int)DataContent.getDSEntryType((int)n3), (int)0, (int)dataListRow.getEntryFlags());
                        if (AbstractDataList.this.content.changeToSubFolder((ListEntry)listEntry)) {
                            AbstractDataList.this.restartBrowsingTimeout();
                        }
                    } else {
                        AbstractDataList.this.content.logger.main.log((int)1000000, (int)131759, (Object)AbstractDataList.this.content.CONTENT_NAME, (Object)(dataListRow.isEmpty() ? " (empty)" : ""));
                        if (n == 20026) {
                            AbstractDataList.this.content.mediaPlayer.combiHandler.showHintEmpty();
                        }
                    }
                }
            } else {
                AbstractDataList.this.content.logger.hmi.log((int)100000, (int)131536, (Object)AbstractDataList.this.content.CONTENT_NAME, (long)((long)n));
            }
        }

        public void itemReleased(int n, ListRow listRow, int n2) {
        }

        public void rebuildListFromStart(final int n) {
            AbstractDataList.this.content.logger.hmi.log(10000000, 131760, AbstractDataList.this.content.CONTENT_NAME, n);
            if (n == AbstractDataList.this.listModel.getID()) {
                if (AbstractDataList.this.listLength > AbstractDataList.WINDOW_RADIUS << 1) {
                    AbstractDataList.this.content.listRequestQueue.createListRequest(AbstractDataList.this.tlClient, 0, AbstractDataList.WINDOW_RADIUS << 1);
                }
                else {
                    final DataListRow dataListRow = (DataListRow)AbstractDataList.this.listModel.getFirstRow();
                    AbstractDataList.this.focusedRowComparator.setEntry(dataListRow.getEntryID(), dataListRow.getEntryType());
                    AbstractDataList.this.listModel.setFocusedCursorPosition(dataListRow, 0);
                    AbstractDataList.this.listModel.setStatus(1);
                    AbstractDataList.this.content.listModelGroup.flush();
                }
            }
            else {
                AbstractDataList.this.content.logger.hmi.log(100000, 131761, AbstractDataList.this.content.CONTENT_NAME, n);
            }
        }

        public void rebuildListFromEnd(final int n) {
            AbstractDataList.this.content.logger.hmi.log(10000000, 131762, AbstractDataList.this.content.CONTENT_NAME, n);
            if (n == AbstractDataList.this.listModel.getID()) {
                if (AbstractDataList.this.listLength > AbstractDataList.WINDOW_RADIUS << 1) {
                    AbstractDataList.this.focusLastRow = true;
                    AbstractDataList.this.content.listRequestQueue.createListRequest(AbstractDataList.this.tlClient, (int)AbstractDataList.this.listLength - (AbstractDataList.WINDOW_RADIUS << 1), AbstractDataList.WINDOW_RADIUS << 1);
                }
                else {
                    final DataListRow dataListRow = (DataListRow)AbstractDataList.this.listModel.getLastRow();
                    AbstractDataList.this.focusedRowComparator.setEntry(dataListRow.getEntryID(), dataListRow.getEntryType());
                    AbstractDataList.this.listModel.setFocusedCursorPosition(dataListRow, dataListRow.getRecordIndex() % AbstractDataList.this.getVisibleLines());
                    AbstractDataList.this.listModel.setStatus(1);
                    AbstractDataList.this.content.listModelGroup.flush();
                }
            }
            else {
                AbstractDataList.this.content.logger.hmi.log(100000, 131763, AbstractDataList.this.content.CONTENT_NAME, n);
            }
        }

        public void runningOutOfData(final int n, final ListRow listRow, final int n2) {
            AbstractDataList.this.content.logger.hmi.log(10000000, 131764, AbstractDataList.this.content.CONTENT_NAME, (n2 == 0) ? "start" : "end", n);
            AbstractDataList.this.runningOutOfData = true;
            AbstractDataList.this.runningOutOfDataCounter++;
            if (n == AbstractDataList.this.listModel.getID()) {
                if (AbstractDataList.this.runningOutOfDataCounter <= 6) {
                    long n3 = ((DataListRow)listRow).getEntryID();
                    int entryType = ((DataListRow)listRow).getEntryType();
                    if (!AbstractDataList.this.isBrowsing() && AbstractDataList.this.content.isBrowsingPlaybackFolder()) {
                        n3 = AbstractDataList.this.content.currentTrackComparator.getID();
                        entryType = 23;
                    }
                    AbstractDataList.this.content.listRequestQueue.createListRequest(AbstractDataList.this.tlClient, n3, entryType, AbstractDataList.WINDOW_RADIUS);
                }
                else {
                    AbstractDataList.this.runningOutOfDataEnding = n2;
                    AbstractDataList.this.content.logger.hmi.log(10000000, "[MC %1] detected possible loop of running-out-of-data", AbstractDataList.this.content.CONTENT_NAME);
                }
            }
            else {
                AbstractDataList.this.content.logger.hmi.log(100000, 131765, AbstractDataList.this.content.CONTENT_NAME, n);
            }
        }

        public void fastScrolling(int n, byte by, ListRow listRow) {
        }

        public void scrollingActive(final int n, final boolean b) {
            AbstractDataList.this.content.logger.hmi.log(10000000, 131766, AbstractDataList.this.content.CONTENT_NAME, b ? "" : "not-", n);
            if (n == AbstractDataList.this.listModel.getID()) {
                AbstractDataList.this.listScrolling = b;
                if (!AbstractDataList.this.listScrolling && AbstractDataList.this.listUpdated) {
                    if (AbstractDataList.this.listLength > AbstractDataList.WINDOW_RADIUS << 1) {
                        AbstractDataList.this.content.listRequestQueue.createListRequest(AbstractDataList.this.tlClient, AbstractDataList.this.focusedRowComparator.getEntryID(), AbstractDataList.this.focusedRowComparator.getEntryType(), AbstractDataList.WINDOW_RADIUS);
                    }
                    else {
                        AbstractDataList.this.content.listRequestQueue.createListRequest(AbstractDataList.this.tlClient, 0, AbstractDataList.this.listLength);
                    }
                    AbstractDataList.this.listUpdated = false;
                }
                if (AbstractDataList.this.listScrolling && AbstractDataList.this.terminalID == 0) {
                    AbstractDataList.this.content.jumpToCurrentTrackOnChange = false;
                }
            }
            else {
                AbstractDataList.this.content.logger.hmi.log(100000, 131765, AbstractDataList.this.content.CONTENT_NAME, n);
            }
        }
    }
}

