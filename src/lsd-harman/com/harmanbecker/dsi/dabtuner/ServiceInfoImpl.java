/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.dabtuner;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.dabtuner.ServiceInfo;

public final class ServiceInfoImpl
extends ServiceInfo
implements DSIStreamElement {
    public ServiceInfoImpl() {
    }

    public ServiceInfoImpl(int n, short s, long l, int n2, String string, String string2, byte[] byArray) {
        super(n, s, l, n2, string, string2, byArray);
    }

    public ServiceInfoImpl(ServiceInfo serviceInfo) {
        super(serviceInfo.EnsID, serviceInfo.EnsECC, serviceInfo.SID, serviceInfo.AbbreviationMatrix, serviceInfo.ShortName, serviceInfo.FullName, serviceInfo.PTYCodes);
    }

    public short getComponentType() {
        return 43;
    }

    public short getElementType() {
        return 2;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.EnsID = dataInputStream.readInt();
        this.EnsECC = dataInputStream.readShort();
        this.SID = dataInputStream.readLong();
        this.AbbreviationMatrix = dataInputStream.readInt();
        try {
            this.ShortName = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.ShortName = "Invalid String";
        }
        try {
            this.FullName = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.FullName = "Invalid String";
        }
        int n = dataInputStream.readInt();
        this.PTYCodes = new byte[n];
        if (0 < n) {
            for (int i = 0; i < n; ++i) {
                this.PTYCodes[i] = dataInputStream.readByte();
            }
        }
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.EnsID);
        dataOutputStream.writeShort(this.EnsECC);
        dataOutputStream.writeLong(this.SID);
        dataOutputStream.writeInt(this.AbbreviationMatrix);
        if (null != this.ShortName) {
            dataOutputStream.writeUTF(this.ShortName);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.FullName) {
            dataOutputStream.writeUTF(this.FullName);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.PTYCodes) {
            dataOutputStream.writeInt(this.PTYCodes.length);
            for (int i = 0; i < this.PTYCodes.length; ++i) {
                dataOutputStream.writeByte(this.PTYCodes[i]);
            }
        } else {
            dataOutputStream.writeInt(0);
        }
        return true;
    }
}

