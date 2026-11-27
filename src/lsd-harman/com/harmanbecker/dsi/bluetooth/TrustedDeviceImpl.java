/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.bluetooth;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.bluetooth.TrustedDevice;

public final class TrustedDeviceImpl
extends TrustedDevice
implements DSIStreamElement {
    public TrustedDeviceImpl() {
    }

    public TrustedDeviceImpl(String string, String string2, String string3, int n, int n2, int n3) {
        super(string, string2, string3, n, n2, n3);
    }

    public TrustedDeviceImpl(TrustedDevice trustedDevice) {
        super(trustedDevice.deviceName, trustedDevice.deviceAddress, trustedDevice.deviceClass, trustedDevice.deviceSecurity, trustedDevice.deviceConnection, trustedDevice.linkMode);
    }

    public short getComponentType() {
        return 18;
    }

    public short getElementType() {
        return 7;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        try {
            this.deviceName = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.deviceName = "Invalid String";
        }
        try {
            this.deviceAddress = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.deviceAddress = "Invalid String";
        }
        try {
            this.deviceClass = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.deviceClass = "Invalid String";
        }
        this.deviceSecurity = dataInputStream.readInt();
        this.deviceConnection = dataInputStream.readInt();
        this.linkMode = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        if (null != this.deviceName) {
            dataOutputStream.writeUTF(this.deviceName);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.deviceAddress) {
            dataOutputStream.writeUTF(this.deviceAddress);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.deviceClass) {
            dataOutputStream.writeUTF(this.deviceClass);
        } else {
            dataOutputStream.writeUTF("");
        }
        dataOutputStream.writeInt(this.deviceSecurity);
        dataOutputStream.writeInt(this.deviceConnection);
        dataOutputStream.writeInt(this.linkMode);
        return true;
    }
}

