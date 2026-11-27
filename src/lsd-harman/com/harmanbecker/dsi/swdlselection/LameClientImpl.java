/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.swdlselection;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.swdlselection.LameClient;

public final class LameClientImpl
extends LameClient
implements DSIStreamElement {
    public LameClientImpl() {
    }

    public LameClientImpl(String string, int n) {
        super(string, n);
    }

    public LameClientImpl(LameClient lameClient) {
        super(lameClient.deviceId, lameClient.mostId);
    }

    public short getComponentType() {
        return 49;
    }

    public short getElementType() {
        return 1;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        try {
            this.deviceId = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.deviceId = "Invalid String";
        }
        this.mostId = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        if (null != this.deviceId) {
            dataOutputStream.writeUTF(this.deviceId);
        } else {
            dataOutputStream.writeUTF("");
        }
        dataOutputStream.writeInt(this.mostId);
        return true;
    }
}

