/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carkombi;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.carkombi.SOilInspectionService;

public final class SOilInspectionServiceImpl
extends SOilInspectionService
implements DSIStreamElement {
    public SOilInspectionServiceImpl() {
    }

    public SOilInspectionServiceImpl(int n, long l, int n2, long l2, int n3) {
        super(n, l, n2, l2, n3);
    }

    public SOilInspectionServiceImpl(SOilInspectionService sOilInspectionService) {
        super(sOilInspectionService.oilTimeInspectionStatus, sOilInspectionService.oilTimeInspection, sOilInspectionService.oilInspectionStatus, sOilInspectionService.oilDistanceInspection, sOilInspectionService.oilDistanceInspectioUnit);
    }

    public short getComponentType() {
        return 51;
    }

    public short getElementType() {
        return 3;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.oilTimeInspectionStatus = dataInputStream.readInt();
        this.oilTimeInspection = dataInputStream.readLong();
        this.oilInspectionStatus = dataInputStream.readInt();
        this.oilDistanceInspection = dataInputStream.readLong();
        this.oilDistanceInspectioUnit = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.oilTimeInspectionStatus);
        dataOutputStream.writeLong(this.oilTimeInspection);
        dataOutputStream.writeInt(this.oilInspectionStatus);
        dataOutputStream.writeLong(this.oilDistanceInspection);
        dataOutputStream.writeInt(this.oilDistanceInspectioUnit);
        return true;
    }
}

