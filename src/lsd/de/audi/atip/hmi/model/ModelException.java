/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.model;

import de.audi.atip.hmi.model.HMIModel;
import java.io.PrintStream;

public class ModelException
extends Exception {
    private final HMIModel model;
    private final String method;
    private final String message;

    ModelException(HMIModel hMIModel) {
        this(hMIModel, null, null);
    }

    ModelException(HMIModel hMIModel, String string) {
        this(hMIModel, null, string);
    }

    ModelException(HMIModel hMIModel, String string, String string2) {
        this.model = hMIModel;
        this.method = string;
        this.message = string2;
    }

    public String toString() {
        StringBuffer stringBuffer = new StringBuffer(100);
        stringBuffer.append("ModelException: [");
        stringBuffer.append(this.model.getID());
        stringBuffer.append("] ");
        stringBuffer.append(this.model.getName());
        if (this.method != null) {
            stringBuffer.append(".");
            stringBuffer.append(this.method);
        }
        if (this.message != null) {
            stringBuffer.append(": ");
            stringBuffer.append(this.message);
        }
        return stringBuffer.toString();
    }

    public void printStackTrace(PrintStream printStream) {
        super.printStackTrace(printStream);
        printStream.println(this.model.dumpContent());
    }
}

