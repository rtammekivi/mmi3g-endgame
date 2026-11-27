/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.map;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.tghu.navi.app.NaviModelBank;
import de.audi.tghu.navi.app.map.NaviInterface;

class RCCI {
    private static RCCI sInstance = null;
    private final ListModelApp mRCCIList;
    private final ChoiceModelApp mRCCIControllerChoice;
    private MixedListRow[] mRCCIListLine;

    static synchronized RCCI GetInstance() {
        if (sInstance == null) {
            sInstance = new RCCI();
        }
        return sInstance;
    }

    private RCCI() {
        NaviModelBank naviModelBank = NaviInterface.GetInstance().getNaviModelBank();
        this.mRCCIList = naviModelBank.navMapRCCIList;
        this.mRCCIControllerChoice = naviModelBank.navMapRCCIControllerChoice;
        this.mRCCIList.setMaxColumns(9);
        this.mRCCIList.setMaxRows(3);
        this.mRCCIListLine = new MixedListRow[3];
        this.mRCCIListLine[0] = new MixedListRow();
        this.mRCCIListLine[1] = new MixedListRow();
        this.mRCCIListLine[2] = new MixedListRow();
        this.mRCCIList.addRow(this.mRCCIListLine[0].getCells());
        this.mRCCIList.addRow(this.mRCCIListLine[1].getCells());
        this.mRCCIList.addRow(this.mRCCIListLine[2].getCells());
        this.mRCCIControllerChoice.forceUpdate(true);
        this.hide();
    }

    void showDiversion(String string, String string2, String string3, String string4, String string5, String string6) {
        ((TextListCell)this.mRCCIListLine[2].getCell(1)).setText(string);
        ((TextListCell)this.mRCCIListLine[2].getCell(2)).setText(string2);
        ((TextListCell)this.mRCCIListLine[2].getCell(3)).setText(string3);
        ((TextListCell)this.mRCCIListLine[2].getCell(4)).setText(string4);
        ((TextListCell)this.mRCCIListLine[2].getCell(5)).setText(string5);
        ((TextListCell)this.mRCCIListLine[2].getCell(6)).setText(string6);
        ((IntegerListCell)this.mRCCIListLine[2].getCell(0)).setValue(4);
        this.show();
    }

    void showExpiredDiversion(String string, String string2) {
        ((TextListCell)this.mRCCIListLine[2].getCell(7)).setText(string);
        ((TextListCell)this.mRCCIListLine[2].getCell(8)).setText(string2);
        ((IntegerListCell)this.mRCCIListLine[2].getCell(0)).setValue(5);
        this.show();
    }

    void showDelay(String string, String string2, String string3, String string4, String string5) {
        ((TextListCell)this.mRCCIListLine[2].getCell(1)).setText(string);
        ((TextListCell)this.mRCCIListLine[2].getCell(2)).setText(string2);
        ((TextListCell)this.mRCCIListLine[2].getCell(3)).setText(string3);
        ((TextListCell)this.mRCCIListLine[2].getCell(4)).setText(string4);
        ((TextListCell)this.mRCCIListLine[2].getCell(5)).setText(string5);
        ((IntegerListCell)this.mRCCIListLine[2].getCell(0)).setValue(6);
        this.show();
    }

    void showExpiredDelay(String string, String string2) {
        ((TextListCell)this.mRCCIListLine[2].getCell(5)).setText(string);
        ((TextListCell)this.mRCCIListLine[2].getCell(8)).setText(string2);
        ((IntegerListCell)this.mRCCIListLine[2].getCell(0)).setValue(7);
        this.show();
    }

    void hide() {
        this.mRCCIControllerChoice.setValue(2);
        this.mRCCIControllerChoice.setStatus(0);
    }

    private void show() {
        this.mRCCIControllerChoice.setValue(1);
        this.mRCCIControllerChoice.setStatus(1);
    }

    private class MixedListRow
    extends ListRow {
        private MixedListRow() {
            ListCell[] listCellArray = new ListCell[9];
            listCellArray[0] = new IntegerListCell(-1);
            listCellArray[1] = new TextListCell("");
            listCellArray[2] = new TextListCell("");
            listCellArray[3] = new TextListCell("");
            listCellArray[4] = new TextListCell("");
            listCellArray[5] = new TextListCell("");
            listCellArray[6] = new TextListCell("");
            listCellArray[7] = new TextListCell("");
            listCellArray[8] = new TextListCell("");
            this.setCells(listCellArray);
        }

        public boolean equals(Object object) {
            return this == object;
        }
    }
}

