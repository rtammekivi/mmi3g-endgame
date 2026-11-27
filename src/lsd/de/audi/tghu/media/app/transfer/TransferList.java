/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.transfer;

import de.audi.atip.hmi.model.DynamicListModelListener;
import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.modelaccess.DynamicListModelApp;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.media.app.ATIPServices;
import de.audi.tghu.media.app.data.I18NEntryTypeMap;
import de.audi.tghu.media.app.transfer.DSIHandler;
import de.audi.tghu.media.app.transfer.TransferController;
import de.audi.tghu.media.app.transfer.TransferListRow;
import org.dsi.ifc.mediarecorder.ListEntry;
import de.audi.atip.hmi.model.ListRowComparator;
import de.audi.atip.log.LogChannel;
import de.audi.atip.hmi.app.AppSystemTextConstants;
import de.audi.tghu.media.app.MediaModelBank;
import de.audi.tghu.tuner.app.MemoryListHandler;
import de.audi.tghu.tuner.ifc.ISimpleTuner;

class TransferList {
    static final int WINDOW_RADIUS = 50;
    public static final long ENTRY_ID_INVALID = 0L;
    private static final int RUNNING_OUT_OF_DATA_COUNTER_MAX = 6;
    static final int ET_UNDEFINED = -1;
    static final int ET_PLAYLISTS_FOLDER = 0;
    static final int ET_ARTISTS_FOLDER = 1;
    static final int ET_UNKNOWN_ARTIST_FOLDER = 2;
    static final int ET_UNKNOWN_ARTISTS_FOLDER = 3;
    static final int ET_ALBUMS_FOLDER = 4;
    static final int ET_UNKNOWN_ALBUM_FOLDER = 5;
    static final int ET_UNKNOWN_ALBUMS_FOLDER = 6;
    static final int ET_SONGS_FOLDER = 7;
    static final int ET_GENRES_FOLDER = 8;
    static final int ET_UNKNOWN_GENRE_FOLDER = 9;
    static final int ET_UNKNOWN_GENRES_FOLDER = 10;
    static final int ET_COMPOSERS_FOLDER = 11;
    static final int ET_UNKNOWN_COMPOSER_FOLDER = 12;
    static final int ET_UNKNOWN_COMPOSERS_FOLDER = 13;
    static final int ET_AUDIO_FOLDER = 14;
    static final int ET_VIDEO_FOLDER = 15;
    static final int ET_IMAGE_FOLDER = 16;
    static final int ET_VOICEMEMOS_FOLDER = 17;
    static final int ET_AUDIOBOOKS_FOLDER = 18;
    static final int ET_PODCASTS_FOLDER = 19;
    static final int ET_ALL_FOLDER = 20;
    static final int ET_PLAYLIST = 21;
    static final int ET_FOLDER = 22;
    static final int ET_FILE = 23;
    static final int ET_AUDIO_FILE = 24;
    static final int ET_VIDEO_FILE = 25;
    static final int ET_IMAGE_FILE = 26;
    static final int ET_VOICEMEMO = 27;
    public static final int SELECTED_NONE = 0;
    public static final int SELECTED_PARTIALLY = 1;
    public static final int SELECTED_ALL = 2;
    public static final long LONGPRESS_TIME = 500L;
    private final TransferController transCtrl;
    private final ModelListener modelListener = new ModelListener();
    private TimerEventListener timerListener = new TimerEventListener();
    private Timer folderSelectTimer = new Timer("mediaTransferFolderSelectTimer", 5, null, this.timerListener, 500L, true);
    private boolean importingFiles = true;
    private TransferListRow lastSelectedRow = null;
    private TransferListRow.EntryComparator previousSubfolderComparator = new TransferListRow.EntryComparator(0L, 22);
    private TransferListRow.EntryComparator lastFocusedRowComparator = new TransferListRow.EntryComparator(0L, 22);
    private boolean listRequested = false;
    private long listLength = -1L;
    private boolean folderChanged = true;
    private long activeFolderID = 0L;
    private int activeFolderType = 22;
    private TransferListRow.EntryComparator selectedEntryComparator = new TransferListRow.EntryComparator();
    private boolean selectionResultPending = false;
    private int runningOutOfDataCounter = 0;
    private boolean runningOutOfData = false;
    private int runningOutOfDataEnding = -1;

    public TransferList(TransferController transferController) {
        this.transCtrl = transferController;
        this.initModels();
    }

    private void initModels() {
        this.transCtrl.modelBank.transferDynamicList.setListListener(this.modelListener);
        this.transCtrl.modelBank.transferDynamicList.setMaxColumns(6);
        this.transCtrl.modelBank.transferDynamicList.setThreshold(-1, -1);
        this.transCtrl.modelBank.transferDynamicList.jumpToStartOfListSupported(false);
        this.transCtrl.modelBank.transferDynamicList.jumpToEndOfListSupported(false);
        this.transCtrl.modelBank.transferFoldernameLabel.setText("");
        this.transCtrl.modelBank.transferFolderDepthChoice.setValue(0);
    }

    void setTrackDisplayMode(int n) {
        this.transCtrl.logger.main.log(1000000, 131920, (long)n);
        TransferListRow.setDisplayMode(n);
        DynamicListModelApp dynamicListModelApp = this.transCtrl.modelBank.transferDynamicList;
        try {
            dynamicListModelApp.beginTransaction();
            TransferListRow transferListRow = (TransferListRow)dynamicListModelApp.getFirstRow();
            while (transferListRow != null) {
                if (transferListRow.displayModeChanged()) {
                    dynamicListModelApp.updateRow(transferListRow);
                }
                transferListRow = (TransferListRow)dynamicListModelApp.getNextRow(transferListRow);
            }
            dynamicListModelApp.endTransaction();
        }
        catch (IllegalStateException illegalStateException) {
            // empty catch block
        }
    }

    void transferModeChanged(int n) {
        TransferListRow transferListRow = (TransferListRow)this.transCtrl.modelBank.transferDynamicList.getFirstRow();
        this.selectionResultPending = false;
        if (transferListRow != null && transferListRow.isStartTransferEntry()) {
            this.transCtrl.modelBank.transferDynamicList.updateRow(n == 1 ? TransferListRow.startImportRow : TransferListRow.startDeletionRow);
        }
    }

    void setImportingFiles(boolean bl) {
        this.importingFiles = bl;
    }

    void setActiveFolder(long l, int n, String string, int n2) {
        this.folderChanged = true;
        this.activeFolderID = l;
        this.activeFolderType = n;
        this.transCtrl.modelBank.transferFoldernameLabel.setText(string);
        this.transCtrl.modelBank.transferFolderDepthChoice.setValue(n2);
    }

    long getPreviousSubfolderID() {
        return this.previousSubfolderComparator.getEntryID();
    }

    int getPreviousSubfolderType() {
        return this.previousSubfolderComparator.getEntryType();
    }

    void setListRequested(boolean bl) {
        this.listRequested = bl;
    }

    boolean isListRequested() {
        return this.listRequested;
    }

    void setListLength(long l) {
        this.listLength = l;
    }

    long getListLength() {
        return this.listLength;
    }

    void updateTransferList(final ListEntry[] array, final int n) {
        final DynamicListModelApp transferDynamicList = this.transCtrl.modelBank.transferDynamicList;
        TransferListRow[] array2 = new TransferListRow[array.length + ((n == 0) ? 2 : 0)];
        int n2 = 0;
        int n3 = 0;
        int n4 = 0;
        this.runningOutOfData = false;
        transferDynamicList.beginTransaction();
        int n5 = (n == 0) ? -1 : 6;
        int n6 = (n + array.length < this.listLength) ? (array.length - 7) : -1;
        transferDynamicList.setThreshold(n5, n6);
        TransferListRow transferListRow = null;
        if (n == 0) {
            if (this.isSubfolderActive()) {
                array2[n3] = TransferListRow.goUpRow;
            }
            else {
                array2[n3] = ((this.transCtrl.getTransferMode() == 1) ? TransferListRow.startImportRow : TransferListRow.startDeletionRow);
            }
            if ((this.folderChanged && this.previousSubfolderComparator.equals(array2[n3])) || (this.folderChanged && !this.previousSubfolderComparator.isInitialised() && n == 0 && array2[n3].getRecordIndex() == 1) || (!this.folderChanged && this.lastFocusedRowComparator.equals(array2[n3]))) {
                transferListRow = array2[n3];
            }
            ++n3;
            array2[n3] = TransferListRow.selectAllRow;
            if ((this.folderChanged && this.previousSubfolderComparator.equals(array2[n3])) || (this.folderChanged && !this.previousSubfolderComparator.isInitialised() && n == 0 && array2[n3].getRecordIndex() == 1) || (!this.folderChanged && this.lastFocusedRowComparator.equals(array2[n3]))) {
                transferListRow = array2[n3];
            }
            ++n3;
        }
        else {
            n4 = 2;
        }
        final StringBuffer sb = new StringBuffer();
        for (int i = 0; i < array.length; ++i) {
            if (array[i] == null) {
                this.transCtrl.logger.dsi.log(10000, 131921, i + 1);
                final TransferListRow dummyRow = TransferListRow.dummyRow;
                array2[n3] = dummyRow;
                ++n3;
            }
            else {
                final long entryID = array[i].getEntryID();
                final int flags = array[i].getFlags();
                String filename = array[i].getFilename();
                String s = array[i].getTitle();
                final boolean b = (flags & 0x10) == 0x10;
                int n7 = 0;
                if ((flags & 0x20) == 0x20) {
                    n7 = 2;
                }
                else if ((flags & 0x40) == 0x40) {
                    n7 = 1;
                }
                if (array[i].getContentType() == 12) {
                    this.setSelectAllEntry(n7 == 2);
                    ++n2;
                }
                else {
                    int appEntryType = DSIHandler.getAppEntryType(array[i].getContentType());
                    if (!isFile(appEntryType) && b) {
                        final int entryType = I18NEntryTypeMap.getEntryType(filename);
                        if (entryType != -1) {
                            appEntryType = entryType;
                            filename = null;
                        }
                    }
                    if (!this.importingFiles) {
                        if (s == null || s.length() == 0) {
                            final int n8 = n + n3 + n4 - 1;
                            sb.setLength(0);
                            s = sb.append(ATIPServices.getHMIService().getText(7026)).append(" ").append((n8 < 10) ? "0" : "").append(n8).toString();
                        }
                        filename = s;
                    }
                    TransferListRow dummyRow;
                    try {
                        dummyRow = new TransferListRow(n + n3 + n4, appEntryType, entryID, flags, filename, s, n7);
                    }
                    catch (final TransferListRow.InvalidDataException ex) {
                        this.transCtrl.logger.dsi.log(10000, 131922, ex.getMessage(), i + 1);
                        dummyRow = TransferListRow.dummyRow;
                    }
                    array2[n3] = dummyRow;
                    if ((this.folderChanged && this.previousSubfolderComparator.equals(dummyRow)) || (this.folderChanged && !this.previousSubfolderComparator.isInitialised() && n == 0 && dummyRow.getRecordIndex() == 1) || (!this.folderChanged && this.lastFocusedRowComparator.equals(dummyRow))) {
                        transferListRow = dummyRow;
                    }
                    ++n3;
                }
            }
        }
        if (n2 > 0) {
            final TransferListRow[] array3 = new TransferListRow[array2.length - n2];
            System.arraycopy(array2, 0, (Object)array3, 0, array3.length);
            array2 = array3;
        }
        transferDynamicList.fill(array2);
        if (transferListRow != null) {
            this.lastFocusedRowComparator.setEntry(transferListRow.getEntryID(), transferListRow.getEntryType());
            transferDynamicList.setFocusedCursorPosition(transferListRow, transferListRow.getRecordIndex() % 5);
        }
        if (this.runningOutOfData == true && this.runningOutOfDataCounter > 6) {
            if (this.runningOutOfDataEnding == 0) {
                n5 = -1;
            }
            else if (this.runningOutOfDataEnding == 1) {
                n6 = -1;
            }
            transferDynamicList.setThreshold(n5, n6);
            this.runningOutOfData = false;
        }
        transferDynamicList.setStatus(1);
        if (this.transCtrl.getTransferMode() == 2 && !this.transCtrl.srcList.isActiveSrcScanAllCompleted()) {
            transferDynamicList.setStatus(0);
        }
        if (this.transCtrl.dsiHandler.isRootFolderActive()) {
            transferDynamicList.jumpToStartOfListSupported(true);
        }
        else {
            transferDynamicList.jumpToStartOfListSupported(false);
        }
        transferDynamicList.endTransaction();
        if (!this.runningOutOfData) {
            this.runningOutOfDataCounter = 0;
        }
        this.folderChanged = false;
        this.previousSubfolderComparator.setEntry(0L, 22);
    }

    void selectionSuccessful(boolean bl, boolean bl2, int n) {
        if (bl) {
            this.transCtrl.modelBank.mediaImportNoSpaceLeftChoice.setValue(0);
            TransferListRow transferListRow = (TransferListRow)this.transCtrl.modelBank.transferDynamicList.getRow(this.selectedEntryComparator);
            if (transferListRow != null) {
                if (transferListRow.isSelectAllEntry()) {
                    int n2;
                    if (transferListRow.isSelected()) {
                        this.transCtrl.logger.main.log(1000000, 131923);
                        n2 = 0;
                    } else {
                        this.transCtrl.logger.main.log(1000000, 131924);
                        n2 = 2;
                    }
                    DynamicListModelApp dynamicListModelApp = this.transCtrl.modelBank.transferDynamicList;
                    TransferListRow transferListRow2 = (TransferListRow)dynamicListModelApp.getFirstRow();
                    while (transferListRow2 != null) {
                        if (!transferListRow2.isStartTransferEntry() && !transferListRow2.isGoUpEntry()) {
                            transferListRow2.setSelected(n2);
                            dynamicListModelApp.updateRow(transferListRow2);
                        }
                        transferListRow2 = (TransferListRow)dynamicListModelApp.getNextRow(transferListRow2);
                    }
                } else {
                    if (transferListRow.isSelected()) {
                        this.transCtrl.logger.main.log(1000000, 131925);
                        transferListRow.setSelected(0);
                    } else {
                        this.transCtrl.logger.main.log(1000000, 131926);
                        transferListRow.setSelected(2);
                    }
                    this.transCtrl.modelBank.transferDynamicList.updateRow(transferListRow);
                    if (this.setSelectAllEntry(bl2)) {
                        this.transCtrl.modelBank.transferDynamicList.updateRow(TransferListRow.selectAllRow);
                    }
                }
            }
            this.selectedEntryComparator.clear();
        } else if (n != 3) {
            this.transCtrl.logger.sm.log(1000000, 131927);
            ATIPServices.getHMIService().fireSMEvent(0, 20114);
        }
        this.selectionResultPending = false;
    }

    void clear() {
        DynamicListModelApp dynamicListModelApp = this.transCtrl.modelBank.transferDynamicList;
        ListRow[] listRowArray = new TransferListRow[2];
        dynamicListModelApp.beginTransaction();
        if (this.isSubfolderActive()) {
            listRowArray[0] = TransferListRow.goUpRow;
        } else {
            listRowArray[0] = (this.transCtrl.getTransferMode() == 1 ? TransferListRow.startImportRow : TransferListRow.startDeletionRow);
        }
        this.setSelectAllEntry(false);
        listRowArray[1] = TransferListRow.selectAllRow;
        dynamicListModelApp.fill(listRowArray);
        dynamicListModelApp.setStatus(1);
        dynamicListModelApp.endTransaction();
        this.listLength = 0L;
    }

    void reset() {
        this.transCtrl.modelBank.transferDynamicList.clear();
        this.listLength = -1L;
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

    void jumpToStart() {
        this.transCtrl.logger.main.log(1000000, 131928);
        if (this.listLength > 100L) {
            this.transCtrl.dsiHandler.requestTransferList(0L, 0, 0, 100L);
            this.lastFocusedRowComparator.clear();
        } else {
            TransferListRow transferListRow = (TransferListRow)this.transCtrl.modelBank.transferDynamicList.getFirstRow();
            this.transCtrl.modelBank.transferDynamicList.setFocusedCursorPosition(transferListRow, 0);
            this.transCtrl.modelBank.transferDynamicList.setStatus(1);
        }
    }

    void jumpToEnd() {
        this.transCtrl.logger.main.log(1000000, 131929);
        if (this.listLength > 100L) {
            this.transCtrl.dsiHandler.requestTransferList(0L, 0, (int)this.listLength - 100, 100L);
        } else {
            TransferListRow transferListRow = (TransferListRow)this.transCtrl.modelBank.transferDynamicList.getLastRow();
            this.transCtrl.modelBank.transferDynamicList.setFocusedCursorPosition(transferListRow, 0);
            this.transCtrl.modelBank.transferDynamicList.setStatus(1);
        }
    }

    void setPreviousSubfolderComparator() {
        this.previousSubfolderComparator.setEntry(this.activeFolderID, this.activeFolderType);
    }

    private boolean isSubfolderActive() {
        return this.transCtrl.modelBank.transferFolderDepthChoice.getValue() > 0;
    }

    private boolean setSelectAllEntry(boolean bl) {
        if (TransferListRow.selectAllRow.isSelected() != bl) {
            TransferListRow.selectAllRow.setSelected(bl ? 2 : 0);
            return true;
        }
        return false;
    }

    private class TimerEventListener
    implements TimerListener {
        private TimerEventListener() {
        }

        public void cancelTimer(Timer timer) {
        }

        public void fireTimer(Timer timer) {
            if (timer == TransferList.this.folderSelectTimer && TransferList.this.lastSelectedRow != null && !TransferList.this.selectionResultPending) {
                TransferList.this.selectedEntryComparator.setEntry(TransferList.this.lastSelectedRow.getEntryID(), TransferList.this.lastSelectedRow.getEntryType());
                if (TransferList.this.lastSelectedRow.isSelected()) {
                    if (((TransferList)TransferList.this).transCtrl.dsiHandler.deselect(TransferList.this.lastSelectedRow.getEntryID(), TransferList.this.lastSelectedRow.getEntryType())) {
                        TransferList.this.selectionResultPending = true;
                    }
                } else if (((TransferList)TransferList.this).transCtrl.dsiHandler.select(TransferList.this.lastSelectedRow.getEntryID(), TransferList.this.lastSelectedRow.getEntryType())) {
                    TransferList.this.selectionResultPending = true;
                }
            }
        }
    }

    private class ModelListener
    implements DynamicListModelListener {
        private ModelListener() {
        }

        public void itemFocused(int n, ListRow listRow, int n2, int n3) {
            ((TransferList)TransferList.this).transCtrl.logger.hmi.log(10000000, 131930, (long)n);
            switch (n) {
                case 20175: {
                    if (listRow == null) {
                        TransferList.this.lastFocusedRowComparator.clear();
                    }
                    else {
                        TransferListRow transferListRow = (TransferListRow)listRow;
                        if (transferListRow.isStartTransferEntry()) {
                            TransferList.this.lastFocusedRowComparator.setStartTransferEntry();
                        }
                        else {
                            if (transferListRow.isSelectAllEntry()) {
                                TransferList.this.lastFocusedRowComparator.setSelectAllEntry();
                            }
                            else {
                                TransferList.this.lastFocusedRowComparator.setEntry(transferListRow.isGoUpEntry(), transferListRow.getEntryID(), transferListRow.getEntryType());
                            }
                        }
                    }
                    break;
                }
                default: {
                    ((TransferList)TransferList.this).transCtrl.logger.hmi.log(100000, 131931, (long)n);
                }
            }
        }

        public void fastScrolling(int n, byte by, ListRow listRow) {
        }

        public void scrollingActive(int n, boolean bl) {
        }

        public void itemSelected(int i, ListRow listRow, int i2) {
            TransferList.this.transCtrl.logger.hmi.log(10000000, 131932, i);
            switch (i) {
                case MediaModelBank.TRANSFER_DYNAMIC_LIST /* 20175 */:
                    TransferList.this.lastSelectedRow = (TransferListRow) listRow;
                    if (TransferList.this.lastSelectedRow.isStartTransferEntry()) {
                        if (!TransferList.this.selectionResultPending) {
                            if (TransferList.this.transCtrl.getTransferMode() == 1) {
                                TransferList.this.transCtrl.dsiHandler.startTransfer();
                            }
                            TransferList.this.transCtrl.logger.sm.log(1000000, 131933);
                            ATIPServices.getHMIService().fireSMEvent(0, 20073);
                        }
                    } else if (TransferList.this.lastSelectedRow.isSelectAllEntry()) {
                        if (!TransferList.this.selectionResultPending) {
                            TransferList.this.selectedEntryComparator.setSelectAllEntry();
                            if (TransferList.this.lastSelectedRow.isSelected()) {
                                if (TransferList.this.transCtrl.dsiHandler.deselectAll()) {
                                    TransferList.this.selectionResultPending = true;
                                }
                            } else if (TransferList.this.transCtrl.dsiHandler.selectAll()) {
                                TransferList.this.selectionResultPending = true;
                            }
                        }
                    } else if (TransferList.this.lastSelectedRow.isGoUpEntry()) {
                        TransferList.this.setPreviousSubfolderComparator();
                        TransferList.this.transCtrl.dsiHandler.changeToParentFolder();
                    } else if (TransferList.this.lastSelectedRow.isFileEntry()) {
                        if (!TransferList.this.selectionResultPending) {
                            TransferList.this.selectedEntryComparator.setEntry(TransferList.this.lastSelectedRow.getEntryID(), TransferList.this.lastSelectedRow.getEntryType());
                            if (TransferList.this.lastSelectedRow.isSelected()) {
                                if (TransferList.this.transCtrl.dsiHandler.deselect(TransferList.this.lastSelectedRow.getEntryID(), TransferList.this.lastSelectedRow.getEntryType())) {
                                    TransferList.this.selectionResultPending = true;
                                }
                            } else if (TransferList.this.transCtrl.dsiHandler.select(TransferList.this.lastSelectedRow.getEntryID(), TransferList.this.lastSelectedRow.getEntryType())) {
                                TransferList.this.selectionResultPending = true;
                            }
                        }
                    } else {
                        TransferList.this.folderSelectTimer.restart();
                    }
                    break;
                default:
                    TransferList.this.transCtrl.logger.hmi.log(100000, 131934, i);
                    break;
            }
        }

        public void itemReleased(int n, ListRow listRow, int n2) {
            ((TransferList)TransferList.this).transCtrl.logger.hmi.log(10000000, 131935, (long)n);
            switch (n) {
                case 20175: {
                    if (listRow.equals(TransferList.this.lastSelectedRow)) {
                        if (TransferList.this.folderSelectTimer.isRunning()) {
                            TransferList.this.folderSelectTimer.cancel();
                            ((TransferList)TransferList.this).transCtrl.dsiHandler.changeToSubFolder(TransferList.this.lastSelectedRow.getEntryID(), TransferList.this.lastSelectedRow.getEntryType(), TransferList.this.lastSelectedRow.getFileName(), TransferList.this.lastSelectedRow.getTitle(), TransferList.this.lastSelectedRow.getEntryFlags(), TransferList.this.lastSelectedRow.isSpecialFolderEntry());
                        }
                        TransferList.this.lastSelectedRow = null;
                    }
                    break;
                }
                default: {
                    ((TransferList)TransferList.this).transCtrl.logger.hmi.log(100000, 131934, (long)n);
                }
            }
        }

        public void runningOutOfData(int n, ListRow listRow, int n2) {
            ((TransferList)TransferList.this).transCtrl.logger.hmi.log(10000000, 131936, (Object)(n2 == 0 ? "start" : "end"), (long)n);
            TransferList.this.runningOutOfData = true;
            TransferList.this.runningOutOfDataCounter++;
            switch (n) {
                case 20175: {
                    if (TransferList.this.runningOutOfDataCounter <= 6) {
                        ((TransferList)TransferList.this).transCtrl.dsiHandler.requestTransferList(((TransferListRow)listRow).getEntryID(), ((TransferListRow)listRow).getEntryType(), 0, 50L);
                        break;
                    }
                    TransferList.this.runningOutOfDataEnding = n2;
                    ((TransferList)TransferList.this).transCtrl.logger.hmi.log(10000000, "[TransCtrl] detected possible loop of running-out-of-data");
                    break;
                }
                default: {
                    ((TransferList)TransferList.this).transCtrl.logger.hmi.log(100000, 131937, (long)n);
                }
            }
        }

        public void rebuildListFromStart(int n) {
            ((TransferList)TransferList.this).transCtrl.logger.hmi.log(10000000, 131938, (long)n);
            switch (n) {
                case 20175: {
                    TransferList.this.jumpToStart();
                    break;
                }
                default: {
                    ((TransferList)TransferList.this).transCtrl.logger.hmi.log(100000, 131939, (long)n);
                }
            }
        }

        public void rebuildListFromEnd(int n) {
            ((TransferList)TransferList.this).transCtrl.logger.hmi.log(10000000, 131940, (long)n);
            switch (n) {
                case 20175: {
                    TransferList.this.jumpToEnd();
                    break;
                }
                default: {
                    ((TransferList)TransferList.this).transCtrl.logger.hmi.log(100000, 131941, (long)n);
                }
            }
        }
    }
}

