/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.phone.app;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.model.TextListCell;

public class CallStackTooltipListRow
extends ListRow {
    CallStackTooltipListRow(String string, String string2, String string3, String string4, int n, int n2) {
        super(new ListCell[]{new TextListCell(string), new TextListCell(string2), new TextListCell(string3), new TextListCell(string4), new IntegerListCell(n), new IntegerListCell(n2)});
    }

    public boolean equals(Object object) {
        return false;
    }
}

