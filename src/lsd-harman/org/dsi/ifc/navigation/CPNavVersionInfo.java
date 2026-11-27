/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.navigation;

import java.io.StringWriter;

public class CPNavVersionInfo {
    public String navVersion;

    public CPNavVersionInfo() {
        this.navVersion = null;
    }

    public CPNavVersionInfo(String string) {
        this.navVersion = string;
    }

    public String getNavVersion() {
        return this.navVersion;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("CPNavVersionInfo(");
        stringWriter.write(this.navVersion);
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

