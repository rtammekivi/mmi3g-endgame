/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.swdlprogress;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.swdlprogress.DeviceOverviewProgress;

public final class DeviceOverviewProgressImpl
extends DeviceOverviewProgress
implements DSIStreamElement {
    public DeviceOverviewProgressImpl() {
    }

    public DeviceOverviewProgressImpl(String string, byte by) {
        super(string, by);
    }

    public DeviceOverviewProgressImpl(DeviceOverviewProgress deviceOverviewProgress) {
        super(deviceOverviewProgress.fileName, deviceOverviewProgress.progress);
    }

    public short getComponentType() {
        return 48;
    }

    public short getElementType() {
        return 4;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        try {
            this.fileName = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.fileName = "Invalid String";
        }
        this.progress = dataInputStream.readByte();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        if (null != this.fileName) {
            dataOutputStream.writeUTF(this.fileName);
        } else {
            dataOutputStream.writeUTF("");
        }
        dataOutputStream.writeByte(this.progress);
        return true;
    }
}

