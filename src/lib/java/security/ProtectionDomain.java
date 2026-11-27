/*
 * Decompiled with CFR 0.152.
 */
package java.security;

import com.ibm.oti.util.PriviAction;
import java.security.AccessController;
import java.security.CodeSource;
import java.security.Permission;
import java.security.PermissionCollection;

public class ProtectionDomain {
    private CodeSource cs;
    private PermissionCollection pc;

    public ProtectionDomain(CodeSource codeSource, PermissionCollection permissionCollection) {
        this.cs = codeSource;
        this.pc = permissionCollection;
        if (this.pc != null) {
            this.pc.setReadOnly();
        }
    }

    public final CodeSource getCodeSource() {
        return this.cs;
    }

    public final PermissionCollection getPermissions() {
        return this.pc;
    }

    public boolean implies(Permission permission) {
        return this.pc != null && this.pc.implies(permission);
    }

    public String toString() {
        StringBuffer stringBuffer = new StringBuffer("ProtectionDomain ");
        if (this.cs == null) {
            stringBuffer.append("null");
        } else {
            stringBuffer.append(this.cs.toString());
        }
        String string = (String)AccessController.doPrivileged(new PriviAction("line.separator"));
        stringBuffer.append(string);
        if (this.pc == null) {
            stringBuffer.append("null");
        } else {
            stringBuffer.append(this.pc.toString());
        }
        return stringBuffer.toString();
    }
}

