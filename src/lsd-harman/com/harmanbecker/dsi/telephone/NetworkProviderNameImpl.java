/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.telephone;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.telephone.NetworkProviderName;

public final class NetworkProviderNameImpl
extends NetworkProviderName
implements DSIStreamElement {
    public NetworkProviderNameImpl() {
    }

    public NetworkProviderNameImpl(String string, String string2, int n) {
        super(string, string2, n);
    }

    public NetworkProviderNameImpl(NetworkProviderName networkProviderName) {
        super(networkProviderName.telLongProviderName, networkProviderName.telNumProviderName, networkProviderName.telRegMode);
    }

    public short getComponentType() {
        return 10;
    }

    public short getElementType() {
        return 4;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        try {
            this.telLongProviderName = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.telLongProviderName = "Invalid String";
        }
        try {
            this.telNumProviderName = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.telNumProviderName = "Invalid String";
        }
        this.telRegMode = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        if (null != this.telLongProviderName) {
            dataOutputStream.writeUTF(this.telLongProviderName);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.telNumProviderName) {
            dataOutputStream.writeUTF(this.telNumProviderName);
        } else {
            dataOutputStream.writeUTF("");
        }
        dataOutputStream.writeInt(this.telRegMode);
        return true;
    }
}

