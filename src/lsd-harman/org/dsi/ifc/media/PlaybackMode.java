/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.media;

import java.io.StringWriter;

public class PlaybackMode {
    public int modeID;
    public int scope;
    public int modeFlag;
    public int extraTag;

    public PlaybackMode() {
        this.modeID = 0;
        this.scope = 0;
        this.modeFlag = 0;
        this.extraTag = 0;
    }

    public PlaybackMode(int n, int n2, int n3, int n4) {
        this.modeID = n;
        this.scope = n2;
        this.modeFlag = n3;
        this.extraTag = n4;
    }

    public int getModeID() {
        return this.modeID;
    }

    public int getScope() {
        return this.scope;
    }

    public int getModeFlag() {
        return this.modeFlag;
    }

    public int getExtraTag() {
        return this.extraTag;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("PlaybackMode(");
        stringWriter.write(String.valueOf(this.modeID));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.scope));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.modeFlag));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.extraTag));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

