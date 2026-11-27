/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.base;

import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.base.DSINonFatalException;

public interface StreamElement {
    public void encodePayload(DataOutputStream var1) throws DSINonFatalException, IOException;

    public void decodePayload(DataInputStream var1) throws DSINonFatalException, IOException;
}

