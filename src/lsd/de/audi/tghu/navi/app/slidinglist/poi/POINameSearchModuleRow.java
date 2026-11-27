/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.slidinglist.poi;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListRow;
import de.audi.tghu.navi.app.poi.POIContextManager;
import de.audi.tghu.navi.app.slidinglist.SlidingListRowBuilder;
import de.audi.tghu.navi.app.slidinglist.poi.POINameRow;
import org.dsi.ifc.navigation.LIValuelistelement;

public class POINameSearchModuleRow
extends POINameRow {
    private static final int NO_ICON_OFFSET = 1;
    private static final int SUBMENU_OFFSET = 6;
    private static final POINameSearchModuleRowBuilder poiNameSearchModuleRowBuilder = new POINameSearchModuleRowBuilder();

    public POINameSearchModuleRow(LIValuelistelement lIValuelistelement, int n) {
        super(lIValuelistelement, n);
    }

    public SlidingListRowBuilder getBuilder() {
        return poiNameSearchModuleRowBuilder;
    }

    public int getLLDType() {
        int n = 0;
        switch (POIContextManager.getInstance().getCurrentContext().getPOIInputType()) {
            case 5: 
            case 6: {
                n = 4;
                break;
            }
            case 4: {
                n = 2;
                break;
            }
            case 3: 
            case 7: 
            case 8: {
                n = 0;
                break;
            }
            default: {
                n = 0;
            }
        }
        return n;
    }

    public boolean isToRefine() {
        IntegerListCell integerListCell = (IntegerListCell)this.getCell(4);
        return integerListCell.getValue() >= this.getSubmenuOffset();
    }

    public int getNoIconOffset() {
        return 1;
    }

    public int getSubmenuOffset() {
        return 6;
    }

    private static final class POINameSearchModuleRowBuilder
    implements SlidingListRowBuilder {
        private POINameSearchModuleRowBuilder() {
        }

        public ListRow buildListRow(LIValuelistelement lIValuelistelement, int n) {
            return new POINameSearchModuleRow(lIValuelistelement, n);
        }
    }
}

