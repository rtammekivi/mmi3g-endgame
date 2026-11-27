/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.mapviewer;

import java.io.StringWriter;
import org.dsi.ifc.mapviewer.CPRect;
import org.dsi.ifc.navigation.Location;

public class CPPosInfo {
    public int eInfoType;
    public long ObjectId;
    public Location tLocation;
    public CPRect displayPosition;
    public String infoTxt;

    public CPPosInfo() {
        this.eInfoType = 0;
        this.ObjectId = 0L;
        this.tLocation = null;
        this.displayPosition = null;
        this.infoTxt = null;
    }

    public CPPosInfo(int n, long l, Location location, CPRect cPRect, String string) {
        this.eInfoType = n;
        this.ObjectId = l;
        this.tLocation = location;
        this.displayPosition = cPRect;
        this.infoTxt = string;
    }

    public int getEInfoType() {
        return this.eInfoType;
    }

    public long getObjectId() {
        return this.ObjectId;
    }

    public Location getTLocation() {
        return this.tLocation;
    }

    public CPRect getDisplayPosition() {
        return this.displayPosition;
    }

    public String getInfoTxt() {
        return this.infoTxt;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("CPPosInfo(");
        stringWriter.write(String.valueOf(this.eInfoType));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.ObjectId));
        stringWriter.write(",");
        stringWriter.write(null != this.tLocation ? this.tLocation.toString() : "<null>");
        stringWriter.write(",");
        stringWriter.write(null != this.displayPosition ? this.displayPosition.toString() : "<null>");
        stringWriter.write(",");
        stringWriter.write(this.infoTxt);
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

