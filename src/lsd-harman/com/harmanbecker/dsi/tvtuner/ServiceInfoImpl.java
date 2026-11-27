/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.tvtuner;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.tvtuner.ServiceInfo;

public final class ServiceInfoImpl
extends ServiceInfo
implements DSIStreamElement {
    public ServiceInfoImpl() {
    }

    public ServiceInfoImpl(String string, long l, int n, int n2) {
        super(string, l, n, n2);
    }

    public ServiceInfoImpl(ServiceInfo serviceInfo) {
        super(serviceInfo.name, serviceInfo.id, serviceInfo.tvtype, serviceInfo.normArea);
    }

    public short getComponentType() {
        return 35;
    }

    public short getElementType() {
        return 4;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        try {
            this.name = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.name = "Invalid String";
        }
        this.id = dataInputStream.readLong();
        this.tvtype = dataInputStream.readInt();
        this.normArea = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        if (null != this.name) {
            dataOutputStream.writeUTF(this.name);
        } else {
            dataOutputStream.writeUTF("");
        }
        dataOutputStream.writeLong(this.id);
        dataOutputStream.writeInt(this.tvtype);
        dataOutputStream.writeInt(this.normArea);
        return true;
    }
}

