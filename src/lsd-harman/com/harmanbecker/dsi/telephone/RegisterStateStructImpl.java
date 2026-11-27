/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.telephone;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.telephone.RegisterStateStruct;

public final class RegisterStateStructImpl
extends RegisterStateStruct
implements DSIStreamElement {
    public RegisterStateStructImpl() {
    }

    public RegisterStateStructImpl(int n, String string, String string2, int n2) {
        super(n, string, string2, n2);
    }

    public RegisterStateStructImpl(RegisterStateStruct registerStateStruct) {
        super(registerStateStruct.telRegisterState, registerStateStruct.telLongProviderName, registerStateStruct.telNumProviderName, registerStateStruct.telRegMode);
    }

    public short getComponentType() {
        return 10;
    }

    public short getElementType() {
        return 25;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.telRegisterState = dataInputStream.readInt();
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
        dataOutputStream.writeInt(this.telRegisterState);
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

