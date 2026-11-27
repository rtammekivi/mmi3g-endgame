/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.mediarecorder;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.mediarecorder.DeviceInfo;

public final class DeviceInfoImpl
extends DeviceInfo
implements DSIStreamElement {
    public DeviceInfoImpl() {
    }

    public DeviceInfoImpl(long l, int n, int n2, int n3, int n4) {
        super(l, n, n2, n3, n4);
    }

    public DeviceInfoImpl(DeviceInfo deviceInfo) {
        super(deviceInfo.deviceID, deviceInfo.deviceType, deviceInfo.resources, deviceInfo.numSlots, deviceInfo.flags);
    }

    public short getComponentType() {
        return 28;
    }

    public short getElementType() {
        return 5;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.deviceID = dataInputStream.readLong();
        this.deviceType = dataInputStream.readInt();
        this.resources = dataInputStream.readInt();
        this.numSlots = dataInputStream.readInt();
        this.flags = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeLong(this.deviceID);
        dataOutputStream.writeInt(this.deviceType);
        dataOutputStream.writeInt(this.resources);
        dataOutputStream.writeInt(this.numSlots);
        dataOutputStream.writeInt(this.flags);
        return true;
    }
}

