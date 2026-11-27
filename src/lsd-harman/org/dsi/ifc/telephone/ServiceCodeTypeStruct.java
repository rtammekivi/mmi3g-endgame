/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.telephone;

import java.io.StringWriter;

public class ServiceCodeTypeStruct {
    public int telDialNumberType;
    public String telServiceCode;
    public int telServiceCodeRequestType;

    public ServiceCodeTypeStruct() {
        this.telDialNumberType = 0;
        this.telServiceCode = null;
        this.telServiceCodeRequestType = 0;
    }

    public ServiceCodeTypeStruct(int n, String string, int n2) {
        this.telDialNumberType = n;
        this.telServiceCode = string;
        this.telServiceCodeRequestType = n2;
    }

    public int getTelDialNumberType() {
        return this.telDialNumberType;
    }

    public String getTelServiceCode() {
        return this.telServiceCode;
    }

    public int getTelServiceCodeRequestType() {
        return this.telServiceCodeRequestType;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("ServiceCodeTypeStruct(");
        stringWriter.write(String.valueOf(this.telDialNumberType));
        stringWriter.write(",");
        stringWriter.write(this.telServiceCode);
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.telServiceCodeRequestType));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

