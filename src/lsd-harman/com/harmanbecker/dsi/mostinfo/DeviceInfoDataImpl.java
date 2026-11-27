/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.mostinfo;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.mostinfo.DeviceInfoData;

public final class DeviceInfoDataImpl
extends DeviceInfoData
implements DSIStreamElement {
    public DeviceInfoDataImpl() {
    }

    public DeviceInfoDataImpl(int n, short s, short s2) {
        super(n, s, s2);
    }

    public DeviceInfoDataImpl(DeviceInfoData deviceInfoData) {
        super(deviceInfoData.sourceAddress, deviceInfoData.instID, deviceInfoData.deviceInfoID);
    }

    public short getComponentType() {
        return 58;
    }

    public short getElementType() {
        return 1;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.sourceAddress = dataInputStream.readInt();
        this.instID = dataInputStream.readShort();
        this.deviceInfoID = dataInputStream.readShort();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.sourceAddress);
        dataOutputStream.writeShort(this.instID);
        dataOutputStream.writeShort(this.deviceInfoID);
        return true;
    }
}

