/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.tvtuner;

import java.io.StringWriter;
import org.dsi.ifc.tvtuner.EWSTime;

public class EWSInfo {
    public long id;
    public EWSTime warningTime;
    public int warningType;
    public int affectedArea;
    public short[] areaCodeList;

    public EWSInfo() {
        this.id = 0L;
        this.warningTime = null;
        this.warningType = 0;
        this.affectedArea = 0;
        this.areaCodeList = null;
    }

    public EWSInfo(long l, EWSTime eWSTime, int n, int n2, short[] sArray) {
        this.id = l;
        this.warningTime = eWSTime;
        this.warningType = n;
        this.affectedArea = n2;
        this.areaCodeList = sArray;
    }

    public long getId() {
        return this.id;
    }

    public EWSTime getWarningTime() {
        return this.warningTime;
    }

    public int getWarningType() {
        return this.warningType;
    }

    public int getAffectedArea() {
        return this.affectedArea;
    }

    public short[] getAreaCodeList() {
        return this.areaCodeList;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("EWSInfo(");
        stringWriter.write(String.valueOf(this.id));
        stringWriter.write(",");
        stringWriter.write(null != this.warningTime ? this.warningTime.toString() : "<null>");
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.warningType));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.affectedArea));
        stringWriter.write(",");
        if (null == this.areaCodeList) {
            stringWriter.write("<null>");
        } else {
            for (int i = 0; i < this.areaCodeList.length; ++i) {
                stringWriter.write(String.valueOf(this.areaCodeList[i]));
            }
        }
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

