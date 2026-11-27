/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.interapp.icon;

public class RenderingInfo {
    private int resourceId;

    public RenderingInfo(int n) {
        this.resourceId = n;
    }

    public int getResourceId() {
        return this.resourceId;
    }

    public String toString() {
        StringBuffer stringBuffer = new StringBuffer(50);
        stringBuffer.append("[resource ID: ");
        stringBuffer.append(this.resourceId);
        stringBuffer.append("]");
        return stringBuffer.toString();
    }
}

