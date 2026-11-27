// 
// Decompiled by Procyon v0.6.0
// 

package com.ibm.oti.util;

import java.lang.reflect.Constructor;
import java.net.JarURLConnection;
import java.util.PropertyPermission;
import java.net.SocketPermission;
import java.security.AllPermission;
import java.io.File;
import java.io.IOException;
import java.security.Security;
import java.net.MalformedURLException;
import java.security.UnresolvedPermission;
import java.security.KeyStoreException;
import java.security.cert.Certificate;
import java.io.UnsupportedEncodingException;
import java.io.InputStreamReader;
import java.io.InputStream;
import java.security.KeyStore;
import java.util.Enumeration;
import java.net.URL;
import java.security.Permission;
import java.security.Permissions;
import java.security.AccessController;
import java.security.PrivilegedAction;
import java.security.PermissionCollection;
import java.security.CodeSource;
import java.util.Vector;
import java.security.Policy;

public class DefaultPolicy extends Policy
{
    private Vector grantList;
    private boolean policyRead;
    
    public DefaultPolicy() {
        this.grantList = new Vector();
        this.policyRead = false;
    }
    
    public PermissionCollection getPermissions(final CodeSource codeSource) {
        return new DefaultPermissions(this, codeSource);
    }
    
    PermissionCollection getDefaultPermissions(final CodeSource codeSource) {
        return (PermissionCollection)AccessController.doPrivileged(new PrivilegedAction() {
            public Object run() {
                return DefaultPolicy.this.getPermissionsImpl(codeSource);
            }
        });
    }
    
    PermissionCollection getPermissionsImpl(final CodeSource codeSource) {
        this.getSystemPolicy();
        final URL url = (codeSource.getLocation() != null) ? toCanonicalURL(codeSource.getLocation()) : null;
        final Permissions permissions = new Permissions();
        final CodeSource codeSource2 = new CodeSource(url, codeSource.getCertificates());
        for (int i = 0; i < this.grantList.size(); ++i) {
            final GrantHolder grantHolder = (GrantHolder)this.grantList.elementAt(i);
            if (grantHolder.getCodeSource() == null || grantHolder.getCodeSource().implies(codeSource2)) {
                final Enumeration elements = grantHolder.getPermissions().elements();
                while (elements.hasMoreElements()) {
                    permissions.add((Permission)elements.nextElement());
                }
            }
        }
        return permissions;
    }
    
    private KeyStore loadKeystore(final URL url, final String[] array) {
        if (array != null && array[0] != null) {
            try {
                final URL url2 = new URL(url, array[0]);
                String defaultType = array[1];
                if (defaultType == null) {
                    defaultType = KeyStore.getDefaultType();
                }
                final KeyStore instance = KeyStore.getInstance(defaultType);
                instance.load(url2.openStream(), null);
                return instance;
            }
            catch (final Exception ex) {}
        }
        return null;
    }
    
    private void readPolicy(final InputStream inputStream, final URL url, final boolean b) {
        if (inputStream == null) {
            return;
        }
        InputStreamReader inputStreamReader;
        try {
            inputStreamReader = new InputStreamReader(inputStream, "UTF8");
        }
        catch (final UnsupportedEncodingException ex) {
            return;
        }
        final PolicyTokenizer policyTokenizer = new PolicyTokenizer(inputStreamReader);
        String[] array = null;
        final Vector vector = new Vector();
        final Vector vector2 = new Vector();
        int n = policyTokenizer.nextToken();
        while (!policyTokenizer.isAtEOF()) {
            if (n != 1) {
                this.grantList.removeAllElements();
                break;
            }
            if (policyTokenizer.sval.equalsIgnoreCase("grant")) {
                this.parseGrant(policyTokenizer, url, vector, vector2, b);
            }
            else {
                if (!policyTokenizer.sval.equalsIgnoreCase("keystore")) {
                    this.grantList.removeAllElements();
                    break;
                }
                if (array != null) {
                    policyTokenizer.skipTokens(';');
                }
                else {
                    array = new String[2];
                    this.parseKeystore(policyTokenizer, array, b);
                }
            }
            n = policyTokenizer.nextToken();
        }
        int n2 = 0;
        KeyStore keyStore = null;
        for (int i = 0; i < vector2.size(); ++i) {
            final GrantHolder grantHolder = (GrantHolder)((Object[])vector2.get(i))[0];
            final String[] array2 = (String[])((Object[])vector2.get(i))[1];
            Certificate[] array3 = null;
            final String s = array2[3];
            if (s != null && n2 == 0) {
                n2 = 1;
                keyStore = this.loadKeystore(url, array);
            }
            if (s != null && keyStore != null) {
                final int length = s.length();
                int n3 = 0;
                int j = 0;
                while (j < length) {
                    j = s.indexOf(44, n3);
                    if (j == -1) {
                        j = length;
                    }
                    if (n3 < j) {
                        final String trim = s.substring(n3, j).trim();
                        Certificate certificate;
                        try {
                            certificate = keyStore.getCertificate(trim);
                        }
                        catch (final KeyStoreException ex2) {
                            certificate = null;
                        }
                        if (certificate == null) {
                            array3 = null;
                            break;
                        }
                        if (array3 == null) {
                            array3 = new Certificate[] { certificate };
                        }
                        else {
                            final Certificate[] array4 = new Certificate[array3.length + 1];
                            System.arraycopy(array3, 0, (Object)array4, 0, array3.length);
                            array4[array4.length - 1] = certificate;
                            array3 = array4;
                        }
                    }
                    n3 = j + 1;
                }
            }
            if (array3 != null) {
                grantHolder.addPermission(new UnresolvedPermission(array2[0], array2[1], array2[2], array3));
            }
        }
        final Enumeration elements = vector.elements();
        while (elements.hasMoreElements()) {
            final GrantHolder grantHolder2 = (GrantHolder)elements.nextElement();
            Certificate[] array5 = null;
            final String signer = grantHolder2.getSigner();
            if (signer != null && n2 == 0) {
                n2 = 1;
                keyStore = this.loadKeystore(url, array);
            }
            if (signer != null && keyStore != null) {
                final int length2 = signer.length();
                int n4 = 0;
                int k = 0;
                while (k < length2) {
                    k = signer.indexOf(44, n4);
                    if (k == -1) {
                        k = length2;
                    }
                    if (n4 < k) {
                        final String trim2 = signer.substring(n4, k).trim();
                        Certificate certificate2;
                        try {
                            certificate2 = keyStore.getCertificate(trim2);
                        }
                        catch (final KeyStoreException ex3) {
                            certificate2 = null;
                        }
                        if (certificate2 == null) {
                            array5 = null;
                            break;
                        }
                        if (array5 == null) {
                            array5 = new Certificate[] { certificate2 };
                        }
                        else {
                            final Certificate[] array6 = new Certificate[array5.length + 1];
                            System.arraycopy(array5, 0, (Object)array6, 0, array5.length);
                            array6[array6.length - 1] = certificate2;
                            array5 = array6;
                        }
                    }
                    n4 = k + 1;
                }
            }
            if (array5 != null) {
                grantHolder2.setCodeSource(new CodeSource(grantHolder2.getCodeSource().getLocation(), array5));
            }
            if (signer == null || array5 != null) {
                this.addGrant(grantHolder2);
            }
        }
        this.policyRead = true;
    }
    
    private void addGrant(final GrantHolder grantHolder) {
        grantHolder.setSigner(null);
        for (int i = 0; i < this.grantList.size(); ++i) {
            final GrantHolder grantHolder2 = (GrantHolder)this.grantList.elementAt(i);
            if (grantHolder2.getCodeSource().equals(grantHolder.getCodeSource())) {
                final Enumeration elements = grantHolder.getPermissions().elements();
                while (elements.hasMoreElements()) {
                    grantHolder2.addPermission((Permission)elements.nextElement());
                }
                return;
            }
        }
        this.grantList.addElement(grantHolder);
    }
    
    private void parseKeystore(final PolicyTokenizer policyTokenizer, final String[] array, final boolean b) {
        int n = 1;
        while (!policyTokenizer.isAtEOF()) {
            switch (policyTokenizer.nextToken()) {
                case 0: {
                    if (policyTokenizer.cval == ';') {
                        return;
                    }
                    continue;
                }
                case 2: {
                    if (n == 1) {
                        n = 2;
                        array[0] = this.expandTags(policyTokenizer.sval, true, b).replace('\\', '/');
                        continue;
                    }
                    if (n == 2) {
                        n = 3;
                        array[1] = policyTokenizer.sval;
                        continue;
                    }
                    continue;
                }
                default: {
                    continue;
                }
            }
        }
    }
    
    private void parseGrant(final PolicyTokenizer policyTokenizer, final URL url, final Vector vector, final Vector vector2, final boolean b) {
        int n = 0;
        String s = null;
        String sval = null;
        while (!policyTokenizer.isAtEOF()) {
            if (policyTokenizer.nextToken() == 0) {
                if (policyTokenizer.cval == '{') {
                    break;
                }
                if (policyTokenizer.cval == ',') {
                    if (s != null) {
                        continue;
                    }
                    if (sval != null) {
                        continue;
                    }
                }
                policyTokenizer.sval = String.valueOf(policyTokenizer.cval);
            }
            if (policyTokenizer.sval.equalsIgnoreCase("codeBase")) {
                if (policyTokenizer.nextToken() != 2) {
                    System.out.println(Msg.getString("K00a2", new Object[] { url, "codeBase", policyTokenizer.sval }));
                    n = 1;
                    break;
                }
                s = this.expandTags(policyTokenizer.sval, false, b);
                if (s == null) {
                    n = 1;
                    break;
                }
                s = s.replace('\\', '/');
            }
            else {
                if (!policyTokenizer.sval.equalsIgnoreCase("signedBy")) {
                    System.out.println(Msg.getString("K00a3", url, policyTokenizer.sval));
                    n = 1;
                    break;
                }
                if (policyTokenizer.nextToken() != 2) {
                    System.out.println(Msg.getString("K00a2", new Object[] { url, "signedBy", policyTokenizer.sval }));
                    n = 1;
                }
                else {
                    sval = policyTokenizer.sval;
                }
            }
        }
        GrantHolder grantHolder = null;
        try {
            URL canonicalURL = null;
            if (s != null) {
                canonicalURL = toCanonicalURL(new URL(s));
            }
            final CodeSource codeSource = new CodeSource(canonicalURL, null);
            if (grantHolder == null) {
                grantHolder = new GrantHolder();
            }
            grantHolder.setCodeSource(codeSource);
        }
        catch (final MalformedURLException ex) {
            n = 1;
            System.out.println(Msg.getString("K00a8", url, s));
        }
        if (n != 0) {
            policyTokenizer.skipTokens('}');
            policyTokenizer.skipTokens(';');
            return;
        }
        grantHolder.setSigner(sval);
        int n2 = 2;
        String sval2 = null;
        String s2 = null;
        String s3 = null;
        String sval3 = null;
        while (!policyTokenizer.isAtEOF()) {
            int nextToken = policyTokenizer.nextToken();
            if (nextToken == 0) {
                if (policyTokenizer.cval == '}') {
                    if (policyTokenizer.nextToken() == 0) {
                        if (policyTokenizer.cval == ';') {
                            break;
                        }
                        policyTokenizer.sval = String.valueOf(policyTokenizer.cval);
                    }
                    nextToken = -1;
                }
                else {
                    if (policyTokenizer.cval == ';') {
                        if (s2 != null) {
                            s2 = this.expandTags(s2, false, b);
                            if (s2 == null) {
                                continue;
                            }
                        }
                        if (s3 != null) {
                            s3 = this.expandTags(s3, false, b);
                            if (s3 == null) {
                                continue;
                            }
                        }
                        final Permission permission = this.createPermission(sval2, s2, s3);
                        if (permission != null) {
                            grantHolder.addPermission(permission);
                        }
                        else if (sval3 == null) {
                            grantHolder.addPermission(new UnresolvedPermission(sval2, s2, s3, null));
                        }
                        else if (!sval3.equals("")) {
                            vector2.add(new Object[] { grantHolder, new String[] { sval2, s2, s3, sval3 } });
                        }
                        sval2 = null;
                        s2 = null;
                        s3 = null;
                        n2 = 2;
                        continue;
                    }
                    if (policyTokenizer.cval == ',') {
                        continue;
                    }
                    policyTokenizer.sval = String.valueOf(policyTokenizer.cval);
                }
            }
            if (nextToken == 2) {
                switch (n2) {
                    case 4: {
                        s2 = policyTokenizer.sval;
                        n2 = 5;
                        continue;
                    }
                    case 5: {
                        s3 = policyTokenizer.sval;
                        n2 = 3;
                        continue;
                    }
                    case 6: {
                        sval3 = policyTokenizer.sval;
                        n2 = 0;
                        continue;
                    }
                }
            }
            else if (nextToken == 1) {
                switch (n2) {
                    case 1: {
                        sval2 = policyTokenizer.sval;
                        n2 = 4;
                        continue;
                    }
                    case 2: {
                        if (policyTokenizer.sval.equalsIgnoreCase("permission")) {
                            n2 = 1;
                            continue;
                        }
                        break;
                    }
                    case 3:
                    case 4:
                    case 5: {
                        if (policyTokenizer.sval.equalsIgnoreCase("signedBy")) {
                            n2 = 6;
                            continue;
                        }
                        break;
                    }
                }
            }
            System.out.println(Msg.getString("K00a3", new Object[] { url, policyTokenizer.sval }));
            n = 1;
            break;
        }
        if (n == 0 || grantHolder.getPermissions() == null) {
            vector.addElement(grantHolder);
        }
    }
    
    Permission createPermission(String string, String string2, String string3) {
        try {
            Class clazz = Class.forName(string);
            Constructor constructor = clazz.getConstructor(new Class[] { String.class, String.class });
            return (Permission)constructor.newInstance(new Object[]{string2, string3});
        }
        catch (Exception exception) {
            return null;
        }
    }
    
    private synchronized void getSystemPolicy() {
        if (this.policyRead) {
            return;
        }
        final boolean b = !"false".equalsIgnoreCase(Security.getProperty("policy.expandProperties"));
        if (!"false".equalsIgnoreCase(Security.getProperty("allowSystemProperty"))) {
            String s = System.getProperty("java.security.policy");
            if (s != null) {
                final boolean b2 = s.charAt(0) == '=';
                Label_0088: {
                    if (!b2) {
                        break Label_0088;
                    }
                    s = s.substring(1);
                    try {
                        URL url;
                        try {
                            url = new URL(s);
                        }
                        catch (final MalformedURLException ex) {
                            url = new URL("file:" + s);
                        }
                        final InputStream openStream = url.openStream();
                        this.readPolicy(openStream, url, b);
                        openStream.close();
                    }
                    catch (final IOException ex2) {}
                }
                if (b2) {
                    return;
                }
            }
        }
        int n = 1;
        while (true) {
            final String property = Security.getProperty("policy.url." + n++);
            if (property == null) {
                break;
            }
            try {
                final URL url2 = new URL(this.expandTags(property, false, true).replace('\\', '/'));
                final InputStream openStream2 = url2.openStream();
                this.readPolicy(openStream2, url2, b);
                openStream2.close();
            }
            catch (final IOException ex3) {}
        }
        if (!this.policyRead) {
            this.grantList.removeAllElements();
            final GrantHolder grantHolder = new GrantHolder();
            final Permission[] defaultSystemPermissionList = defaultSystemPermissionList();
            for (int i = 0; i < defaultSystemPermissionList.length; ++i) {
                grantHolder.addPermission(defaultSystemPermissionList[i]);
            }
            this.policyRead = true;
            this.grantList.addElement(grantHolder);
            try {
                final CodeSource codeSource = new CodeSource(new File(System.getProperty("java.home"), "lib/ext/*").toURL(), null);
                final GrantHolder grantHolder2 = new GrantHolder();
                grantHolder2.setCodeSource(codeSource);
                grantHolder2.addPermission(new AllPermission());
                this.grantList.addElement(grantHolder2);
            }
            catch (final MalformedURLException ex4) {}
        }
    }
    
    public void refresh() {
        this.policyRead = false;
        this.grantList.removeAllElements();
    }
    
    String expandTags(final String s, final boolean b, final boolean b2) {
        if (!b2) {
            return s;
        }
        StringBuffer sb = null;
        int i = 0;
        final int length = s.length();
        while (i < length) {
            final int index = s.indexOf("${", i);
            if (index == -1) {
                if (i == 0) {
                    return s;
                }
                sb.append(s.substring(i));
                break;
            }
            else {
                if (sb == null) {
                    sb = new StringBuffer(s.length() << 1);
                }
                final int index2 = s.indexOf(125, index);
                sb.append(s.substring(i, index));
                if (index2 > index) {
                    i = index2 + 1;
                    final String expandProperty = this.expandProperty(s.substring(index + 2, index2));
                    if (expandProperty != null) {
                        sb.append(expandProperty);
                        if (expandProperty.length() <= 0) {
                            continue;
                        }
                        final char char1 = expandProperty.charAt(expandProperty.length() - 1);
                        if ((char1 != '\\' && char1 != '/') || i >= length) {
                            continue;
                        }
                        final char char2 = s.charAt(i);
                        if (char2 != '\\' && char2 != '/') {
                            continue;
                        }
                        ++i;
                    }
                    else {
                        if (!b) {
                            return null;
                        }
                        continue;
                    }
                }
                else {
                    i = index + 2;
                    sb.append("${");
                }
            }
        }
        return (sb == null) ? s : sb.toString();
    }
    
    String expandProperty(String s) {
        if (s.equals("/")) {
            s = "file.separator";
        }
        return System.getProperty(s);
    }
    
    private static Permission[] defaultSystemPermissionList() {
        return new Permission[] { new RuntimePermission("exitVM"), new SocketPermission("localhost:1024-", "listen"), new PropertyPermission("java.version", "read"), new PropertyPermission("java.vendor", "read"), new PropertyPermission("java.vendor.url", "read"), new PropertyPermission("java.class.version", "read"), new PropertyPermission("os.name", "read"), new PropertyPermission("os.version", "read"), new PropertyPermission("os.arch", "read"), new PropertyPermission("file.separator", "read"), new PropertyPermission("path.separator", "read"), new PropertyPermission("line.separator", "read"), new PropertyPermission("java.specification.version", "read"), new PropertyPermission("java.specification.vendor", "read"), new PropertyPermission("java.specification.name", "read"), new PropertyPermission("java.vm.specification.version", "read"), new PropertyPermission("java.vm.specification.vendor", "read"), new PropertyPermission("java.vm.specification.name", "read"), new PropertyPermission("java.vm.version", "read"), new PropertyPermission("java.vm.vendor", "read"), new PropertyPermission("java.vm.name", "read") };
    }
    
    private static URL toCanonicalURL(final URL url) {
        if (url.getProtocol().equals("jar")) {
            try {
                final JarURLConnection jarURLConnection = (JarURLConnection)url.openConnection();
                final String string = toCanonicalURL(jarURLConnection.getJarFileURL()).toString();
                String entryName = jarURLConnection.getEntryName();
                if (entryName == null) {
                    entryName = "";
                }
                return new URL("jar", null, -1, new StringBuffer(string.length() + entryName.length() + 2).append(string).append("!/").append(entryName).toString());
            }
            catch (final IOException ex) {}
        }
        if (url.getProtocol().equals("file")) {
            String s = url.getFile();
            if (s == null) {
                s = "";
            }
            final String host = url.getHost();
            if (host != null && host.length() > 0) {
                s = new StringBuffer(host.length() + s.length() + 2).append("//").append(host).append(s).toString();
            }
            try {
                return new File(s).toURL();
            }
            catch (final MalformedURLException ex2) {}
        }
        return url;
    }
    
    static class GrantHolder
    {
        private CodeSource codeSource;
        private String signedBy;
        private Permissions permissions;
        
        void setCodeSource(final CodeSource codeSource) {
            this.codeSource = codeSource;
        }
        
        CodeSource getCodeSource() {
            return this.codeSource;
        }
        
        Permissions getPermissions() {
            return this.permissions;
        }
        
        void setSigner(final String signedBy) {
            this.signedBy = signedBy;
        }
        
        String getSigner() {
            return this.signedBy;
        }
        
        void addPermission(final Permission permission) {
            if (this.permissions == null) {
                this.permissions = new Permissions();
            }
            this.permissions.add(permission);
        }
    }
    
    static class PolicyTokenizer
    {
        private static final int EOL = 10;
        static final int TOK_CHAR = 0;
        static final int TOK_STRING = 1;
        static final int TOK_QUOTEDSTRING = 2;
        private InputStreamReader policyData;
        private char[] inbuf;
        private int inbufCount;
        private int inbufPos;
        private boolean endOfFile;
        String sval;
        char cval;
        private char[] buf;
        
        PolicyTokenizer(final InputStreamReader policyData) {
            this.inbuf = new char[1024];
            this.inbufCount = 0;
            this.inbufPos = 0;
            this.endOfFile = false;
            this.buf = new char[120];
            this.policyData = policyData;
        }
        
        private void ignoreToEOL() throws IOException {
            do {
                if (this.inbufPos == this.inbufCount) {
                    if ((this.inbufCount = this.policyData.read(this.inbuf)) == -1) {
                        this.inbufPos = -1;
                        this.endOfFile = true;
                        break;
                    }
                    this.inbufPos = 0;
                }
            } while (this.inbuf[this.inbufPos++] != '\n');
        }
        
        private void findEndOfComment() throws IOException {
            int n = 0;
            while (true) {
                if (this.inbufPos == this.inbufCount) {
                    if ((this.inbufCount = this.policyData.read(this.inbuf)) == -1) {
                        this.inbufPos = -1;
                        this.endOfFile = true;
                        break;
                    }
                    this.inbufPos = 0;
                }
                final char c = this.inbuf[this.inbufPos++];
                if (c == '/' && n == 42) {
                    break;
                }
                n = c;
            }
        }
        
        boolean isAtEOF() {
            return this.endOfFile;
        }
        
        int nextToken() {
            int n = 0;
            int n2 = 32;
            int n3 = 0;
            try {
                while (true) {
                    if (this.inbufPos == this.inbufCount) {
                        if ((this.inbufCount = this.policyData.read(this.inbuf)) == -1) {
                            this.inbufPos = -1;
                            this.endOfFile = true;
                            break;
                        }
                        this.inbufPos = 0;
                    }
                    char cval = this.inbuf[this.inbufPos++];
                    if (cval == '\n' || cval == '\r' || cval == '\t') {
                        cval = ' ';
                    }
                    if (cval == '\\' && n2 == 92) {
                        n2 = 32;
                    }
                    else {
                        if (n != 0) {
                            if (cval == '\"' && n2 != 92) {
                                break;
                            }
                        }
                        else if (cval == ' ') {
                            if (n3 == 0) {
                                continue;
                            }
                            break;
                        }
                        else if (cval == ';' || cval == ',' || cval == '{' || cval == '}') {
                            if (n3 == 0) {
                                this.cval = cval;
                                return 0;
                            }
                            --this.inbufPos;
                            break;
                        }
                        else if (cval == '\"' && n2 != 92) {
                            if (n3 > 0) {
                                --this.inbufPos;
                                break;
                            }
                            n = 1;
                            continue;
                        }
                        else {
                            if (cval == '/' && n2 == 47) {
                                n3 = 0;
                                this.ignoreToEOL();
                                n2 = 32;
                                continue;
                            }
                            if (cval == '*' && n2 == 47) {
                                --n3;
                                n2 = cval;
                                this.findEndOfComment();
                                continue;
                            }
                        }
                        if (n3 == this.buf.length) {
                            final char[] buf = new char[this.buf.length << 1];
                            System.arraycopy(this.buf, 0, buf, 0, n3);
                            this.buf = buf;
                        }
                        this.buf[n3++] = cval;
                        n2 = cval;
                    }
                }
            }
            catch (final IOException ex) {
                this.endOfFile = true;
            }
            this.sval = new String(this.buf, 0, n3);
            if (n != 0) {
                return 2;
            }
            return 1;
        }
        
        void skipTokens(final char c) {
            while (!this.endOfFile && (this.nextToken() != 0 || this.cval != c)) {}
        }
    }
}
