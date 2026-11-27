/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.sdarstuner;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.sdarstuner.ServiceStatus3;

public final class ServiceStatus3Impl
extends ServiceStatus3
implements DSIStreamElement {
    public ServiceStatus3Impl() {
    }

    public ServiceStatus3Impl(int n, int n2, int n3, short s, int n4, int n5, int n6, int n7) {
        super(n, n2, n3, s, n4, n5, n6, n7);
    }

    public ServiceStatus3Impl(ServiceStatus3 serviceStatus3) {
        super(serviceStatus3.AudioStatus, serviceStatus3.AntennaStatus, serviceStatus3.ListUpdateStatus, serviceStatus3.ListUpdatePercentage, serviceStatus3.Subsription, serviceStatus3.DataUpdateStatus, serviceStatus3.DataSubsription, serviceStatus3.SubscriptionUpdateStatus);
    }

    public short getComponentType() {
        return 44;
    }

    public short getElementType() {
        return 8;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.AudioStatus = dataInputStream.readInt();
        this.AntennaStatus = dataInputStream.readInt();
        this.ListUpdateStatus = dataInputStream.readInt();
        this.ListUpdatePercentage = dataInputStream.readShort();
        this.Subsription = dataInputStream.readInt();
        this.DataUpdateStatus = dataInputStream.readInt();
        this.DataSubsription = dataInputStream.readInt();
        this.SubscriptionUpdateStatus = dataInputStream.readInt();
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
        dataOutputStream.writeInt(this.SubscriptionUpdateStatus);
        return true;
    }
}

