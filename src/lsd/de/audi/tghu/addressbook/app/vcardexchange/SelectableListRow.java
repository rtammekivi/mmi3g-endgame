/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.addressbook.app.vcardexchange;

public interface SelectableListRow {
    public long getAdbEntryUID();

    public void toggleChecked();

    public void setChecked(boolean var1);
}

