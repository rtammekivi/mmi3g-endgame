/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carkombi;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.carkombi.SServiceInformation;

public final class SServiceInformationImpl
extends SServiceInformation
implements DSIStreamElement {
    public SServiceInformationImpl() {
    }

    public SServiceInformationImpl(int n, int n2, long l, int n3, long l2) {
        super(n, n2, l, n3, l2);
    }

    public SServiceInformationImpl(SServiceInformation sServiceInformation) {
        super(sServiceInformation.statusServiceDistance, sServiceInformation.distanceUnit, sServiceInformation.serviceDistance, sServiceInformation.statusServiceTime, sServiceInformation.serviceTime);
    }

    public short getComponentType() {
        return 51;
    }

    public short getElementType() {
        return 2;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.statusServiceDistance = dataInputStream.readInt();
        this.distanceUnit = dataInputStream.readInt();
        this.serviceDistance = dataInputStream.readLong();
        this.statusServiceTime = dataInputStream.readInt();
        this.serviceTime = dataInputStream.readLong();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.statusServiceDistance);
        dataOutputStream.writeInt(this.distanceUnit);
        dataOutputStream.writeLong(this.serviceDistance);
        dataOutputStream.writeInt(this.statusServiceTime);
        dataOutputStream.writeLong(this.serviceTime);
        return true;
    }
}

