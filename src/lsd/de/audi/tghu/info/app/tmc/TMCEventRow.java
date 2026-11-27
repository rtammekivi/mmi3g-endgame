/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.info.app.tmc;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.model.LongListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.interapp.icon.RenderingInfo;
import de.audi.tghu.info.app.tmc.TMCListRowBuilder;

public class TMCEventRow
extends ListRow {
    public static final int MSG_ID_CELL = 4;
    public static final int EVENT_SHORT_TEXT = 2;
    public static final int ROW_NUMBER_OF_CELLS = 5;

    public TMCEventRow() {
        super(new ListCell[4]);
    }

    public TMCEventRow(long l, RenderingInfo renderingInfo, String string, boolean bl) {
        super(new ListCell[]{new IntegerListCell(TMCEventRow.getFormat(renderingInfo)), TMCListRowBuilder.getEventIcon(renderingInfo), new TextListCell(string), new IntegerListCell(TMCEventRow.getIntForLastMessageOnRoute(bl)), new LongListCell(l)});
    }

    private static int getFormat(RenderingInfo renderingInfo) {
        if (renderingInfo == null) {
            return 5;
        }
        return 4;
    }

    private static int getIntForLastMessageOnRoute(boolean bl) {
        if (bl) {
            return 1;
        }
        return -1;
    }

    public String getEventShortText() {
        return ((TextListCell)this.getCell(2)).getText();
    }

    public long getMsgID() {
        return ((LongListCell)this.getCell(4)).getValue();
    }

    public String toString() {
        StringBuffer stringBuffer = new StringBuffer(100);
        stringBuffer.append("ID: ");
        stringBuffer.append(this.getMsgID());
        stringBuffer.append(", event short text: ");
        stringBuffer.append(this.getEventShortText());
        return stringBuffer.toString();
    }

    public boolean equals(Object object) {
        try {
            TMCEventRow tMCEventRow = (TMCEventRow)object;
            long l = ((LongListCell)this.getCell(4)).getValue();
            long l2 = ((LongListCell)tMCEventRow.getCell(4)).getValue();
            return l == l2;
        }
        catch (Exception exception) {
            return false;
        }
    }
}

