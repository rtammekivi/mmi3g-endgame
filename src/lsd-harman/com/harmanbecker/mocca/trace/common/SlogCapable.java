/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.mocca.trace.common;

import com.harmanbecker.mocca.trace.common.Slogger;

public abstract class SlogCapable {
    protected void warn(String string, Exception exception) {
        Slogger.getInstance().log((byte)3, 20003, 1, this.makeMsg(string, exception));
    }

    protected void error(String string, Exception exception) {
        Slogger.getInstance().log((byte)2, 20003, 1, this.makeMsg(string, exception));
    }

    protected void info(String string) {
        Slogger.getInstance().log((byte)5, 20003, 1, string);
    }

    private String makeMsg(String string, Exception exception) {
        if (exception != null) {
            StringBuffer stringBuffer = new StringBuffer(string);
            if (exception.getMessage() != null) {
                stringBuffer.append(exception.getMessage());
            } else {
                stringBuffer.append("IOException (null message)");
            }
            return stringBuffer.toString();
        }
        return string;
    }
}

