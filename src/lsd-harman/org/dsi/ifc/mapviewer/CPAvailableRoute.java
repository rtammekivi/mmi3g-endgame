/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.mapviewer;

import java.io.StringWriter;
import org.dsi.ifc.mapviewer.CPNavSegmentID;

public class CPAvailableRoute {
    public CPNavSegmentID navSegmentID;
    public long changeIndicator;
    public boolean isComplete;

    public CPAvailableRoute() {
        this.navSegmentID = null;
        this.changeIndicator = 0L;
        this.isComplete = false;
    }

    public CPAvailableRoute(CPNavSegmentID cPNavSegmentID, long l, boolean bl) {
        this.navSegmentID = cPNavSegmentID;
        this.changeIndicator = l;
        this.isComplete = bl;
    }

    public CPNavSegmentID getNavSegmentID() {
        return this.navSegmentID;
    }

    public long getChangeIndicator() {
        return this.changeIndicator;
    }

    public boolean isIsComplete() {
        return this.isComplete;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("CPAvailableRoute(");
        stringWriter.write(null != this.navSegmentID ? this.navSegmentID.toString() : "<null>");
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.changeIndicator));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.isComplete));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

