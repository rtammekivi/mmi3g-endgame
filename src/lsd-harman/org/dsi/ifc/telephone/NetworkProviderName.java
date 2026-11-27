/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.telephone;

import java.io.StringWriter;

public class NetworkProviderName {
    public String telLongProviderName;
    public String telNumProviderName;
    public int telRegMode;

    public NetworkProviderName() {
        this.telLongProviderName = null;
        this.telNumProviderName = null;
        this.telRegMode = 0;
    }

    public NetworkProviderName(String string, String string2, int n) {
        this.telLongProviderName = string;
        this.telNumProviderName = string2;
        this.telRegMode = n;
    }

    public String getTelLongProviderName() {
        return this.telLongProviderName;
    }

    public String getTelNumProviderName() {
        return this.telNumProviderName;
    }

    public int getTelRegMode() {
        return this.telRegMode;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("NetworkProviderName(");
        stringWriter.write(this.telLongProviderName);
        stringWriter.write(",");
        stringWriter.write(this.telNumProviderName);
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.telRegMode));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

