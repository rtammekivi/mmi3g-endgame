/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carclimate;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.carclimate.ACTempMetric;

public final class ACTempMetricImpl
extends ACTempMetric
implements DSIStreamElement {
    public ACTempMetricImpl() {
    }

    public ACTempMetricImpl(int n, float f, float f2, int n2) {
        super(n, f, f2, n2);
    }

    public ACTempMetricImpl(ACTempMetric aCTempMetric) {
        super(aCTempMetric.tempUnit, aCTempMetric.min, aCTempMetric.max, aCTempMetric.steps);
    }

    public short getComponentType() {
        return 30;
    }

    public short getElementType() {
        return 4;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.tempUnit = dataInputStream.readInt();
        this.min = dataInputStream.readFloat();
        this.max = dataInputStream.readFloat();
        this.steps = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.tempUnit);
        dataOutputStream.writeFloat(this.min);
        dataOutputStream.writeFloat(this.max);
        dataOutputStream.writeInt(this.steps);
        return true;
    }
}

