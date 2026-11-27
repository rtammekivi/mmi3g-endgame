/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.slidinglist.poi;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListRow;
import de.audi.tghu.navi.app.poi.POIContextManager;
import de.audi.tghu.navi.app.poi.POIDistanceCalculator;
import de.audi.tghu.navi.app.slidinglist.SlidingListRowBuilder;
import de.audi.tghu.navi.app.slidinglist.poi.POINameRow;
import org.dsi.ifc.navigation.LIValuelistelement;

public class POINameListModuleRow
extends POINameRow {
    private static final int NO_ICON_OFFSET = 0;
    private static final int SUBMENU_OFFSET = 3;
    private static final POINameListModuleRowBuilder poiNameListModuleRowBuilder = new POINameListModuleRowBuilder();

    public POINameListModuleRow(LIValuelistelement lIValuelistelement, int n) {
        super(lIValuelistelement, n);
    }

    public SlidingListRowBuilder getBuilder() {
        return poiNameListModuleRowBuilder;
    }

    public int getLLDType() {
        int n = 0;
        switch (POIContextManager.getInstance().getCurrentContext().getPOIInputType()) {
            case 5: 
            case 6: {
                n = 0;
                break;
            }
            case 4: {
                n = 1;
                break;
            }
            case 3: 
            case 7: 
            case 8: {
                n = 2;
                break;
            }
            default: {
                n = 2;
            }
        }
        return n;
    }

    public boolean isToRefine() {
        IntegerListCell integerListCell = (IntegerListCell)this.getCell(4);
        return integerListCell.getValue() >= 3;
    }

    public int getNoIconOffset() {
        return 0;
    }

    public int getSubmenuOffset() {
        return 3;
    }

    private static final class POINameListModuleRowBuilder
    implements SlidingListRowBuilder {
        private POINameListModuleRowBuilder() {
        }

        public ListRow buildListRow(LIValuelistelement lIValuelistelement, int n) {
            POINameListModuleRow pOINameListModuleRow = new POINameListModuleRow(lIValuelistelement, n);
            int n2 = POIDistanceCalculator.getInstance().getStoredRRD(n);
            if (n2 != -1) {
                pOINameListModuleRow.setRRDDistance(n2);
            }
            return pOINameListModuleRow;
        }
    }
}

