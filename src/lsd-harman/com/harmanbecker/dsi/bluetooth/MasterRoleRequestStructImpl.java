/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.bluetooth;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.bluetooth.MasterRoleRequestStruct;

public final class MasterRoleRequestStructImpl
extends MasterRoleRequestStruct
implements DSIStreamElement {
    public MasterRoleRequestStructImpl() {
    }

    public MasterRoleRequestStructImpl(String string, String string2, boolean bl) {
        super(string, string2, bl);
    }

    public MasterRoleRequestStructImpl(MasterRoleRequestStruct masterRoleRequestStruct) {
        super(masterRoleRequestStruct.DeviceAddress, masterRoleRequestStruct.DeviceName, masterRoleRequestStruct.Requested);
    }

    public short getComponentType() {
        return 18;
    }

    public short getElementType() {
        return 12;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        try {
            this.DeviceAddress = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.DeviceAddress = "Invalid String";
        }
        try {
            this.DeviceName = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.DeviceName = "Invalid String";
        }
        this.Requested = dataInputStream.readBoolean();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        if (null != this.DeviceAddress) {
            dataOutputStream.writeUTF(this.DeviceAddress);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.DeviceName) {
            dataOutputStream.writeUTF(this.DeviceName);
        } else {
            dataOutputStream.writeUTF("");
        }
        dataOutputStream.writeBoolean(this.Requested);
        return true;
    }
}

