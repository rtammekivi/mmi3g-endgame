/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.telephone;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.telephone.ActivationStateStruct;

public final class ActivationStateStructImpl
extends ActivationStateStruct
implements DSIStreamElement {
    public ActivationStateStructImpl() {
    }

    public ActivationStateStructImpl(int n, int n2, short s, String string) {
        super(n, n2, s, string);
    }

    public ActivationStateStructImpl(ActivationStateStruct activationStateStruct) {
        super(activationStateStruct.telActivationState, activationStateStruct.telMode, activationStateStruct.telFeat, activationStateStruct.telHFPVersion);
    }

    public short getComponentType() {
        return 10;
    }

    public short getElementType() {
        return 1;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.telActivationState = dataInputStream.readInt();
        this.telMode = dataInputStream.readInt();
        this.telFeat = dataInputStream.readShort();
        try {
            this.telHFPVersion = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.telHFPVersion = "Invalid String";
        }
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.telActivationState);
        dataOutputStream.writeInt(this.telMode);
        dataOutputStream.writeShort(this.telFeat);
        if (null != this.telHFPVersion) {
            dataOutputStream.writeUTF(this.telHFPVersion);
        } else {
            dataOutputStream.writeUTF("");
        }
        return true;
    }
}

