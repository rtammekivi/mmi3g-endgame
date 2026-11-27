/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.sms;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.sms.SMDateTime;

public final class SMDateTimeImpl
extends SMDateTime
implements DSIStreamElement {
    public SMDateTimeImpl() {
    }

    public SMDateTimeImpl(short s, short s2, short s3, short s4, short s5, short s6) {
        super(s, s2, s3, s4, s5, s6);
    }

    public SMDateTimeImpl(SMDateTime sMDateTime) {
        super(sMDateTime.year, sMDateTime.month, sMDateTime.day, sMDateTime.hour, sMDateTime.minute, sMDateTime.second);
    }

    public short getComponentType() {
        return 25;
    }

    public short getElementType() {
        return 6;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.year = dataInputStream.readShort();
        this.month = dataInputStream.readShort();
        this.day = dataInputStream.readShort();
        this.hour = dataInputStream.readShort();
        this.minute = dataInputStream.readShort();
        this.second = dataInputStream.readShort();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeShort(this.year);
        dataOutputStream.writeShort(this.month);
        dataOutputStream.writeShort(this.day);
        dataOutputStream.writeShort(this.hour);
        dataOutputStream.writeShort(this.minute);
        dataOutputStream.writeShort(this.second);
        return true;
    }
}

