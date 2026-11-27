/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.bluetooth;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.bluetooth.PasskeyStateStruct;

public final class PasskeyStateStructImpl
extends PasskeyStateStruct
implements DSIStreamElement {
    public PasskeyStateStructImpl() {
    }

    public PasskeyStateStructImpl(int n, String string, String string2, String string3) {
        super(n, string, string2, string3);
    }

    public PasskeyStateStructImpl(PasskeyStateStruct passkeyStateStruct) {
        super(passkeyStateStruct.btPasskeyState, passkeyStateStruct.btDeviceAddress, passkeyStateStruct.btDeviceName, passkeyStateStruct.btPasskey);
    }

    public short getComponentType() {
        return 18;
    }

    public short getElementType() {
        return 8;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.btPasskeyState = dataInputStream.readInt();
        try {
            this.btDeviceAddress = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.btDeviceAddress = "Invalid String";
        }
        try {
            this.btDeviceName = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.btDeviceName = "Invalid String";
        }
        try {
            this.btPasskey = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.btPasskey = "Invalid String";
        }
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.btPasskeyState);
        if (null != this.btDeviceAddress) {
            dataOutputStream.writeUTF(this.btDeviceAddress);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.btDeviceName) {
            dataOutputStream.writeUTF(this.btDeviceName);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.btPasskey) {
            dataOutputStream.writeUTF(this.btPasskey);
        } else {
            dataOutputStream.writeUTF("");
        }
        return true;
    }
}

