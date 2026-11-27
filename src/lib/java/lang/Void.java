/*
 * Decompiled with CFR 0.152.
 */
package java.lang;

import com.ibm.oti.vm.VM;
import java.lang.reflect.Method;

public final class Void {
    public static final Class TYPE;

    static {
        Class clazz = null;
        try {
            Class clazz2 = java.lang.Runnable.class;
            Method method = clazz2.getMethod("run", new Class[0]);
            clazz = method.getReturnType();
        }
        catch (Exception exception) {
            VM.dumpString("Cannot initialize Void.TYPE\n");
        }
        TYPE = clazz;
    }

    private Void() {
    }
}

