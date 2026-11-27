/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.bluetooth;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.bluetooth.ServiceRequestStateStruct;

public final class ServiceRequestStateStructImpl
extends ServiceRequestStateStruct
implements DSIStreamElement {
    public ServiceRequestStateStructImpl() {
    }

    public ServiceRequestStateStructImpl(int n, String string, String string2) {
        super(n, string, string2);
    }

    public ServiceRequestStateStructImpl(ServiceRequestStateStruct serviceRequestStateStruct) {
        super(serviceRequestStateStruct.btServiceRequestState, serviceRequestStateStruct.beDeviceAddress, serviceRequestStateStruct.btDeviceName);
    }

    public short getComponentType() {
        return 18;
    }

    public short getElementType() {
        return 9;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.btServiceRequestState = dataInputStream.readInt();
        try {
            this.beDeviceAddress = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.beDeviceAddress = "Invalid String";
        }
        try {
            this.btDeviceName = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.btDeviceName = "Invalid String";
        }
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.btServiceRequestState);
        if (null != this.beDeviceAddress) {
            dataOutputStream.writeUTF(this.beDeviceAddress);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.btDeviceName) {
            dataOutputStream.writeUTF(this.btDeviceName);
        } else {
            dataOutputStream.writeUTF("");
        }
        return true;
    }
}

