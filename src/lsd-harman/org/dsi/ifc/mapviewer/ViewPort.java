/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.mapviewer;

import java.io.StringWriter;
import org.dsi.ifc.mapviewer.CPNavLocationWgs84;

public class ViewPort {
    public CPNavLocationWgs84 position;
    public short rotation;
    public int zoomIdx;

    public ViewPort() {
        this.position = null;
        this.rotation = 0;
        this.zoomIdx = 0;
    }

    public ViewPort(CPNavLocationWgs84 cPNavLocationWgs84, short s, int n) {
        this.position = cPNavLocationWgs84;
        this.rotation = s;
        this.zoomIdx = n;
    }

    public CPNavLocationWgs84 getPosition() {
        return this.position;
    }

    public short getRotation() {
        return this.rotation;
    }

    public int getZoomIdx() {
        return this.zoomIdx;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("ViewPort(");
        stringWriter.write(null != this.position ? this.position.toString() : "<null>");
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.rotation));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.zoomIdx));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

