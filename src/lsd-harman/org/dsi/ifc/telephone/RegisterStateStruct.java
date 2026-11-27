/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.telephone;

import java.io.StringWriter;

public class RegisterStateStruct {
    public int telRegisterState;
    public String telLongProviderName;
    public String telNumProviderName;
    public int telRegMode;

    public RegisterStateStruct() {
        this.telRegisterState = 0;
        this.telLongProviderName = null;
        this.telNumProviderName = null;
        this.telRegMode = 0;
    }

    public RegisterStateStruct(int n, String string, String string2, int n2) {
        this.telRegisterState = n;
        this.telLongProviderName = string;
        this.telNumProviderName = string2;
        this.telRegMode = n2;
    }

    public int getTelRegisterState() {
        return this.telRegisterState;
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
        stringWriter.write("RegisterStateStruct(");
        stringWriter.write(String.valueOf(this.telRegisterState));
        stringWriter.write(",");
        stringWriter.write(this.telLongProviderName);
        stringWriter.write(",");
        stringWriter.write(this.telNumProviderName);
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.telRegMode));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

