/*
 * Decompiled with CFR 0.152.
 */
package java.security;

import java.security.Permission;
import java.security.PermissionCollection;
import java.util.Enumeration;
import java.util.Hashtable;

class BasicPermissionCollection
extends PermissionCollection {
    public BasicPermissionCollection() {
    }

    private static final long serialVersionUID = 739301742472979399L;
    boolean all_allowed = false;
    Hashtable permissions = new Hashtable(8);

    public void add(Permission permission) {
        if (this.isReadOnly()) {
            throw new IllegalStateException();
        }
        String string = permission.getName();
        this.all_allowed = this.all_allowed || string.equals("*");
        this.permissions.put(string, permission);
    }

    public Enumeration elements() {
        return this.permissions.elements();
    }

   	public boolean implies(Permission perm) {
   		if (all_allowed)
   			return true;
   		String name = perm.getName();
   		if (permissions.get(name) != null)
   			return true;
   		int i = name.lastIndexOf('.');
   		while (i >= 0) {
   			// Fail for strings of the form "foo..bar" or "foo.".
   			if (i + 1 == name.length())
   				return false;
   			name = name.substring(0, i);
   			if (permissions.get(name + ".*") != null)
   				return true;
   			i = name.lastIndexOf('.');
   		}
   		return false;
   	}
}

