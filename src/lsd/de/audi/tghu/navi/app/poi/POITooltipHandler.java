/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.poi;

import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.model.TooltipListener;
import de.audi.atip.hmi.modelaccess.TooltipModelApp;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.poi.POIContext;
import de.audi.tghu.navi.app.poi.POIContextManager;
import de.audi.tghu.navi.app.poi.PetrolStationService;
import de.audi.tghu.navi.app.poi.google.GoogleSearchListener;
import de.audi.tghu.navi.app.slidinglist.poi.GoogleListRow;
import de.audi.tghu.navi.app.slidinglist.poi.PetrolStationRow;
import de.audi.tghu.navi.app.slidinglist.poi.TooltipDataProvider;
import de.audi.tghu.navi.app.slidinglist.poi.TooltipRow;

public class POITooltipHandler
implements TooltipListener {
    private static POITooltipHandler tooltipHandler;
    private TooltipModelApp tooltipModel;
    private TooltipDataProvider affectedRow;
    private int currentFormat;
    private static PetrolStationRow tmpPetrolStationRow;
    private static GoogleListRow tmpGoogleListRow;

    private POITooltipHandler() {
        this.tooltipModel = Navigation.getModelBank().navPOITooltip;
        this.tooltipModel.setMaxColumns(TooltipRow.getMaxColumns());
        this.tooltipModel.setMaxRows(2);
        this.tooltipModel.setListener(this);
    }

    public static POITooltipHandler getInstance() {
        if (tooltipHandler == null) {
            tooltipHandler = new POITooltipHandler();
        }
        return tooltipHandler;
    }

    public void tooltipDataRequested(int n, int n2, int n3, boolean bl) {
        if (n != 40433) {
            Navigation.getLogChannel().log(100000, 263581, (long)n);
            return;
        }
        POIContext pOIContext = POIContextManager.getInstance().getCurrentContext();
        if (pOIContext == null) {
            Navigation.getLogChannel().log(100000, 263582);
            return;
        }
        switch (n2) {
            case 40359: {
                boolean bl2 = PetrolStationService.getInstance().fillPetrolStationRowAt(0, n3, tmpPetrolStationRow);
                if (bl2) {
                    this.affectedRow = tmpPetrolStationRow;
                    this.currentFormat = 2;
                    this.updateTooltip();
                    break;
                }
                Navigation.getLogChannel().log(10000000, 263583);
                this.affectedRow = null;
                break;
            }
            case 40360: {
                boolean bl3 = PetrolStationService.getInstance().fillPetrolStationRowAt(1, n3, tmpPetrolStationRow);
                if (bl3) {
                    this.affectedRow = tmpPetrolStationRow;
                    this.currentFormat = 2;
                    this.updateTooltip();
                    break;
                }
                Navigation.getLogChannel().log(10000000, 263583);
                this.affectedRow = null;
                break;
            }
            case 40440: {
                boolean bl4 = GoogleSearchListener.getInstance().getGoogleSearchService().fillGoogleListRowAt(n3, tmpGoogleListRow);
                if (bl4) {
                    this.affectedRow = tmpGoogleListRow;
                    this.currentFormat = 2;
                    this.updateTooltip();
                    break;
                }
                Navigation.getLogChannel().log(10000000, 263584);
                this.affectedRow = null;
                break;
            }
            default: {
                Navigation.getLogChannel().log(100000, 263585, (long)n2);
                this.affectedRow = null;
            }
        }
    }

    public void tooltipDataRequested(int n, int n2, ListRow listRow, boolean bl) {
        POIContext pOIContext;
        if (n != 40433) {
            Navigation.getLogChannel().log(100000, 263581, (long)n);
        }
        if ((pOIContext = POIContextManager.getInstance().getCurrentContext()) == null) {
            Navigation.getLogChannel().log(100000, 263582);
            return;
        }
        switch (n2) {
            case 40129: 
            case 40137: {
                this.affectedRow = (TooltipDataProvider)((Object)listRow);
                this.currentFormat = POITooltipHandler.computeCurrentFormat();
                this.updateTooltip();
                break;
            }
            case 40348: {
                this.affectedRow = (TooltipDataProvider)((Object)listRow);
                this.currentFormat = 2;
                this.updateTooltip();
                break;
            }
            default: {
                Navigation.getLogChannel().log(100000, 263585, (long)n2);
                this.affectedRow = null;
            }
        }
    }

    public void tooltipVisible(int n, int n2) {
    }

    public void tooltipHidden(int n, int n2) {
        if (n != 40433) {
            Navigation.getLogChannel().log(100000, 263586, (long)n);
        }
        this.affectedRow = null;
    }

    public void updateTooltip() {
        if (this.affectedRow != null) {
            ListRow[] listRowArray;
            TooltipRow tooltipRow = null;
            if (this.affectedRow.isToRefine() || this.affectedRow.getIcon() == -1) {
                tooltipRow = new TooltipRow(this.affectedRow, 3);
            } else {
                tooltipRow = new TooltipRow(this.affectedRow, 0);
            }
            TooltipRow tooltipRow2 = null;
            if (this.currentFormat == 1 || this.currentFormat == 2) {
                tooltipRow2 = new TooltipRow(this.affectedRow, this.currentFormat);
            }
            if (tooltipRow2 == null) {
                listRowArray = new ListRow[1];
                listRowArray[0] = tooltipRow;
            } else {
                listRowArray = new ListRow[2];
                listRowArray[0] = tooltipRow;
                listRowArray[1] = tooltipRow2;
            }
            this.tooltipModel.setData(listRowArray);
        }
    }

    private static int computeCurrentFormat() {
        POIContext pOIContext;
        int n;
        pOIContext = POIContextManager.getInstance().getCurrentContext();
        if (pOIContext == null) {
            Navigation.getLogChannel().log(10000000, 263587);
            n = 0;
        } else {
            int n2 = pOIContext.getPOIInputType();
            switch (n2) {
                case 5: 
                case 6: {
                    n = 2;
                    break;
                }
                case 4: {
                    n = 1;
                    break;
                }
                default: {
                    n = 0;
                }
            }
        }
        return n;
    }

    static {
        tmpPetrolStationRow = new PetrolStationRow();
        tmpGoogleListRow = new GoogleListRow();
    }
}

