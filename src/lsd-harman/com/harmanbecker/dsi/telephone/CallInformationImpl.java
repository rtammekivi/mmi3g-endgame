/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.telephone;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.telephone.CallInformation;

public final class CallInformationImpl
extends CallInformation
implements DSIStreamElement {
    public CallInformationImpl() {
    }

    public CallInformationImpl(short s, int n, int n2, String string, String string2, short s2, int n3) {
        super(s, n, n2, string, string2, s2, n3);
    }

    public CallInformationImpl(CallInformation callInformation) {
        super(callInformation.telCallID, callInformation.telCallState, callInformation.telMpty, callInformation.telRemName, callInformation.telRemNumber, callInformation.telNumType, callInformation.telCallType);
    }

    public short getComponentType() {
        return 10;
    }

    public short getElementType() {
        return 9;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.telCallID = dataInputStream.readShort();
        this.telCallState = dataInputStream.readInt();
        this.telMpty = dataInputStream.readInt();
        try {
            this.telRemName = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.telRemName = "Invalid String";
        }
        try {
            this.telRemNumber = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.telRemNumber = "Invalid String";
        }
        this.telNumType = dataInputStream.readShort();
        this.telCallType = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeShort(this.telCallID);
        dataOutputStream.writeInt(this.telCallState);
        dataOutputStream.writeInt(this.telMpty);
        if (null != this.telRemName) {
            dataOutputStream.writeUTF(this.telRemName);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.telRemNumber) {
            dataOutputStream.writeUTF(this.telRemNumber);
        } else {
            dataOutputStream.writeUTF("");
        }
        dataOutputStream.writeShort(this.telNumType);
        dataOutputStream.writeInt(this.telCallType);
        return true;
    }
}

