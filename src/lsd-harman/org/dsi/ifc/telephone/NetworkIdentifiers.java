/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.telephone;

import java.io.StringWriter;

public class NetworkIdentifiers {
    public String iMSI;
    public String sIMID;
    public String nAD_IMEI;
    public String mE_IMEI;
    public String mE_BDADDR;
    public int telNetIdAvail_IMSI;
    public int telNetIdAvail_SIMID;
    public int telNetIdAvail_NAD_IMEI;
    public int telNetIdAvail_ME_IMEI;
    public int telNetIdAvail_ME_BDADDR;

    public NetworkIdentifiers() {
        this.iMSI = null;
        this.sIMID = null;
        this.nAD_IMEI = null;
        this.mE_IMEI = null;
        this.mE_BDADDR = null;
        this.telNetIdAvail_IMSI = 0;
        this.telNetIdAvail_SIMID = 0;
        this.telNetIdAvail_NAD_IMEI = 0;
        this.telNetIdAvail_ME_IMEI = 0;
        this.telNetIdAvail_ME_BDADDR = 0;
    }

    public NetworkIdentifiers(String string, String string2, String string3, String string4, String string5, int n, int n2, int n3, int n4, int n5) {
        this.iMSI = string;
        this.sIMID = string2;
        this.nAD_IMEI = string3;
        this.mE_IMEI = string4;
        this.mE_BDADDR = string5;
        this.telNetIdAvail_IMSI = n;
        this.telNetIdAvail_SIMID = n2;
        this.telNetIdAvail_NAD_IMEI = n3;
        this.telNetIdAvail_ME_IMEI = n4;
        this.telNetIdAvail_ME_BDADDR = n5;
    }

    public String getIMSI() {
        return this.iMSI;
    }

    public String getSIMID() {
        return this.sIMID;
    }

    public String getNAD_IMEI() {
        return this.nAD_IMEI;
    }

    public String getME_IMEI() {
        return this.mE_IMEI;
    }

    public String getME_BDADDR() {
        return this.mE_BDADDR;
    }

    public int getTelNetIdAvail_IMSI() {
        return this.telNetIdAvail_IMSI;
    }

    public int getTelNetIdAvail_SIMID() {
        return this.telNetIdAvail_SIMID;
    }

    public int getTelNetIdAvail_NAD_IMEI() {
        return this.telNetIdAvail_NAD_IMEI;
    }

    public int getTelNetIdAvail_ME_IMEI() {
        return this.telNetIdAvail_ME_IMEI;
    }

    public int getTelNetIdAvail_ME_BDADDR() {
        return this.telNetIdAvail_ME_BDADDR;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("NetworkIdentifiers(");
        stringWriter.write(this.iMSI);
        stringWriter.write(",");
        stringWriter.write(this.sIMID);
        stringWriter.write(",");
        stringWriter.write(this.nAD_IMEI);
        stringWriter.write(",");
        stringWriter.write(this.mE_IMEI);
        stringWriter.write(",");
        stringWriter.write(this.mE_BDADDR);
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.telNetIdAvail_IMSI));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.telNetIdAvail_SIMID));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.telNetIdAvail_NAD_IMEI));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.telNetIdAvail_ME_IMEI));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.telNetIdAvail_ME_BDADDR));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

