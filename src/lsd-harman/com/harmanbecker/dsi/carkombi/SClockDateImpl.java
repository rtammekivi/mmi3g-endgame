/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carkombi;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.carkombi.SClockDate;

public final class SClockDateImpl
extends SClockDate
implements DSIStreamElement {
    public SClockDateImpl() {
    }

    public SClockDateImpl(short s, short s2, short s3) {
        super(s, s2, s3);
    }

    public SClockDateImpl(SClockDate sClockDate) {
        super(sClockDate.year, sClockDate.monath, sClockDate.day);
    }

    public short getComponentType() {
        return 51;
    }

    public short getElementType() {
        return 5;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.year = dataInputStream.readShort();
        this.monath = dataInputStream.readShort();
        this.day = dataInputStream.readShort();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeShort(this.year);
        dataOutputStream.writeShort(this.monath);
        dataOutputStream.writeShort(this.day);
        return true;
    }
}

