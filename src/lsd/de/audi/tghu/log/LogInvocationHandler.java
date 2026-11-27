/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.log;

import de.audi.atip.log.LogChannel;
import java.lang.reflect.InvocationHandler;
import java.lang.reflect.InvocationTargetException;
import java.lang.reflect.Method;

public class LogInvocationHandler
implements InvocationHandler {
    private final Object target;
    private final LogChannel ch;
    private final String label;
    private final int level;

    public LogInvocationHandler(Object object, LogChannel logChannel, int n, String string) {
        this.target = object;
        this.ch = logChannel;
        this.label = string;
        this.level = n;
    }

    private void appendIntArray(Object object, StringBuffer stringBuffer, String string) {
        stringBuffer.append(string);
        int[] nArray = (int[])(Object)object;
        String string2 = "[ ";
        for (int i = 0; i < nArray.length; ++i) {
            stringBuffer.append(string2).append(nArray[i]);
            string2 = ", ";
        }
        stringBuffer.append(" ]");
    }

    private String formatArgs(Object[] objectArray) {
        if (objectArray == null || objectArray.length == 0) {
            return "()";
        }
        StringBuffer stringBuffer = new StringBuffer();
        String string = "( ";
        Object object;
        for (int i = 0; i < objectArray.length; ++i) {
            object = objectArray[i];
            if (object == null) {
                stringBuffer.append(string).append(object);
            } else if (object.getClass() == (int[].class)) {
                this.appendIntArray(object, stringBuffer, string);
            } else {
                stringBuffer.append(string).append(object);
            }
            string = ", ";
        }
        stringBuffer.append(" )");
        return stringBuffer.toString();
    }

    public Object invoke(Object object, Method method, Object[] objectArray) throws Throwable {
        if (this.level < this.ch.getCurrentLogThreshold()) {
            this.ch.log(this.level, 2032630, (Object)this.label, (Object)method.getName(), (Object)this.formatArgs(objectArray));
        }
        Object object2 = null;
        try {
            object2 = method.invoke(this.target, objectArray);
        }
        catch (InvocationTargetException invocationTargetException) {
            this.ch.log(this.level, 2032631, (Object)this.label, (Object)method.getName(), invocationTargetException.getTargetException());
            throw invocationTargetException.getTargetException();
        }
        if (method.getReturnType() == Void.TYPE) {
            this.ch.log(this.level, 2032632, (Object)this.label, (Object)method.getName());
        } else {
            this.ch.log(this.level, 2032633, (Object)this.label, (Object)method.getName(), object2);
        }
        return object2;
    }

}

