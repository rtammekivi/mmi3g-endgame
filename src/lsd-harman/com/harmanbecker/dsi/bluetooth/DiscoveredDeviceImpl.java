/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.bluetooth;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.bluetooth.DiscoveredDevice;

public final class DiscoveredDeviceImpl
extends DiscoveredDevice
implements DSIStreamElement {
    public DiscoveredDeviceImpl() {
    }

    public DiscoveredDeviceImpl(String string, String string2, String string3, int[] nArray) {
        super(string, string2, string3, nArray);
    }

    public DiscoveredDeviceImpl(DiscoveredDevice discoveredDevice) {
        super(discoveredDevice.deviceName, discoveredDevice.deviceAddress, discoveredDevice.deviceClass, discoveredDevice.ServiceList);
    }

    public short getComponentType() {
        return 18;
    }

    public short getElementType() {
        return 3;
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
        int n = dataInputStream.readInt();
        this.ServiceList = new int[n];
        if (0 < n) {
            for (int i = 0; i < n; ++i) {
                this.ServiceList[i] = dataInputStream.readInt();
            }
        }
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
        if (null != this.ServiceList) {
            dataOutputStream.writeInt(this.ServiceList.length);
            for (int i = 0; i < this.ServiceList.length; ++i) {
                dataOutputStream.writeInt(this.ServiceList[i]);
            }
        } else {
            dataOutputStream.writeInt(0);
        }
        return true;
    }
}

