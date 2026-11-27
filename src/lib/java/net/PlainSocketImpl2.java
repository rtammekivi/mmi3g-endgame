/*
 * Decompiled with CFR 0.152.
 */
package java.net;

import java.io.FileDescriptor;
import java.io.IOException;
import java.net.InetAddress;
import java.net.PlainSocketImpl;
import java.net.SocketException;

class PlainSocketImpl2
extends PlainSocketImpl {
    PlainSocketImpl2() {
    }

    static native void connectStreamSocketImpl2(FileDescriptor var0, int var1, int var2, InetAddress var3) throws IOException;

    static native int sendDatagramImpl2(FileDescriptor var0, byte[] var1, int var2, int var3, int var4, InetAddress var5) throws IOException;

    static native void socketBindImpl2(FileDescriptor var0, int var1, InetAddress var2) throws SocketException;
}

