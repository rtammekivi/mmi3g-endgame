/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.sms;

import java.io.StringWriter;

public class SMStorage {
    public int location;
    public int numStoredSM;
    public int maxNumSM;

    public SMStorage() {
        this.location = 0;
        this.numStoredSM = 0;
        this.maxNumSM = 0;
    }

    public SMStorage(int n, int n2, int n3) {
        this.location = n;
        this.numStoredSM = n2;
        this.maxNumSM = n3;
    }

    public int getLocation() {
        return this.location;
    }

    public int getNumStoredSM() {
        return this.numStoredSM;
    }

    public int getMaxNumSM() {
        return this.maxNumSM;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("SMStorage(");
        stringWriter.write(String.valueOf(this.location));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.numStoredSM));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.maxNumSM));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

