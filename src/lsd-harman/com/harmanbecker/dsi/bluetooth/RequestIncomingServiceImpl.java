/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.bluetooth;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.bluetooth.RequestIncomingService;

public final class RequestIncomingServiceImpl
extends RequestIncomingService
implements DSIStreamElement {
    public RequestIncomingServiceImpl() {
    }

    public RequestIncomingServiceImpl(String string, String string2, int n) {
        super(string, string2, n);
    }

    public RequestIncomingServiceImpl(RequestIncomingService requestIncomingService) {
        super(requestIncomingService.btDeviceName, requestIncomingService.btDeviceAddress, requestIncomingService.btServiceType);
    }

    public short getComponentType() {
        return 18;
    }

    public short getElementType() {
        return 10;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        try {
            this.btDeviceName = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.btDeviceName = "Invalid String";
        }
        try {
            this.btDeviceAddress = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.btDeviceAddress = "Invalid String";
        }
        this.btServiceType = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        if (null != this.btDeviceName) {
            dataOutputStream.writeUTF(this.btDeviceName);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.btDeviceAddress) {
            dataOutputStream.writeUTF(this.btDeviceAddress);
        } else {
            dataOutputStream.writeUTF("");
        }
        dataOutputStream.writeInt(this.btServiceType);
        return true;
    }
}

