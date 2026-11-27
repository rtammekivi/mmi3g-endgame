/*
 * Decompiled with CFR 0.152.
 */
package fi.hybrid.commons;

public final class HGException
extends RuntimeException {
    private int type;
    private Object details;

    HGException(int n, String string, Object object) {
        super(string);
        this.type = n;
        this.details = object;
    }

    public int getType() {
        return this.type;
    }

    public Object getDetails() {
        return this.details;
    }
}

