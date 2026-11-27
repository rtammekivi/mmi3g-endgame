/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carkombi;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.carkombi.InspectionReset;

public final class InspectionResetImpl
extends InspectionReset
implements DSIStreamElement {
    public InspectionResetImpl() {
    }

    public InspectionResetImpl(boolean bl, boolean bl2, boolean bl3, boolean bl4) {
        super(bl, bl2, bl3, bl4);
    }

    public InspectionResetImpl(InspectionReset inspectionReset) {
        super(inspectionReset.distOilReset, inspectionReset.timeOilReset, inspectionReset.inspectionDistanceReset, inspectionReset.inspectionTimeReset);
    }

    public short getComponentType() {
        return 51;
    }

    public short getElementType() {
        return 4;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.distOilReset = dataInputStream.readBoolean();
        this.timeOilReset = dataInputStream.readBoolean();
        this.inspectionDistanceReset = dataInputStream.readBoolean();
        this.inspectionTimeReset = dataInputStream.readBoolean();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeBoolean(this.distOilReset);
        dataOutputStream.writeBoolean(this.timeOilReset);
        dataOutputStream.writeBoolean(this.inspectionDistanceReset);
        dataOutputStream.writeBoolean(this.inspectionTimeReset);
        return true;
    }
}

