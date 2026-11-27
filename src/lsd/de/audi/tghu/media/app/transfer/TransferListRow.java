/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.transfer;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.model.ListRowComparator;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.tghu.media.app.transfer.TransferList;

public class TransferListRow
extends ListRow {
    public static final int COLUMNS = 6;
    public static final int COL_RECORD_SET = 0;
    public static final int COL_ENTRY_TYPE = 1;
    private static final int COL_ENABLED = 2;
    public static final int COL_FILENAME = 3;
    public static final int COL_TITLE = 4;
    public static final int COL_SELECTED = 5;
    private static final int REC_SET_START_IMPORT = 0;
    private static final int REC_SET_SELECT_ALL = 1;
    private static final int REC_SET_GO_UP = 2;
    private static final int REC_SET_SPECIAL_FOLDER = 3;
    private static final int REC_SET_FOLDER = 4;
    private static final int REC_SET_FILE_FILENAME = 5;
    private static final int REC_SET_FILE_TITLE = 6;
    private static final int REC_SET_START_DELETION = 7;
    public static final TransferListRow startImportRow;
    public static final TransferListRow startDeletionRow;
    public static final TransferListRow goUpRow;
    public static final TransferListRow selectAllRow;
    public static final TransferListRow dummyRow;
    public static final int TRACK_DSPL_MODE_FILENAME = 0;
    public static final int TRACK_DSPL_MODE_TITLE = 1;
    public static final int DEFAULT_TRACK_DSPL_MODE = 0;
    static int displayMode;
    private static int transferSource;
    private static int transferMediaType;
    private int recordIdx = -1;
    private long entryID = 0L;
    private int entryFlags = 0;

    public static void setTransferSource(int n, int n2) {
        transferSource = n;
        transferMediaType = n2;
    }

    public static void setDisplayMode(int n) {
        displayMode = n;
    }

    public TransferListRow() {
    }

    public TransferListRow(int n, int n2, long l, int n3, String string, String string2, int n4) throws InvalidDataException {
        int n5;
        switch (n2) {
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
            case 17: 
            case 18: 
            case 19: 
            case 20: {
                n5 = 3;
                break;
            }
            case 21: 
            case 22: {
                n5 = 4;
                if (!(string != null && string.length() != 0)) {
                    string = "unknown Folder";
                }
                break;
            }
            case 14: 
            case 15: 
            case 16: {
                if (string == null || string.length() == 0) {
                    n5 = 3;
                    string = null;
                    break;
                }
                n5 = 4;
                break;
            }
            case 23: 
            case 24: 
            case 25: 
            case 26: {
                if (transferSource == 6) {
                    n5 = 6;
                } else if (transferMediaType == 1) {
                    n5 = 6;
                } else if (displayMode == 1) {
                    n5 = 6;
                } else {
                    n5 = 5;
                }
                if (!(string != null && string.length() != 0)) {
                    string = "unknown Title";
                }
                break;
            }
            default: {
                throw new InvalidDataException("unknown entry type");
            }
        }
        if (string2 == null || string2.length() == 0) {
            string2 = string;
        }
        this.initData(n, n5, n2, l, n3, string, string2, n4);
    }

    protected void initData(int n, int n2, int n3, long l, int n4, String string, String string2, int n5) {
        ListCell[] listCellArray = new ListCell[6];
        this.recordIdx = n;
        this.entryID = l;
        this.entryFlags = n4;
        listCellArray[0] = new IntegerListCell(n2);
        listCellArray[2] = new IntegerListCell(this.isCorrupted() || this.isDRMprotected() ? 0 : 1);
        listCellArray[1] = new IntegerListCell(n3);
        listCellArray[3] = new TextListCell(string);
        listCellArray[4] = new TextListCell(string2);
        listCellArray[5] = new IntegerListCell(n5);
        this.setCells(listCellArray);
    }

    public int getRecordIndex() {
        return this.recordIdx;
    }

    private int getRecordSet() {
        return ((IntegerListCell)this.cells[0]).getValue();
    }

    public boolean displayModeChanged() {
        int n = this.getRecordSet();
        if (n == 5 && displayMode == 1) {
            n = 6;
            ((IntegerListCell)this.cells[0]).setValue(n);
            return true;
        }
        if (n == 6 && displayMode == 0 && transferSource != 6 && transferMediaType != 1) {
            n = 5;
            ((IntegerListCell)this.cells[0]).setValue(n);
            return true;
        }
        return false;
    }

    public long getEntryID() {
        return this.entryID;
    }

    public int getEntryType() {
        return ((IntegerListCell)this.cells[1]).getValue();
    }

    public int getEntryFlags() {
        return this.entryFlags;
    }

    public boolean isCorrupted() {
        return (this.entryFlags & 4) == 4;
    }

    public boolean isDRMprotected() {
        return (this.entryFlags & 2) == 2;
    }

    public String getFileName() {
        return ((TextListCell)this.cells[3]).getText();
    }

    public String getTitle() {
        return ((TextListCell)this.cells[4]).getText();
    }

    public void setSelected(int n) {
        ((IntegerListCell)this.cells[5]).setValue(n);
    }

    public int getSelected() {
        return ((IntegerListCell)this.cells[5]).getValue();
    }

    public boolean isSelected() {
        return ((IntegerListCell)this.cells[5]).getValue() != 0;
    }

    public boolean isStartTransferEntry() {
        int n = ((IntegerListCell)this.getCell(0)).getValue();
        return n == 0 || n == 7;
    }

    public boolean isSelectAllEntry() {
        return ((IntegerListCell)this.getCell(0)).getValue() == 1;
    }

    public boolean isGoUpEntry() {
        return ((IntegerListCell)this.getCell(0)).getValue() == 2;
    }

    public boolean isSpecialFolderEntry() {
        return this.getRecordSet() == 3;
    }

    public boolean isFileEntry() {
        return TransferList.isFile(((IntegerListCell)this.getCell(1)).getValue());
    }

    public boolean hasTitle() {
        String string = ((TextListCell)this.getCell(4)).getText();
        return string != null && string.length() > 0;
    }

    public boolean equals(Object object) {
        boolean bl = false;
        if (object != null) {
            try {
                TransferListRow transferListRow = (TransferListRow)object;
                if (this.isStartTransferEntry() && transferListRow.isStartTransferEntry() || this.isGoUpEntry() && transferListRow.isGoUpEntry() || this.isSelectAllEntry() && transferListRow.isSelectAllEntry()) {
                    bl = true;
                } else if (this.getRecordSet() == transferListRow.getRecordSet() && this.entryID == transferListRow.getEntryID()) {
                    int n2 = ((IntegerListCell)this.getCell(1)).getValue();
                    int n = ((IntegerListCell)transferListRow.getCell(1)).getValue();
                    if (n2 == n) {
                        bl = true;
                    }
                }
            }
            catch (ClassCastException classCastException) {
                bl = false;
            }
        }
        return bl;
    }

    static {
        displayMode = 0;
        transferSource = -1;
        transferMediaType = 0;
        startImportRow = new TransferListRow();
        startImportRow.initData(0, 0, -1, 0L, 0, "start import", "start import", 0);
        startDeletionRow = new TransferListRow();
        startDeletionRow.initData(0, 7, -1, 0L, 0, "start deletion", "start deletion", 0);
        goUpRow = new TransferListRow();
        goUpRow.initData(0, 2, -1, 0L, 0, "go up", "go up", 0);
        selectAllRow = new TransferListRow();
        selectAllRow.initData(1, 1, -1, 0L, 0, "select all", "select all", 0);
        dummyRow = new TransferListRow();
        dummyRow.initData(0, 6, 23, 0L, 0, "???", "???", 0);
    }

    public static class EntryComparator
    implements ListRowComparator {
        private boolean startTransferEntry = false;
        private boolean selectAllEntry = false;
        private boolean goUpEntry;
        private long entryID;
        private int entryType;

        public EntryComparator() {
            this(false, 0L, -1);
        }

        public EntryComparator(long l, int n) {
            this(false, l, n);
        }

        public EntryComparator(boolean bl, long l, int n) {
            this.goUpEntry = bl;
            this.entryID = l;
            this.entryType = n;
        }

        public boolean isInitialised() {
            return this.entryID != 0L && !this.startTransferEntry && !this.selectAllEntry;
        }

        public void clear() {
            this.setEntry(false, 0L, -1);
        }

        public void setStartTransferEntry() {
            this.startTransferEntry = true;
            this.selectAllEntry = false;
            this.goUpEntry = false;
            this.entryID = 0L;
            this.entryType = -1;
        }

        public void setSelectAllEntry() {
            this.startTransferEntry = false;
            this.selectAllEntry = true;
            this.goUpEntry = false;
            this.entryID = 0L;
            this.entryType = -1;
        }

        public void setEntry(long l, int n) {
            this.setEntry(false, l, n);
        }

        public void setEntry(boolean bl, long l, int n) {
            this.startTransferEntry = false;
            this.selectAllEntry = false;
            this.goUpEntry = bl;
            this.entryID = l;
            this.entryType = n;
        }

        public long getEntryID() {
            return this.entryID;
        }

        public int getEntryType() {
            return this.entryType;
        }

        public boolean equals(ListRow listRow) {
            if (listRow != null) {
                TransferListRow transferListRow = (TransferListRow)listRow;
                if (this.entryID == transferListRow.getEntryID()) {
                    int n = ((IntegerListCell)listRow.getCell(1)).getValue();
                    if (this.entryType == n) {
                        int n2 = ((IntegerListCell)listRow.getCell(0)).getValue();
                        switch (n2) {
                            case 0: {
                                return this.startTransferEntry;
                            }
                            case 1: {
                                return this.selectAllEntry;
                            }
                            case 2: {
                                return this.goUpEntry;
                            }
                        }
                        return !this.startTransferEntry && !this.selectAllEntry && !this.goUpEntry;
                    }
                }
            }
            return false;
        }
    }

    public static class InvalidDataException
    extends Exception {
        protected InvalidDataException(String string) {
            super(string);
        }
    }
}

