/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.sdarstuner;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.sdarstuner.ServiceStatus2;

public final class ServiceStatus2Impl
extends ServiceStatus2
implements DSIStreamElement {
    public ServiceStatus2Impl() {
    }

    public ServiceStatus2Impl(int n, int n2, int n3, short s, int n4, int n5, int n6) {
        super(n, n2, n3, s, n4, n5, n6);
    }

    public ServiceStatus2Impl(ServiceStatus2 serviceStatus2) {
        super(serviceStatus2.AudioStatus, serviceStatus2.AntennaStatus, serviceStatus2.ListUpdateStatus, serviceStatus2.ListUpdatePercentage, serviceStatus2.Subsription, serviceStatus2.DataUpdateStatus, serviceStatus2.DataSubsription);
    }

    public short getComponentType() {
        return 44;
    }

    public short getElementType() {
        return 7;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.AudioStatus = dataInputStream.readInt();
        this.AntennaStatus = dataInputStream.readInt();
        this.ListUpdateStatus = dataInputStream.readInt();
        this.ListUpdatePercentage = dataInputStream.readShort();
        this.Subsription = dataInputStream.readInt();
        this.DataUpdateStatus = dataInputStream.readInt();
        this.DataSubsription = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.AudioStatus);
        dataOutputStream.writeInt(this.AntennaStatus);
        dataOutputStream.writeInt(this.ListUpdateStatus);
        dataOutputStream.writeShort(this.ListUpdatePercentage);
        dataOutputStream.writeInt(this.Subsription);
        dataOutputStream.writeInt(this.DataUpdateStatus);
        dataOutputStream.writeInt(this.DataSubsription);
        return true;
    }
}

