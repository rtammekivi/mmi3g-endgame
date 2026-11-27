/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.info.app.tmc;

import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.model.TextListCell;

public class TMCEngineeringRow
extends ListRow {
    public TMCEngineeringRow(String string) {
        super(new ListCell[]{new TextListCell(string), new TextListCell("")});
    }

    public String getText() {
        TextListCell textListCell = (TextListCell)this.getCell(0);
        return textListCell.getText();
    }

    public boolean equals(Object object) {
        try {
            TMCEngineeringRow tMCEngineeringRow = (TMCEngineeringRow)object;
            return tMCEngineeringRow.getText().equals(this.getText());
        }
        catch (Exception exception) {
            return false;
        }
    }
}

