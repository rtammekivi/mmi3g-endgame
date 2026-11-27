/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.telephone;

import java.io.StringWriter;

public class NetworkProvider {
    public String telLongProviderName;
    public String telNumProviderName;
    public int telProviderState;

    public NetworkProvider() {
        this.telLongProviderName = null;
        this.telNumProviderName = null;
        this.telProviderState = 0;
    }

    public NetworkProvider(String string, String string2, int n) {
        this.telLongProviderName = string;
        this.telNumProviderName = string2;
        this.telProviderState = n;
    }

    public String getTelLongProviderName() {
        return this.telLongProviderName;
    }

    public String getTelNumProviderName() {
        return this.telNumProviderName;
    }

    public int getTelProviderState() {
        return this.telProviderState;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("NetworkProvider(");
        stringWriter.write(this.telLongProviderName);
        stringWriter.write(",");
        stringWriter.write(this.telNumProviderName);
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.telProviderState));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

