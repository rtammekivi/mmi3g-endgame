/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.model;

import de.audi.atip.hmi.model.AbstractModelBank;
import de.audi.atip.hmi.model.BufferedFolderListContentModel;
import de.audi.atip.hmi.model.BufferedListModel;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.modelaccess.BufferedFolderListModelApp;
import de.audi.atip.hmi.modelaccess.FolderListModelGUI;
import de.audi.atip.log.LogChannel;
import de.audi.atip.util.SimpleIntIntMap;

public class BufferedFolderListModel
extends BufferedListModel
implements BufferedFolderListModelApp,
FolderListModelGUI {
    private int indexRS = 5;
    protected final Object mutex = this;
    private BufferedFolderListContentModel contentModel;
    private LogChannel lc = AbstractModelBank.getModelLogChannel();
    private SimpleIntIntMap folderStates = new SimpleIntIntMap();
    private int maxCols = 0;
    private int maxRows = 0;

    public BufferedFolderListModel(int n) {
        super(n);
    }

    public BufferedFolderListModel(int n, int n2) {
        super(n, n2);
    }

    public synchronized void contentChanged() {
        try {
            if (this.isTransactionRunning()) {
                this.abortTransaction();
            }
            this.beginTransaction();
            this.clear();
            int selected = -1;
            int n = -1;
            final int rowIdByIndex = this.contentModel.getRowIdByIndex(this.contentModel.getSelected());
            final int length = this.contentModel.getLength();
            final ListCell[] array = new ListCell[this.maxCols];
            for (int i = 0; i < length; ++i) {
                this.contentModel.getRow(i, array);
                if (((IntegerListCell)array[2]).getValue() == 1) {
                    final int value = ((IntegerListCell)array[1]).getValue();
                    final int value2 = this.folderStates.get(value);
                    if (value2 == 1) {
                        array[this.indexRS] = new IntegerListCell(((IntegerListCell)array[3]).getValue());
                        array[2] = new IntegerListCell(1);
                    }
                    else {
                        if (value2 == -1) {
                            this.folderStates.add(value, 0);
                        }
                        array[this.indexRS] = new IntegerListCell(((IntegerListCell)array[4]).getValue());
                        array[2] = new IntegerListCell(2);
                    }
                }
                else if (this.folderStates.get(((IntegerListCell)array[1]).getValue()) == 0) {
                    if (((IntegerListCell)array[0]).getValue() == rowIdByIndex) {
                        selected = n;
                    }
                    continue;
                }
                else {
                    array[2] = new IntegerListCell(0);
                }
                this.addRow(array);
                ++n;
                if (((IntegerListCell)array[0]).getValue() == rowIdByIndex) {
                    selected = n;
                }
            }
            this.setStatus(this.contentModel.getStatus());
            this.resetHints();
            this.addHint(this.contentModel.getHints());
            super.setSelected(selected);
            this.endTransaction();
        }
        catch (final Exception ex) {
            this.lc.log(10000, 1966150, ex);
            ex.printStackTrace();
            if (this.isTransactionRunning()) {
                this.abortTransaction();
            }
        }
    }

    public SimpleIntIntMap getFolderStates() {
        return this.folderStates;
    }

    public int getIndexByRowId(int n) {
        int n2 = -1;
        int n3 = this.getLength();
        for (int i = 0; i < n3; ++i) {
            IntegerListCell integerListCell = (IntegerListCell)this.getCell(i, 0);
            if (integerListCell.getValue() == n) {
                n2 = i;
                break;
            }
        }
        return n2;
    }

    public int getRowForID(int n) {
        return this.getIndexByRowId(n);
    }

    public int getRowID(int n) {
        return this.getRowIdByIndex(n);
    }

    public boolean isOpen(int n) {
        int n2 = this.folderStates.get(n);
        if (n2 == 1) {
            return true;
        }
        if (n2 == -1) {
            this.folderStates.add(n, 0);
        }
        return false;
    }

    public boolean isVisible(int n) {
        if (this.getIndexByRowId(n) != -1) {
            return true;
        }
        return false;
    }

    public void itemSelected(int n, int n2) {
        this.itemSelected(n, this.getRowIdByIndex(n), n2);
    }

    public int itemSelected(int n, int n2, int n3) {
        this.lc.log(100000000, 1966151, (long)n, (long)n2);
        if (n >= this.getLength()) {
            n = this.getIndexByRowId(n2);
        } else if (n2 != this.getRowIdByIndex(n)) {
            n = this.getIndexByRowId(n2);
        }
        if (n == -1) {
            return n;
        }
        if (this.isFolder(n)) {
            int n4 = this.getFolderIdByIndex(n);
            super.setStatus(0);
            if (this.isOpen(n4)) {
                this.lc.log(100000000, 1966152);
                this.folderStates.add(n4, 0);
            } else {
                this.lc.log(100000000, 1966153);
                this.folderStates.add(n4, 1);
            }
            this.contentModel.requestContent(this);
            int n5 = this.getIndexByRowId(n2);
            return n5;
        }
        super.itemSelected(n, n3);
        return this.getIndexByRowId(n2);
    }

    public void setContentModel(BufferedFolderListContentModel bufferedFolderListContentModel) {
        this.contentModel = bufferedFolderListContentModel;
        bufferedFolderListContentModel.registerView(this);
    }

    public void setFolderStates(SimpleIntIntMap simpleIntIntMap) {
        this.folderStates = simpleIntIntMap;
        if (this.contentModel != null) {
            this.contentModel.requestContent(this);
        }
    }

    public void setMaxColumns(int n) {
        this.maxCols = n;
        super.setMaxColumns(n);
    }

    public void setMaxRows(int n) {
        this.maxRows = n;
        super.setMaxRows(this.maxRows);
    }

    public synchronized void setSelected(final int n) {
        int selected = -1;
        if (n != -1) {
            selected = this.getIndexByRowId(n);
            if (selected == -1) {
                final int folderIdByIndex = this.contentModel.getFolderIdByIndex(this.contentModel.getSelected());
                selected = this.getIndexByFolderId(folderIdByIndex);
            }
        }
        super.setSelected(selected);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    private int getFolderIdByIndex(int n) {
        synchronized (this.mutex) {
            return ((IntegerListCell)this.getCell(n, 1)).getValue();
        }
    }

    private int getIndexByFolderId(int n) {
        int n2 = -1;
        int n3 = this.getLength();
        for (int i = 0; i < n3; ++i) {
            IntegerListCell integerListCell = (IntegerListCell)this.getCell(i, 1);
            if (integerListCell.getValue() == n) {
                n2 = i;
                break;
            }
        }
        return n2;
    }

    private int getRowIdByIndex(int n) {
        if (n >= this.getLength() || n < 0) {
            return -1;
        }
        return ((IntegerListCell)this.getCell(n, 0)).getValue();
    }

    private boolean isFolder(int n) {
        if (((IntegerListCell)this.getCell(n, 2)).getValue() != 0) {
            return true;
        }
        return false;
    }

    public void setRecordSetColumn(int n) {
        this.indexRS = n;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void getSelected(int[] nArray) {
        synchronized (this.mutex) {
            nArray[0] = this.getSelected();
            nArray[1] = this.getRowID(nArray[0]);
        }
    }
}

