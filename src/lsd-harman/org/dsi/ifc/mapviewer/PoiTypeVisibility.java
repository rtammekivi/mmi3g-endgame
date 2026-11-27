/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.mapviewer;

import java.io.StringWriter;

public class PoiTypeVisibility {
    public long poiType;
    public boolean visible;

    public PoiTypeVisibility() {
        this.poiType = 0L;
        this.visible = false;
    }

    public PoiTypeVisibility(long l, boolean bl) {
        this.poiType = l;
        this.visible = bl;
    }

    public long getPoiType() {
        return this.poiType;
    }

    public boolean isVisible() {
        return this.visible;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("PoiTypeVisibility(");
        stringWriter.write(String.valueOf(this.poiType));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.visible));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

