/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carservice;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.carservice.SServiceInformation;

public final class SServiceInformationImpl
extends SServiceInformation
implements DSIStreamElement {
    public SServiceInformationImpl() {
    }

    public SServiceInformationImpl(int n, boolean bl, int n2, int n3, int n4) {
        super(n, bl, n2, n3, n4);
    }

    public SServiceInformationImpl(SServiceInformation sServiceInformation) {
        super(sServiceInformation.statusServiceDistance, sServiceInformation.distanceUnit, sServiceInformation.serviceDistance, sServiceInformation.statusServiceTime, sServiceInformation.serviceTime);
    }

    public short getComponentType() {
        return 50;
    }

    public short getElementType() {
        return 2;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.statusServiceDistance = dataInputStream.readInt();
        this.distanceUnit = dataInputStream.readBoolean();
        this.serviceDistance = dataInputStream.readInt();
        this.statusServiceTime = dataInputStream.readInt();
        this.serviceTime = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.statusServiceDistance);
        dataOutputStream.writeBoolean(this.distanceUnit);
        dataOutputStream.writeInt(this.serviceDistance);
        dataOutputStream.writeInt(this.statusServiceTime);
        dataOutputStream.writeInt(this.serviceTime);
        return true;
    }
}

