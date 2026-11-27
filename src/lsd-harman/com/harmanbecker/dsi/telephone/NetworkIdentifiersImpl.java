/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.telephone;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.telephone.NetworkIdentifiers;

public final class NetworkIdentifiersImpl
extends NetworkIdentifiers
implements DSIStreamElement {
    public NetworkIdentifiersImpl() {
    }

    public NetworkIdentifiersImpl(String string, String string2, String string3, String string4, String string5, int n, int n2, int n3, int n4, int n5) {
        super(string, string2, string3, string4, string5, n, n2, n3, n4, n5);
    }

    public NetworkIdentifiersImpl(NetworkIdentifiers networkIdentifiers) {
        super(networkIdentifiers.iMSI, networkIdentifiers.sIMID, networkIdentifiers.nAD_IMEI, networkIdentifiers.mE_IMEI, networkIdentifiers.mE_BDADDR, networkIdentifiers.telNetIdAvail_IMSI, networkIdentifiers.telNetIdAvail_SIMID, networkIdentifiers.telNetIdAvail_NAD_IMEI, networkIdentifiers.telNetIdAvail_ME_IMEI, networkIdentifiers.telNetIdAvail_ME_BDADDR);
    }

    public short getComponentType() {
        return 10;
    }

    public short getElementType() {
        return 5;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        try {
            this.iMSI = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.iMSI = "Invalid String";
        }
        try {
            this.sIMID = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.sIMID = "Invalid String";
        }
        try {
            this.nAD_IMEI = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.nAD_IMEI = "Invalid String";
        }
        try {
            this.mE_IMEI = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.mE_IMEI = "Invalid String";
        }
        try {
            this.mE_BDADDR = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.mE_BDADDR = "Invalid String";
        }
        this.telNetIdAvail_IMSI = dataInputStream.readInt();
        this.telNetIdAvail_SIMID = dataInputStream.readInt();
        this.telNetIdAvail_NAD_IMEI = dataInputStream.readInt();
        this.telNetIdAvail_ME_IMEI = dataInputStream.readInt();
        this.telNetIdAvail_ME_BDADDR = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        if (null != this.iMSI) {
            dataOutputStream.writeUTF(this.iMSI);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.sIMID) {
            dataOutputStream.writeUTF(this.sIMID);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.nAD_IMEI) {
            dataOutputStream.writeUTF(this.nAD_IMEI);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.mE_IMEI) {
            dataOutputStream.writeUTF(this.mE_IMEI);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.mE_BDADDR) {
            dataOutputStream.writeUTF(this.mE_BDADDR);
        } else {
            dataOutputStream.writeUTF("");
        }
        dataOutputStream.writeInt(this.telNetIdAvail_IMSI);
        dataOutputStream.writeInt(this.telNetIdAvail_SIMID);
        dataOutputStream.writeInt(this.telNetIdAvail_NAD_IMEI);
        dataOutputStream.writeInt(this.telNetIdAvail_ME_IMEI);
        dataOutputStream.writeInt(this.telNetIdAvail_ME_BDADDR);
        return true;
    }
}

