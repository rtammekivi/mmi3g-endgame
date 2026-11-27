/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.addressbook.app.common;

public class ViewWindowRequestInfo {
    public static final int REQUEST_TYPE_START_VIEW = -1;
    private int type;
    private int count;
    private long refEntryId;
    private int viewType;

    public ViewWindowRequestInfo(int n, int n2, long l, int n3) {
        this.type = n;
        this.count = n2;
        this.refEntryId = l;
        this.viewType = n3;
    }

    public int getType() {
        return this.type;
    }

    public int getCount() {
        return this.count;
    }

    public long getRefEntryId() {
        return this.refEntryId;
    }

    public int getViewType() {
        return this.viewType;
    }
}

