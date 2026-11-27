/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.data;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.tghu.media.app.data.DataListRow;

public class CombiDataListRow
extends DataListRow {
    public static final int ES_GOUP = 36;
    public static final int ES_FOLDER = 31;
    public static final int ES_AUDIO_FOLDER = 32;
    public static final int ES_VIDEO_FOLDER = 31;
    public static final int ES_IMAGE_FOLDER = 31;
    public static final int ES_PLAYLISTS_FOLDER = 33;
    public static final int ES_PODCASTS_FOLDER = 35;
    public static final int ES_ALL_FOLDER = 37;
    public static final int ES_PLAYLIST = 34;
    public static final int COLUMNS = 7;
    private static final int COL_ENTRY_SYMBOL = 5;
    private static final int COL_SUBMENU_SYMBOL = 6;
    public static final CombiDataListRow goUpRow = new CombiDataListRow();
    public static final CombiDataListRow dummyRow;

    private CombiDataListRow() {
    }

    public CombiDataListRow(int n, int n2, long l, int n3, String string, String string2) throws DataListRow.InvalidDataException {
        int n4;
        int n5 = 31;
        switch (n2) {
            case 0: {
                n4 = 1;
                if (string == null || string.length() == 0) {
                    string = null;
                }
                n5 = 33;
                break;
            }
            case 19: {
                n4 = 1;
                if (string == null || string.length() == 0) {
                    string = null;
                }
                n5 = 35;
                break;
            }
            case 1: 
            case 4: 
            case 7: 
            case 8: 
            case 11: 
            case 17: 
            case 18: {
                n4 = 1;
                if (string == null || string.length() == 0) {
                    string = null;
                }
                n5 = 32;
                break;
            }
            case 2: 
            case 3: 
            case 5: 
            case 6: 
            case 9: 
            case 10: 
            case 12: 
            case 13: {
                n4 = 1;
                if (string == null || string.length() == 0) {
                    string = null;
                }
                n5 = 31;
                break;
            }
            case 20: {
                n4 = 1;
                if (string == null || string.length() == 0) {
                    string = null;
                }
                n5 = 37;
                break;
            }
            case 21: {
                n4 = 2;
                if (string == null || string.length() == 0) {
                    string = "unknown Folder";
                }
                n5 = 34;
                break;
            }
            case 22: {
                n4 = 2;
                if (string == null || string.length() == 0) {
                    string = "unknown Folder";
                }
                n5 = 31;
                break;
            }
            case 14: {
                if (string == null || string.length() == 0) {
                    n4 = 1;
                    string = null;
                } else {
                    n4 = 2;
                }
                n5 = 32;
                break;
            }
            case 16: {
                if (string == null || string.length() == 0) {
                    n4 = 1;
                    string = null;
                } else {
                    n4 = 2;
                }
                n5 = 31;
                break;
            }
            case 15: {
                if (string == null || string.length() == 0) {
                    n4 = 1;
                    string = null;
                } else {
                    n4 = 2;
                }
                n5 = 31;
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
        this.initData(n, n4, n2, l, n3, string, string2, n5);
    }

    protected void initData(int n, int n2, int n3, long l, int n4, String string, String string2, int n5) {
        ListCell[] listCellArray = new ListCell[7];
        this.initGenericData(listCellArray, n, n2, n3, l, n4, string, string2);
        listCellArray[5] = new IntegerListCell(n5);
        listCellArray[6] = new IntegerListCell(17);
        this.setCells(listCellArray);
    }

    public static final int getCombiFolderSymbol(int n) {
        switch (n) {
            case 1: 
            case 4: 
            case 7: 
            case 8: 
            case 11: 
            case 14: 
            case 17: 
            case 18: {
                return 32;
            }
            case 15: {
                return 31;
            }
            case 16: {
                return 31;
            }
            case 0: {
                return 33;
            }
            case 19: {
                return 35;
            }
            case 20: {
                return 37;
            }
            case 21: {
                return 34;
            }
        }
        return 31;
    }

    static {
        goUpRow.initData(0, 0, 22, 0L, 0, "go up", "go up", 36);
        dummyRow = new CombiDataListRow();
        dummyRow.initData(0, 4, 23, 0L, 4, "???", "???", 31);
    }
}

