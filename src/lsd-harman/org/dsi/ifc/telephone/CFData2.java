/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.telephone;

import java.io.StringWriter;

public class CFData2 {
    public int telCFStatus;
    public int telCFCondition;
    public String telCFNumber;
    public short telClass;
    public short telNumType;
    public short telCFTime;

    public CFData2() {
        this.telCFStatus = 0;
        this.telCFCondition = 0;
        this.telCFNumber = null;
        this.telClass = 0;
        this.telNumType = 0;
        this.telCFTime = 0;
    }

    public CFData2(int n, int n2, String string, short s, short s2, short s3) {
        this.telCFStatus = n;
        this.telCFCondition = n2;
        this.telCFNumber = string;
        this.telClass = s;
        this.telNumType = s2;
        this.telCFTime = s3;
    }

    public int getTelCFStatus() {
        return this.telCFStatus;
    }

    public int getTelCFCondition() {
        return this.telCFCondition;
    }

    public String getTelCFNumber() {
        return this.telCFNumber;
    }

    public short getTelClass() {
        return this.telClass;
    }

    public short getTelNumType() {
        return this.telNumType;
    }

    public short getTelCFTime() {
        return this.telCFTime;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("CFData2(");
        stringWriter.write(String.valueOf(this.telCFStatus));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.telCFCondition));
        stringWriter.write(",");
        stringWriter.write(this.telCFNumber);
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.telClass));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.telNumType));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.telCFTime));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

