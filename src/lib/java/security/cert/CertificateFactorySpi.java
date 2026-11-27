/*
 * Decompiled with CFR 0.152.
 */
package java.security.cert;

import java.io.InputStream;
import java.security.cert.CRL;
import java.security.cert.CRLException;
import java.security.cert.Certificate;
import java.security.cert.CertificateException;
import java.util.Collection;

public abstract class CertificateFactorySpi {
    public abstract Certificate engineGenerateCertificate(InputStream var1) throws CertificateException;

    public abstract Collection engineGenerateCertificates(InputStream var1) throws CertificateException;

    public abstract CRL engineGenerateCRL(InputStream var1) throws CRLException;

    public abstract Collection engineGenerateCRLs(InputStream var1) throws CRLException;
}

