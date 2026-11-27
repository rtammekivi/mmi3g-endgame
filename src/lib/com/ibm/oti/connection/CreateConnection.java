/*
 * Decompiled with CFR 0.152.
 */
package com.ibm.oti.connection;

import java.io.IOException;
import javax.microedition.io.Connection;

public interface CreateConnection
extends Connection {
    public void setParameters(String var1, int var2, boolean var3) throws IOException;
}

