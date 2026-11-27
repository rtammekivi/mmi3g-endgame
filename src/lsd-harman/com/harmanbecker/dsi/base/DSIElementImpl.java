/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.base;

import com.harmanbecker.dsi.base.DSIElement;
import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import com.harmanbecker.dsi.base.Helpers;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.base.DSINonFatalException;

public class DSIElementImpl
extends DSIElement
implements DSIStreamElement {
    public DSIElementImpl() {
    }

    public DSIElementImpl(short s, short s2) {
        super(s, s2);
    }

    public DSIElementImpl(DSIElement dSIElement) throws DSINonFatalException {
        super(dSIElement);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) {
        try {
            dataOutputStream.writeShort(this.payloadSize);
            if (0 < this.payloadSize) {
                dataOutputStream.write(this.payloadData, 0, this.payloadSize);
            }
        }
        catch (IOException iOException) {
            Helpers.ERR_MSG("IOException while encoding element payload - " + iOException.getMessage());
            return false;
        }
        return true;
    }

    public static boolean encodeElement(DSIElementImpl dSIElementImpl, DataOutputStream dataOutputStream) {
        try {
            dataOutputStream.write(dSIElementImpl.getPayloadData(), 0, dSIElementImpl.getPayloadSize());
        }
        catch (IOException iOException) {
            Helpers.ERR_MSG("IOException while encoding element - " + iOException.getMessage());
            return false;
        }
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        return this.decodePayload(dSIStream.getPayloadDataInputStream());
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        throw new IOException("failed decoding payload - using DSIElementImpl instead of derived class!");
    }
}

