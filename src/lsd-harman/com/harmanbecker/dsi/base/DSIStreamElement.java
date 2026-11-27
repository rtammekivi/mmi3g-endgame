/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.base;

import com.harmanbecker.dsi.base.DSIStream;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;

public interface DSIStreamElement {
    public short getComponentType();

    public short getElementType();

    public boolean decodePayload(DataInputStream var1) throws IOException;

    public boolean decodePayload(DSIStream var1) throws IOException;

    public boolean encodePayload(DataOutputStream var1) throws IOException;
}

