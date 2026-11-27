/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.map;

import de.audi.atip.hmi.model.ChoiceListener;
import de.audi.atip.hmi.model.IconCell;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.tghu.navi.app.NaviModelBank;
import de.audi.tghu.navi.app.map.Map;
import de.audi.tghu.navi.app.map.NaviInterface;
import de.audi.tghu.navi.app.poi.POICategoryManager;
import de.audi.tghu.navi.app.util.Util;
import org.dsi.ifc.mapviewer.PoiTypeVisibility;
import org.dsi.ifc.navigation.LIValuelistelement;

class MapContentList
implements ListListener,
ChoiceListener,
POICategoryManager.POICategoriesObserver {
    static final int cMaxColumns = 5;
    static final int cMaxRows = 100;
    private final ChoiceModelApp mSetupMapContentAllCategoriesChoice;
    private final ListModelApp mSetupMapContentCategoriesList;
    private int mSizeOfStaticPart;
    private ListCell[][] mLine;

    MapContentList() {
        NaviModelBank naviModelBank = NaviInterface.GetInstance().getNaviModelBank();
        this.mSetupMapContentAllCategoriesChoice = naviModelBank.navSetupMapContentAllCategoriesChoice;
        this.mSetupMapContentAllCategoriesChoice.setValue(0);
        this.mSetupMapContentCategoriesList = naviModelBank.navSetupMapContentCategoriesList;
        this.mSetupMapContentCategoriesList.setMaxColumns(5);
        this.mSetupMapContentCategoriesList.setMaxRows(100);
        this.setupStaticPart(true);
        this.mSetupMapContentAllCategoriesChoice.setChoiceListener(this);
        this.mSetupMapContentCategoriesList.setListListener(this);
    }

    private void setupStaticPart(boolean bl) {
        int n = 0;
        if (bl) {
            this.mSizeOfStaticPart = Util.isBasic() ? 3 : 4;
            this.mLine = new ListCell[this.mSizeOfStaticPart][5];
        }
        this.mLine[n][0] = new IconCell(-1);
        this.mLine[n][1] = null;
        int n2 = 0;
        if (!bl) {
            n2 = Map.GetInstance().getActiveContext().getSetupTMCSymbols() ? 1 : 0;
        }
        this.mLine[n][2] = new IntegerListCell(n2, 1);
        this.mLine[n][3] = new IntegerListCell(0, 2);
        this.mLine[n][4] = new IntegerListCell(2, 2);
        this.mSetupMapContentCategoriesList.addRow(this.mLine[n++]);
        if (!Util.isBasic()) {
            this.mLine[n][0] = new IconCell(-1);
            this.mLine[n][1] = null;
            n2 = 0;
            if (!bl) {
                n2 = Map.GetInstance().getActiveContext().getSetup3DBuildings() ? 1 : 0;
            }
            this.mLine[n][2] = new IntegerListCell(n2, 1);
            this.mLine[n][3] = new IntegerListCell(1, 2);
            this.mLine[n][4] = new IntegerListCell(2, 2);
            this.mSetupMapContentCategoriesList.addRow(this.mLine[n++]);
        }
        this.mLine[n][0] = new IconCell(-1);
        this.mLine[n][1] = null;
        n2 = 0;
        if (!bl) {
            n2 = Map.GetInstance().getActiveContext().getSetupTopBusiness() ? 1 : 0;
        }
        this.mLine[n][2] = new IntegerListCell(n2, 1);
        this.mLine[n][3] = new IntegerListCell(2, 2);
        this.mLine[n][4] = new IntegerListCell(1, 2);
        this.mSetupMapContentCategoriesList.addRow(this.mLine[n++]);
        this.mLine[n][0] = new IconCell(-1);
        this.mLine[n][1] = null;
        n2 = 0;
        if (!bl) {
            n2 = Map.GetInstance().getActiveContext().getSetupTopPrivate() ? 1 : 0;
        }
        this.mLine[n][2] = new IntegerListCell(n2, 1);
        this.mLine[n][3] = new IntegerListCell(3, 2);
        this.mLine[n][4] = new IntegerListCell(1, 2);
        this.mSetupMapContentCategoriesList.addRow(this.mLine[n++]);
        if (this.mSizeOfStaticPart != n) {
            Map.GetInstance().getActiveContext().getLogChannel().log(1000, 263309);
        }
    }

    private IntegerListCell getOldValue(int n) {
        PoiTypeVisibility[] poiTypeVisibilityArray = Map.GetInstance().getActiveContext().getSetupPoiVisible();
        IntegerListCell integerListCell = new IntegerListCell(1, 1);
        if (poiTypeVisibilityArray != null) {
            for (int i = 0; i < poiTypeVisibilityArray.length; ++i) {
                if (poiTypeVisibilityArray[i].getPoiType() == (long)n) {
                    integerListCell.setValue(poiTypeVisibilityArray[i].isVisible() ? 1 : 0);
                    break;
                }
            }
        }
        return integerListCell;
    }

    public void processCategories(LIValuelistelement[] lIValuelistelementArray) {
        int n = lIValuelistelementArray == null ? 0 : lIValuelistelementArray.length;
        n += this.mSizeOfStaticPart;
        this.mSetupMapContentCategoriesList.beginTransaction();
        this.mSetupMapContentCategoriesList.clear();
        this.mLine = new ListCell[n][5];
        this.setupStaticPart(false);
        for (int i = this.mSizeOfStaticPart; i < n; ++i) {
            int n2 = Util.resolvePOIIconRessourceID(lIValuelistelementArray[i - this.mSizeOfStaticPart].getIconIndex(), lIValuelistelementArray[i - this.mSizeOfStaticPart].getSubIconIndex());
            this.mLine[i][0] = new IconCell(n2);
            this.mLine[i][1] = new TextListCell(lIValuelistelementArray[i - this.mSizeOfStaticPart].getData());
            this.mLine[i][2] = this.getOldValue(lIValuelistelementArray[i - this.mSizeOfStaticPart].criteriaNumber);
            this.mLine[i][3] = new IntegerListCell(lIValuelistelementArray[i - this.mSizeOfStaticPart].criteriaNumber, 65535);
            this.mLine[i][4] = new IntegerListCell(0, 2);
            this.mSetupMapContentCategoriesList.addRow(this.mLine[i]);
        }
        this.checkAllCategories();
        this.mSetupMapContentCategoriesList.endTransaction();
    }

    private void checkAllCategories() {
        int n = 1;
        for (int i = 0; i < this.mLine.length; ++i) {
            if (((IntegerListCell)this.mLine[i][2]).getValue() == 0) {
                n = 0;
                break;
            }
        }
        this.mSetupMapContentAllCategoriesChoice.setValue(n);
    }

    private void copyArrayToActiveContext() {
        PoiTypeVisibility[] poiTypeVisibilityArray = new PoiTypeVisibility[this.mLine.length - this.mSizeOfStaticPart];
        for (int i = 0; i < poiTypeVisibilityArray.length; ++i) {
            poiTypeVisibilityArray[i] = new PoiTypeVisibility(((IntegerListCell)this.mLine[i + this.mSizeOfStaticPart][3]).getValue(), ((IntegerListCell)this.mLine[i + this.mSizeOfStaticPart][2]).getValue() == 1);
        }
        Map.GetInstance().getActiveContext().setSetupPoiVisible(poiTypeVisibilityArray, true);
    }

    public void itemSelected(int n, int n2, int n3) {
        if (n == 40532) {
            int n4 = 1 - this.mSetupMapContentAllCategoriesChoice.getValue();
            this.mSetupMapContentAllCategoriesChoice.setValue(n4);
            for (int i = 0; i < this.mLine.length; ++i) {
                IntegerListCell integerListCell = (IntegerListCell)this.mLine[i][2];
                integerListCell.setValue(n4);
                this.mSetupMapContentCategoriesList.setCell(i, 2, integerListCell);
                this.setStaticEntry(i, n4);
            }
            Map.GetInstance().getActiveContext().setPoiTypeVisibilityDirty(true);
        } else {
            int n5;
            IntegerListCell integerListCell = (IntegerListCell)this.mLine[n2][2];
            if (n2 >= this.mSizeOfStaticPart) {
                Map.GetInstance().getActiveContext().setPoiTypeVisibilityDirty(true);
            }
            n5 = 1 - integerListCell.getValue();
            integerListCell.setValue(n5);
            this.mSetupMapContentCategoriesList.setCell(n2, 2, integerListCell);
            this.checkAllCategories();
            this.setStaticEntry(n2, n5);
        }
        this.copyArrayToActiveContext();
    }

    private void setStaticEntry(int n, int n2) {
        int[] nArray = new int[]{0, 1, 2, 3};
        if (Util.isBasic()) {
            nArray = new int[]{0, -1, 1, 2};
        }
        if (n == nArray[0]) {
            Map.GetInstance().getActiveContext().setSetupTMCSymbols(n2 == 1, true);
            return;
        }
        if (n == nArray[1]) {
            Map.GetInstance().getActiveContext().setSetup3DBuildings(n2 == 1, true);
            return;
        }
        if (n == nArray[2]) {
            Map.GetInstance().getActiveContext().setSetupTopBusiness(n2 == 1, true);
            return;
        }
        if (n == nArray[3]) {
            Map.GetInstance().getActiveContext().setSetupTopPrivate(n2 == 1, true);
            return;
        }
    }

    public void itemReleased(int n, int n2, int n3) {
    }

    public void itemFocused(int n, int n2, int n3) {
    }

    public void keyPressed(int n) {
    }

    public void keyReleased(int n) {
    }

    public void keyTyped(int n) {
    }
}

