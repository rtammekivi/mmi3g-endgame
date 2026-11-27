/*
 * Decompiled with CFR 0.152.
 */
package java.security;

import com.ibm.oti.util.DefaultPolicy;
import java.security.CodeSource;
import java.security.PermissionCollection;
import java.security.Security;
import java.security.SecurityPermission;

public abstract class Policy {
    static Policy policy;

    public static Policy getPolicy() {
        SecurityManager securityManager = System.getSecurityManager();
        if (securityManager != null) {
            securityManager.checkPermission(SecurityPermission.permissionToGetPolicy);
        }
        return Policy.getPolicyImpl();
    }

    static Policy getPolicyImpl() {
        if (policy == null) {
            String string = Security.getProperty("policy.provider");
            try {
                if (string != null) {
                    policy = (Policy)Class.forName(string).newInstance();
                }
            }
            catch (Exception exception) {}
            if (policy == null) {
                policy = new DefaultPolicy();
            }
        }
        return policy;
    }

    public static void setPolicy(Policy policy) {
        SecurityManager securityManager = System.getSecurityManager();
        if (securityManager != null) {
            securityManager.checkPermission(SecurityPermission.permissionToSetPolicy);
        }
        Policy.policy = policy;
    }

    public abstract PermissionCollection getPermissions(CodeSource var1);

    public abstract void refresh();
}

