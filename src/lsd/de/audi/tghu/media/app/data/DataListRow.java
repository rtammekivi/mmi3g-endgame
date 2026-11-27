/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.data;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.model.ListRowComparator;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.tghu.media.app.data.DataContent;

abstract class DataListRow
extends ListRow {
    private static final int COL_RECORD_SET = 0;
    private static final int COL_ENTRY_TYPE = 1;
    private static final int COL_ENABLED = 2;
    private static final int COL_FILENAME = 3;
    private static final int COL_TITLE = 4;
    protected static final int REC_SET_GO_UP = 0;
    protected static final int REC_SET_SPECIAL_FOLDER = 1;
    protected static final int REC_SET_FOLDER = 2;
    protected static final int REC_SET_FILE_FILENAME = 3;
    protected static final int REC_SET_FILE_TITLE = 4;
    static int displayMode = 0;
    private int recordIdx = -1;
    private long entryID = 0L;
    private int entryFlags = 0;

    DataListRow() {
    }

    protected void initGenericData(ListCell[] listCellArray, int n, int n2, int n3, long l, int n4, String string, String string2) {
        this.recordIdx = n;
        this.entryID = l;
        this.entryFlags = n4;
        listCellArray[0] = new IntegerListCell(n2);
        listCellArray[2] = new IntegerListCell(this.isCorrupted() || this.isDRMprotected() || this.isFolderEntry(n2) && this.isEmpty() ? 0 : 1);
        listCellArray[1] = new IntegerListCell(n3);
        listCellArray[3] = new TextListCell(string);
        listCellArray[4] = new TextListCell(string2);
    }

    public int getRecordIndex() {
        return this.recordIdx;
    }

    private int getRecordSet() {
        return ((IntegerListCell)this.cells[0]).getValue();
    }

    public boolean displayModeChanged() {
        int n = this.getRecordSet();
        if (n == 3 && displayMode == 1 && this.hasTitle()) {
            n = 4;
            ((IntegerListCell)this.cells[0]).setValue(n);
            return true;
        }
        if (n == 4 && displayMode == 0) {
            n = 3;
            ((IntegerListCell)this.cells[0]).setValue(n);
            return true;
        }
        return false;
    }

    public boolean isEnabled() {
        return ((IntegerListCell)this.cells[2]).getValue() == 1;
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

    public boolean isEmpty() {
        return (this.entryFlags & 1) == 1;
    }

    public String getFileName() {
        return ((TextListCell)this.cells[3]).getText();
    }

    public String getTitle() {
        return ((TextListCell)this.cells[4]).getText();
    }

    public boolean isGoUpEntry() {
        return ((IntegerListCell)this.getCell(0)).getValue() == 0;
    }

    public boolean isFolderEntry() {
        int n = this.getRecordSet();
        return this.isFolderEntry(n);
    }

    private boolean isFolderEntry(int n) {
        return n == 1 || n == 2;
    }

    public boolean isSpecialFolderEntry() {
        return this.getRecordSet() == 1;
    }

    public boolean isFileEntry() {
        return DataContent.isFile(((IntegerListCell)this.getCell(1)).getValue());
    }

    public boolean isAudioEntry() {
        return ((IntegerListCell)this.getCell(1)).getValue() == 24;
    }

    public boolean isVideoEntry() {
        return ((IntegerListCell)this.getCell(1)).getValue() == 25;
    }

    public boolean isImageEntry() {
        return ((IntegerListCell)this.getCell(1)).getValue() == 26;
    }

    public boolean hasTitle() {
        String string = ((TextListCell)this.getCell(4)).getText();
        return string != null && string.length() > 0;
    }

    public boolean equals(Object object) {
        boolean bl = false;
        if (object != null) {
            try {
                DataListRow dataListRow = (DataListRow)object;
                if (this.getEntryID() == dataListRow.getEntryID() && this.getEntryType() == dataListRow.getEntryType()) {
                    bl = true;
                }
            }
            catch (ClassCastException classCastException) {
                bl = false;
            }
        }
        return bl;
    }

    public static class EntryComparator
    implements ListRowComparator {
        private boolean goUpEntry;
        private long entryID;
        private int entryType;
        private int recIdx = -1;
        private int visibleLine;

        public EntryComparator() {
            this(false, 0L, 23);
        }

        public EntryComparator(long l, int n) {
            this(false, l, n);
        }

        public EntryComparator(boolean bl, long l, int n) {
            this.goUpEntry = bl;
            this.entryID = l;
            this.entryType = n;
            this.visibleLine = -1;
        }

        public void clear() {
            this.recIdx = -1;
            this.goUpEntry = false;
            this.entryID = 0L;
            this.entryType = 23;
            this.visibleLine = -1;
        }

        public boolean isInitialised() {
            return this.entryID != 0L || this.recIdx != -1;
        }

        public boolean isGoUpEntry() {
            return this.goUpEntry;
        }

        public boolean isFileEntry() {
            return this.recIdx == -1 && !this.goUpEntry && DataContent.isFile(this.entryType);
        }

        public void setEntry(long l, int n) {
            this.setEntry(l, n, -1);
        }

        public void setEntry(long l, int n, int n2) {
            this.setEntry(false, l, n, n2);
        }

        public void setEntry(boolean bl, long l, int n) {
            this.setEntry(bl, l, n, -1);
        }

        public void setEntry(boolean bl, long l, int n, int n2) {
            this.recIdx = -1;
            this.goUpEntry = bl;
            this.entryID = l;
            this.entryType = n;
            this.visibleLine = -1;
            this.visibleLine = bl ? -1 : n2;
        }

        public void setEntry(int n) {
            this.setEntry(n, -1);
        }

        public void setEntry(int n, int n2) {
            this.recIdx = n;
            this.goUpEntry = false;
            this.entryID = 0L;
            this.entryType = 23;
            this.visibleLine = n2;
        }

        public long getEntryID() {
            return this.entryID;
        }

        public int getEntryType() {
            return this.entryType;
        }

        public int getVisibleLine() {
            return this.visibleLine;
        }

        public boolean equals(EntryComparator entryComparator) {
            if (entryComparator != null && this.recIdx == -1 && entryComparator.recIdx == -1 && this.goUpEntry == entryComparator.isGoUpEntry() && this.entryID == entryComparator.getEntryID() && this.entryType == entryComparator.getEntryType()) {
                return true;
            }
            return false;
        }

        public boolean equals(FileComparator fileComparator) {
            if (fileComparator != null && this.isFileEntry()) {
                return this.entryID == fileComparator.getID();
            }
            return false;
        }

        public boolean equals(ListRow listRow) {
            if (listRow != null) {
                DataListRow dataListRow = (DataListRow)listRow;
                if (this.recIdx != -1) {
                    return this.recIdx == dataListRow.getRecordIndex();
                }
                if (this.entryID == dataListRow.getEntryID() && this.entryType == dataListRow.getEntryType() && this.goUpEntry == dataListRow.isGoUpEntry()) {
                    return true;
                }
            }
            return false;
        }

        public boolean equalsFileEntry(long l) {
            if (this.isFileEntry()) {
                return this.entryID == l;
            }
            return false;
        }
    }

    public static class FileComparator
    implements ListRowComparator {
        private long entryID;

        public FileComparator(long l) {
            this.entryID = l;
        }

        public boolean isInitialised() {
            return this.entryID != 0L;
        }

        public void setID(long l) {
            this.entryID = l;
        }

        public long getID() {
            return this.entryID;
        }

        public boolean equals(ListRow listRow) {
            if (listRow != null) {
                DataListRow dataListRow = (DataListRow)listRow;
                if (this.entryID == dataListRow.getEntryID() && DataContent.isFile(dataListRow.getEntryType())) {
                    return true;
                }
            }
            return false;
        }

        public boolean equals(EntryComparator entryComparator) {
            if (entryComparator != null && this.entryID == entryComparator.getEntryID() && DataContent.isFile(entryComparator.getEntryType())) {
                return !entryComparator.isGoUpEntry();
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

