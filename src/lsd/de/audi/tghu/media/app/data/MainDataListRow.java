/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.data;

import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.tghu.media.app.data.DataListRow;

public class MainDataListRow
extends DataListRow {
    public static final int COLUMNS = 6;
    private static final int COL_PLAY_TIME = 5;
    public static final MainDataListRow goUpRow = new MainDataListRow();
    public static final MainDataListRow dummyRow;

    private MainDataListRow() {
    }

    public MainDataListRow(int n, int n2, long l, int n3, String string, String string2, String string3) throws DataListRow.InvalidDataException {
        int n4;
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
                n4 = 1;
                break;
            }
            case 21: 
            case 22: {
                n4 = 2;
                if (!(string != null && string.length() != 0)) {
                    string = "unknown Folder";
                }
                break;
            }
            case 14: 
            case 15: 
            case 16: {
                if (string == null || string.length() == 0) {
                    n4 = 1;
                    string = null;
                    break;
                }
                n4 = 2;
                break;
            }
            case 23: 
            case 24: 
            case 25: 
            case 26: {
                n4 = DataListRow.displayMode == 1 ? 4 : 3;
                if (!(string != null && string.length() != 0)) {
                    string = "unknown Title";
                }
                break;
            }
            default: {
                throw new DataListRow.InvalidDataException("unknown entry type " + n2);
            }
        }
        if (string2 == null || string2.length() == 0) {
            string2 = string;
        }
        this.initData(n, n4, n2, l, n3, string, string2, string3);
    }

    protected void initData(int n, int n2, int n3, long l, int n4, String string, String string2, String string3) {
        ListCell[] listCellArray = new ListCell[6];
        this.initGenericData(listCellArray, n, n2, n3, l, n4, string, string2);
        listCellArray[5] = new TextListCell(string3);
        this.setCells(listCellArray);
    }

    public boolean setPlayTime(String string) {
        TextListCell textListCell = (TextListCell)this.cells[5];
        if (string == null || !string.equals(textListCell.getText())) {
            textListCell.setText(string);
            return true;
        }
        return false;
    }

    public String getPlayTime() {
        return ((TextListCell)this.cells[5]).getText();
    }

    static {
        goUpRow.initData(0, 0, 22, 0L, 0, "go up", "go up", "");
        dummyRow = new MainDataListRow();
        dummyRow.initData(0, 4, 23, 0L, 4, "???", "???", "");
    }
}

