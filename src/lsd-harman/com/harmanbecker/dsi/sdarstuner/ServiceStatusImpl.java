/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.sdarstuner;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.sdarstuner.ServiceStatus;

public final class ServiceStatusImpl
extends ServiceStatus
implements DSIStreamElement {
    public ServiceStatusImpl() {
    }

    public ServiceStatusImpl(int n, int n2, int n3, short s, int n4) {
        super(n, n2, n3, s, n4);
    }

    public ServiceStatusImpl(ServiceStatus serviceStatus) {
        super(serviceStatus.AudioStatus, serviceStatus.SignalStatus, serviceStatus.ListUpdateStatus, serviceStatus.ListUpdatePercentage, serviceStatus.Subsription);
    }

    public short getComponentType() {
        return 44;
    }

    public short getElementType() {
        return 6;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.AudioStatus = dataInputStream.readInt();
        this.SignalStatus = dataInputStream.readInt();
        this.ListUpdateStatus = dataInputStream.readInt();
        this.ListUpdatePercentage = dataInputStream.readShort();
        this.Subsription = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.AudioStatus);
        dataOutputStream.writeInt(this.SignalStatus);
        dataOutputStream.writeInt(this.ListUpdateStatus);
        dataOutputStream.writeShort(this.ListUpdatePercentage);
        dataOutputStream.writeInt(this.Subsription);
        return true;
    }
}

