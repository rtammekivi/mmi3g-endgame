/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.phone.app.sms;

import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.model.ObjectListCell;
import de.audi.atip.hmi.model.TextListCell;

public class SMSTemplateRow
extends ListRow {
    public SMSTemplateRow() {
        super(new ListCell[3]);
    }

    public SMSTemplateRow(String string, String string2, boolean bl) {
        super(new ListCell[]{new TextListCell((String)string2), new TextListCell((String)string), new ObjectListCell((Object)new Boolean((boolean)bl))});
    }

    public String getTemplateName() {
        return ((TextListCell)this.getCell((int)1)).getText();
    }

    public String getTemplate() {
        return ((TextListCell)this.getCell((int)0)).getText();
    }

    public boolean isStatic() {
        return ((Boolean)((ObjectListCell)this.getCell((int)2)).value).booleanValue();
    }

    public boolean equals(Object object) {
        try {
            SMSTemplateRow sMSTemplateRow = (SMSTemplateRow)object;
            if (this.getTemplate().equals((Object)sMSTemplateRow.getTemplate()) && this.getTemplateName().equals((Object)sMSTemplateRow.getTemplateName())) {
                return true;
            }
            return false;
        }
        catch (Exception exception) {
            exception.printStackTrace();
            return false;
        }
    }
}

