// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.info.app.tmc;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.interapp.icon.RenderingInfo;
import de.audi.atip.interapp.icon.ExtRenderingInfo;
import org.dsi.ifc.tmc.TmcMessageExt;
import de.audi.atip.hmi.model.ListRow;

public class TMCDetailMessageRow extends ListRow
{
    public TMCDetailMessageRow(final TmcMessageExt tmcMessageExt, final ExtRenderingInfo extRenderingInfo, final RenderingInfo[] array, final long n) {
        final ListCell[] cells = new ListCell[20];
        cells[0] = TMCListRowBuilder.getRoadIcon(tmcMessageExt, extRenderingInfo);
        cells[1] = new TextListCell(TMCListRowBuilder.getDirection(tmcMessageExt, extRenderingInfo));
        cells[2] = new IntegerListCell(TMCListRowBuilder.getArrowIcon(tmcMessageExt));
        final long reserved = tmcMessageExt.getReserved();
        cells[3] = new TextListCell(tmcMessageExt.getDirectionOfRoad2());
        if ((reserved & Long.MIN_VALUE) == Long.MIN_VALUE) {
            cells[4] = new TextListCell(tmcMessageExt.getStartLocation());
            cells[5] = new TextListCell("");
        }
        else {
            cells[4] = new TextListCell(tmcMessageExt.getStartLocation());
            cells[5] = new TextListCell(tmcMessageExt.getEndLocation());
        }
        final String[] eventText = tmcMessageExt.getEventText();
        if (eventText == null || eventText.length < 2) {
            for (int i = 1; i < 6; ++i) {
                cells[4 + 2 * i] = null;
                cells[4 + 2 * i + 1] = new TextListCell("");
            }
        }
        else {
            final int n2 = eventText.length - 1;
            for (int j = 1; j < 6; ++j) {
                if (j > n2) {
                    cells[4 + 2 * j] = null;
                    cells[4 + 2 * j + 1] = new TextListCell("");
                }
                else {
                    if (array == null || array.length <= j) {
                        cells[4 + 2 * j] = null;
                    }
                    else {
                        cells[4 + 2 * j] = TMCListRowBuilder.getEventIcon(array[j]);
                    }
                    cells[4 + 2 * j + 1] = new TextListCell(eventText[j]);
                }
            }
        }
        if (n <= 0L || !tmcMessageExt.onRoute) {
            cells[16] = new TextListCell("");
        }
        else {
            cells[16] = new TextListCell(TMCCalculationHelper.calculateDistance(n));
        }
        if (tmcMessageExt.getEventDelay() <= 0L) {
            cells[17] = new TextListCell("");
        }
        else {
            cells[17] = new TextListCell(TMCCalculationHelper.calculateTime(tmcMessageExt.getEventDelay()));
        }
        cells[18] = new TextListCell("");
        if (tmcMessageExt.getEventDuration() <= 0L) {
            cells[19] = new TextListCell("");
        }
        else {
            cells[19] = new TextListCell(TMCCalculationHelper.calculateTime(tmcMessageExt.getEventDuration()));
        }
        this.setCells(cells);
    }
    
    public boolean equals(final Object o) {
        return this == o;
    }
}
