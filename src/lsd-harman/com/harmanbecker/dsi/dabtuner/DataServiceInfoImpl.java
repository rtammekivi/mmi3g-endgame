/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.dabtuner;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.dabtuner.DataServiceInfo;

public final class DataServiceInfoImpl
extends DataServiceInfo
implements DSIStreamElement {
    public DataServiceInfoImpl() {
    }

    public DataServiceInfoImpl(int n, short s, long l, int n2, int n3, int n4, String string, String string2, int n5, String string3, String string4, String string5) {
        super(n, s, l, n2, n3, n4, string, string2, n5, string3, string4, string5);
    }

    public DataServiceInfoImpl(DataServiceInfo dataServiceInfo) {
        super(dataServiceInfo.EnsID, dataServiceInfo.EnsECC, dataServiceInfo.SID, dataServiceInfo.SCIDI, dataServiceInfo.Type, dataServiceInfo.ServiceAbbreviationMatrix, dataServiceInfo.ServiceShortName, dataServiceInfo.ServiceFullName, dataServiceInfo.ComponentAbbreviationMatrix, dataServiceInfo.ComponentShortName, dataServiceInfo.ComponentFullName, dataServiceInfo.URL);
    }

    public short getComponentType() {
        return 43;
    }

    public short getElementType() {
        return 4;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.EnsID = dataInputStream.readInt();
        this.EnsECC = dataInputStream.readShort();
        this.SID = dataInputStream.readLong();
        this.SCIDI = dataInputStream.readInt();
        this.Type = dataInputStream.readInt();
        this.ServiceAbbreviationMatrix = dataInputStream.readInt();
        try {
            this.ServiceShortName = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.ServiceShortName = "Invalid String";
        }
        try {
            this.ServiceFullName = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.ServiceFullName = "Invalid String";
        }
        this.ComponentAbbreviationMatrix = dataInputStream.readInt();
        try {
            this.ComponentShortName = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.ComponentShortName = "Invalid String";
        }
        try {
            this.ComponentFullName = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.ComponentFullName = "Invalid String";
        }
        try {
            this.URL = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.URL = "Invalid String";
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
        dataOutputStream.writeInt(this.SCIDI);
        dataOutputStream.writeInt(this.Type);
        dataOutputStream.writeInt(this.ServiceAbbreviationMatrix);
        if (null != this.ServiceShortName) {
            dataOutputStream.writeUTF(this.ServiceShortName);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.ServiceFullName) {
            dataOutputStream.writeUTF(this.ServiceFullName);
        } else {
            dataOutputStream.writeUTF("");
        }
        dataOutputStream.writeInt(this.ComponentAbbreviationMatrix);
        if (null != this.ComponentShortName) {
            dataOutputStream.writeUTF(this.ComponentShortName);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.ComponentFullName) {
            dataOutputStream.writeUTF(this.ComponentFullName);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.URL) {
            dataOutputStream.writeUTF(this.URL);
        } else {
            dataOutputStream.writeUTF("");
        }
        return true;
    }
}

