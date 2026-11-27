/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.sms;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.sms.SMSSettings;

public final class SMSSettingsImpl
extends SMSSettings
implements DSIStreamElement {
    public SMSSettingsImpl() {
    }

    public SMSSettingsImpl(short s, int n, int n2) {
        super(s, n, n2);
    }

    public SMSSettingsImpl(SMSSettings sMSSettings) {
        super(sMSSettings.validity, sMSSettings.deliveryReport, sMSSettings.storeSMOnSend);
    }

    public short getComponentType() {
        return 25;
    }

    public short getElementType() {
        return 8;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.validity = dataInputStream.readShort();
        this.deliveryReport = dataInputStream.readInt();
        this.storeSMOnSend = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeShort(this.validity);
        dataOutputStream.writeInt(this.deliveryReport);
        dataOutputStream.writeInt(this.storeSMOnSend);
        return true;
    }
}

