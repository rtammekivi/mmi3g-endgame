/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.mediarecorder;

import java.io.StringWriter;

public class ACTIVE_MEDIA {
    public long deviceID;
    public long mediaID;

    public ACTIVE_MEDIA() {
        this.deviceID = 0L;
        this.mediaID = 0L;
    }

    public ACTIVE_MEDIA(long l, long l2) {
        this.deviceID = l;
        this.mediaID = l2;
    }

    public long getDeviceID() {
        return this.deviceID;
    }

    public long getMediaID() {
        return this.mediaID;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("ACTIVE_MEDIA(");
        stringWriter.write(String.valueOf(this.deviceID));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.mediaID));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

