/*
 * Decompiled with CFR 0.152.
 */
package com.ibm.oti.util;

import com.ibm.oti.vm.MsgHelp;
import java.security.AccessController;
import java.security.PrivilegedAction;
import java.util.Locale;
import java.util.MissingResourceException;
import java.util.ResourceBundle;

public class Msg {
    private static ResourceBundle bundle = null;

    static {
        AccessController.doPrivileged(new PrivilegedAction(){

            public Object run() {
                try {
                    bundle = MsgHelp.setLocale(Locale.getDefault(), "com.ibm.oti.util.ExternalMessages");
                }
                catch (Throwable throwable) {
                    throwable.printStackTrace();
                }
                return null;
            }
        });
    }

    public static String getString(String string) {
        if (bundle == null) {
            return string;
        }
        try {
            return bundle.getString(string);
        }
        catch (MissingResourceException missingResourceException) {
            return string;
        }
    }

    public static String getString(String string, Object object) {
        return Msg.getString(string, new Object[]{object});
    }

    public static String getString(String string, int n) {
        return Msg.getString(string, new Object[]{Integer.toString(n)});
    }

    public static String getString(String string, char c) {
        return Msg.getString(string, new Object[]{String.valueOf(c)});
    }

    public static String getString(String string, Object object, Object object2) {
        return Msg.getString(string, new Object[]{object, object2});
    }

    public static String getString(String string, Object[] objectArray) {
        String string2 = string;
        if (bundle != null) {
            try {
                string2 = bundle.getString(string);
            }
            catch (MissingResourceException missingResourceException) {}
        }
        return MsgHelp.format(string2, objectArray);
    }
}

