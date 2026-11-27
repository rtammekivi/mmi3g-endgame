/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.tvtuner;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.tvtuner.EWSTime;

public final class EWSTimeImpl
extends EWSTime
implements DSIStreamElement {
    public EWSTimeImpl() {
    }

    public EWSTimeImpl(short s, short s2, short s3) {
        super(s, s2, s3);
    }

    public EWSTimeImpl(EWSTime eWSTime) {
        super(eWSTime.Hour, eWSTime.Minute, eWSTime.Second);
    }

    public short getComponentType() {
        return 35;
    }

    public short getElementType() {
        return 13;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.Hour = dataInputStream.readShort();
        this.Minute = dataInputStream.readShort();
        this.Second = dataInputStream.readShort();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeShort(this.Hour);
        dataOutputStream.writeShort(this.Minute);
        dataOutputStream.writeShort(this.Second);
        return true;
    }
}

