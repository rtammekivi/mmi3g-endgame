/*
 * Decompiled with CFR 0.152.
 */
package com.ibm.oti.util;

import com.ibm.oti.util.DefaultPolicy;
import java.security.CodeSource;
import java.security.Permission;
import java.security.PermissionCollection;
import java.util.Enumeration;
import java.util.Iterator;
import java.util.Vector;

public class DefaultPermissions
extends PermissionCollection {
    private PermissionCollection permissions;
    private DefaultPolicy defaultPolicy;
    private CodeSource codeSource;
    private Vector otherPermissions = new Vector();

    public DefaultPermissions(DefaultPolicy defaultPolicy, CodeSource codeSource) {
        this.defaultPolicy = defaultPolicy;
        this.codeSource = codeSource;
    }

    public void add(Permission permission) {
        this.otherPermissions.addElement(permission);
    }

    public Enumeration elements() {
        return this.getPermissions().elements();
    }

    public boolean implies(Permission permission) {
        return this.getPermissions().implies(permission);
    }

    public String toString() {
        return this.getPermissions().toString();
    }

    private synchronized PermissionCollection getPermissions() {
        if (this.permissions == null) {
            this.permissions = this.defaultPolicy.getDefaultPermissions(this.codeSource);
            Iterator iterator = this.otherPermissions.iterator();
            while (iterator.hasNext()) {
                this.permissions.add((Permission)iterator.next());
            }
            this.otherPermissions = null;
        }
        return this.permissions;
    }

    private Object writeReplace() {
        return this.getPermissions();
    }
}

