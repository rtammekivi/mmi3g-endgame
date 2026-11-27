// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.development.jobs;

import java.io.InputStream;
import java.security.MessageDigest;
import de.audi.crypto.CryptoException;
import java.io.ByteArrayOutputStream;
import java.io.ByteArrayInputStream;
import de.audi.crypto.CipherParameters;
import de.audi.crypto.KeyParameter;
import de.audi.crypto.PaddedBufferedBlockCipher;
import de.audi.crypto.BlockCipher;
import de.audi.crypto.CBCBlockCipher;
import de.audi.crypto.AESEngine;
import de.audi.crypto.PKCS1Encoding;
import de.audi.crypto.RSAEngine;
import de.audi.crypto.RSAKeyParameters;
import java.text.MessageFormat;
import java.security.NoSuchProviderException;
import java.security.NoSuchAlgorithmException;
import java.security.SignatureException;
import java.security.InvalidKeyException;
import java.io.IOException;
import java.util.Iterator;
import java.util.zip.ZipEntry;
import java.util.Map;
import java.util.HashMap;
import java.util.ArrayList;
import java.util.zip.ZipFile;
import java.math.BigInteger;
import de.audi.tghu.development.jobs.Base64;
import de.audi.tghu.development.jobs.JobRunner;
import de.audi.tghu.development.jobs.SignedContent;
import de.audi.tghu.development.jobs.SignerInfo;

public class SignatureBlockProcessor
{
    static final String RSA_MODULUS = "AI2fepz64ZbVLru5KITtZkPSwHu0RDuAGDhhGhdxdtjlGLnKXhy5Ar24z/fvOE6ZS3rA4sySFfenX3VV9CGtf1+sXnMtHRnPOPJptuThVgnNgoyPcSayRyiec2M9OC5zy1MK5HRUEP+8LMJxTt89BgAe5MgVI7M+Pmq2sVhlNHvd";
    static final BigInteger RSA_PUBLIC_EXP;
    public static final String SHA1_STR = "SHA1";
    public static final String MD5_STR = "MD5";
    public static final String META_INF_MANIFEST_MF = "META-INF/MANIFEST.MF";
    public static final String META_INF_MANIFEST_SF = "META-INF/MANIFEST.SF";
    public static final String MF_ENTRY_NEWLN_NAME = "\nName: ";
    public static final String MF_ENTRY_NAME = "Name: ";
    public static final String MF_DIGEST_PART = "-Digest: ";
    public static final String digestManifestSearch = "-Digest-Manifest: ";
    public static final int digestManifestSearchLen;
    private JobRunner runner;
    private final ZipFile signedBundle;
    private ArrayList signerInfos;
    private HashMap contentMDResults;
    private byte[] scramblerKey;
    
    public SignatureBlockProcessor(final JobRunner runner, final ZipFile signedBundle) {
        this.signerInfos = new ArrayList();
        this.contentMDResults = new HashMap();
        this.runner = runner;
        this.signedBundle = signedBundle;
    }
    
    public SignedContent process() throws IOException, InvalidKeyException, SignatureException, NoSuchAlgorithmException, NoSuchProviderException {
        final ZipEntry entry = this.signedBundle.getEntry("META-INF/MANIFEST.MF");
        if (entry == null) {
            return this.createUnsignedContent();
        }
        final ZipEntry entry3 = this.signedBundle.getEntry("META-INF/MANIFEST.SF");
        if (entry3 == null) {
            return this.createUnsignedContent();
        }
        final byte[] manifest = readIntoArray(this.signedBundle, entry);
        this.processSigner(this.signedBundle, manifest, "META-INF/MANIFEST.SF");
        final SignerInfo[] array = (SignerInfo[])this.signerInfos.toArray(new SignerInfo[this.signerInfos.size()]);
        for (Iterator iterator = this.contentMDResults.entrySet().iterator(); iterator.hasNext(); ) {
            final Map.Entry entry2 = (Map.Entry)iterator.next();
            final ArrayList[] array2 = (ArrayList[])entry2.getValue();
            final SignerInfo[] signers = (SignerInfo[])array2[0].toArray(new SignerInfo[array2[0].size()]);
            final byte[][] digests = (byte[][])array2[1].toArray(new byte[array2[1].size()][]);
            entry2.setValue(new Object[] { signers, digests });
        }
        final SignedContent signedContent = new SignedContent(array, this.contentMDResults, this.scramblerKey);
        signedContent.setContent(this.signedBundle);
        return signedContent;
    }
    
    private SignedContent createUnsignedContent() {
        final SignedContent signedContent = new SignedContent(new SignerInfo[0], this.contentMDResults, null);
        signedContent.setContent(this.signedBundle);
        return signedContent;
    }
    
    private void processSigner(ZipFile zipFile, byte[] byArray, String string) throws IOException, SignatureException, InvalidKeyException, NoSuchAlgorithmException, NoSuchProviderException {
        ZipEntry zipEntry = zipFile.getEntry(string);
        byte[] byArray2 = SignatureBlockProcessor.readIntoArray(zipFile, zipEntry);
        byte[] byArray3 = this.decrypt(byArray2, byArray);
        String string2 = SignatureBlockProcessor.getDigAlgFromSF(byArray3);
        if (string2 == null) {
            throw new SignatureException(MessageFormat.format("Error occurs parsing the .SF file to find out the digest algorithm in this jar: {0}", new String[]{zipFile.getName()}));
        }
        this.verifyManifestAndSignatureFile(byArray, byArray3);
        SignerInfo signerInfo = SignerInfo.getSignerInfo(string2);
        this.populateMDResults(byArray3, signerInfo);
        this.signerInfos.add(signerInfo);
    }
    
    private byte[] decrypt(byte[] byteArray, final byte[] array) throws IOException {
        String stripContinuations = new String(array);
        stripContinuations = stripContinuations(stripContinuations);
        int index = stripContinuations.indexOf("SF-Key: ");
        if (index != -1) {
            index += 8;
            this.log("Extracting SF-Key from jar: " + this.signedBundle.getName(), 4);
            final int index2 = stripContinuations.indexOf(10, index);
            final String substring = stripContinuations.substring(index, index2 - 1);
            final byte[] decode = Base64.decode(substring.getBytes());
            final RSAKeyParameters rsaKeyParameters = new RSAKeyParameters(false, new BigInteger(Base64.decode("AI2fepz64ZbVLru5KITtZkPSwHu0RDuAGDhhGhdxdtjlGLnKXhy5Ar24z/fvOE6ZS3rA4sySFfenX3VV9CGtf1+sXnMtHRnPOPJptuThVgnNgoyPcSayRyiec2M9OC5zy1MK5HRUEP+8LMJxTt89BgAe5MgVI7M+Pmq2sVhlNHvd".getBytes())), SignatureBlockProcessor.RSA_PUBLIC_EXP);
            final PKCS1Encoding pkcs1Encoding = new PKCS1Encoding(new RSAEngine());
            pkcs1Encoding.init(false, rsaKeyParameters);
            final byte[] processBlock = pkcs1Encoding.processBlock(decode, 0, decode.length);
            final PaddedBufferedBlockCipher paddedBufferedBlockCipher = new PaddedBufferedBlockCipher(new CBCBlockCipher(new AESEngine()));
            paddedBufferedBlockCipher.init(false, new KeyParameter(processBlock));
            this.scramblerKey = new byte[4];
            System.arraycopy(processBlock, 0, this.scramblerKey, 0, 4);
            final int blockSize = paddedBufferedBlockCipher.getBlockSize();
            final int outputSize = paddedBufferedBlockCipher.getOutputSize(blockSize);
            final byte[] array2 = new byte[blockSize];
            final byte[] array3 = new byte[outputSize];
            final InputStream byteArrayInputStream = new ByteArrayInputStream(byteArray);
            final ByteArrayOutputStream byteArrayOutputStream = new ByteArrayOutputStream(byteArray.length);
            int read;
            int n;
            while ((read = byteArrayInputStream.read(array2, 0, blockSize)) > 0) {
                n = paddedBufferedBlockCipher.processBytes(array2, 0, read, array3, 0);
                if (n > 0) {
                    byteArrayOutputStream.write(array3, 0, n);
                }
            }
            try {
                n = paddedBufferedBlockCipher.doFinal(array3, 0);
                if (n > 0) {
                    byteArrayOutputStream.write(array3, 0, n);
                }
            }
            catch (final CryptoException ex) {
                final SecurityException ex2 = new SecurityException(MessageFormat.format("Either the manifest file or the signature file has been tampered in this jar: {0}", new String[] { this.signedBundle.getName() }));
                this.log(ex2.getMessage(), 0);
                throw ex2;
            }
            byteArrayOutputStream.close();
            this.log("Loaded .SF from jar: " + this.signedBundle.getName(), 4);
            byteArray = byteArrayOutputStream.toByteArray();
        }
        return byteArray;
    }
    
    static synchronized MessageDigest getMessageDigest(final JobRunner jobRunner, final String s) {
        try {
            return MessageDigest.getInstance(s);
        }
        catch (final NoSuchAlgorithmException ex) {
            if (jobRunner != null) {
                jobRunner.log(ex.getMessage(), 0);
            }
            return null;
        }
    }
    
    MessageDigest getMessageDigest(final String s) {
        try {
            return MessageDigest.getInstance(s);
        }
        catch (final NoSuchAlgorithmException ex) {
            if (this.runner != null) {
                this.runner.log(ex.getMessage(), 0);
            }
            return null;
        }
    }
    
    private void populateMDResults(byte[] byArray, SignerInfo signerInfo) throws NoSuchAlgorithmException {
        String string = new String(byArray);
        int n = string.indexOf(MF_ENTRY_NEWLN_NAME);
        int n2 = string.length();
        while (n != -1 && n < n2) {
            int n3 = string.indexOf(MF_ENTRY_NEWLN_NAME, n + 1);
            if (n3 == -1) {
                n3 = string.length();
            }
            String string3 = string.substring(n + 1, n3);
            String string4 = SignatureBlockProcessor.getEntryFileName(string3 = SignatureBlockProcessor.stripContinuations(string3));
            String string2;
            if (string4 != null && (string2 = SignatureBlockProcessor.getDigestLine(string3, signerInfo.getMessageDigestAlgorithm())) != null) {
                String string5 = SignatureBlockProcessor.getDigestAlgorithmFromString(string2);
                if (!string5.equalsIgnoreCase(signerInfo.getMessageDigestAlgorithm())) continue;
                byte[] byArray2 = SignatureBlockProcessor.getDigestResultsList(string2);
                ArrayList[] arrayListArray = (ArrayList[])(Object)this.contentMDResults.get(string4);
                if (arrayListArray == null) {
                    arrayListArray = new ArrayList[2];
                    arrayListArray[0] = new ArrayList();
                    arrayListArray[1] = new ArrayList();
                    this.contentMDResults.put(string4, arrayListArray);
                }
                arrayListArray[0].add(signerInfo);
                arrayListArray[1].add(byArray2);
            }
            n = n3;
        }
    }
    
    private static byte[] getDigestResultsList(String string) {
        byte[] byArray = null;
        if (string != null) {
            String string2 = string;
            int n = string2.indexOf(MF_DIGEST_PART);
            if ((n += MF_DIGEST_PART.length()) >= string2.length()) {
                byArray = null;
            }
            String string3 = string2.substring(n);
            try {
                byArray = Base64.decode(string3.getBytes());
            }
            catch (Throwable throwable) {
                byArray = null;
            }
        }
        return byArray;
    }
    
    private static String getDigestAlgorithmFromString(String string) throws NoSuchAlgorithmException {
        if (string != null) {
            int n = string.indexOf(MF_DIGEST_PART);
            String string2 = string.substring(0, n);
            if (string2.equalsIgnoreCase(MD5_STR)) {
                return MD5_STR;
            }
            if (string2.equalsIgnoreCase(SHA1_STR)) {
                return SHA1_STR;
            }
            throw new NoSuchAlgorithmException(string2 + " digest algorithm is not supported!");
        }
        return null;
    }
    
    private static String getEntryFileName(String string) {
        int n = string.indexOf(MF_ENTRY_NAME);
        if (n == -1) {
            return null;
        }
        int n2 = string.indexOf(10, n);
        if (n2 == -1) {
            return null;
        }
        if (string.charAt(n2 - 1) == '\r') {
            --n2;
        }
        if ((n += MF_ENTRY_NAME.length()) >= n2) {
            return null;
        }
        return string.substring(n, n2);
    }
    
    private static String calculateDigest(final MessageDigest messageDigest, final byte[] array) {
        return new String(Base64.encode(messageDigest.digest(array)));
    }
    
    protected void log(final String s, final int n) {
        if (this.runner != null) {
            this.runner.log(s, n);
        }
    }
    
    private void verifyManifestAndSignatureFile(byte[] byArray, byte[] byArray2) throws SignatureException {
        String string = new String(byArray2);
        int n = (string = SignatureBlockProcessor.stripContinuations(string)).indexOf(digestManifestSearch);
        if (n != -1) {
            int n2 = string.lastIndexOf(10, n);
            String string2 = null;
            if (n2 != -1) {
                String string3 = string.substring(n2 + 1, n);
                if (string3.equalsIgnoreCase(MD5_STR)) {
                    string2 = SignatureBlockProcessor.calculateDigest(this.getMessageDigest(MD5_STR), byArray);
                } else if (string3.equalsIgnoreCase(SHA1_STR)) {
                    string2 = SignatureBlockProcessor.calculateDigest(this.getMessageDigest(SHA1_STR), byArray);
                }
                n += digestManifestSearchLen;
                int n3 = string.indexOf(10, n);
                String string4 = string.substring(n, n3 - 1);
                if (!string4.equals(string2)) {
                    SignatureException signatureException = new SignatureException(MessageFormat.format("Either the manifest file or the signature file has been tampered in this jar: {0}", new String[]{this.signedBundle.getName()}));
                    this.log(signatureException.getMessage(), 0);
                    throw signatureException;
                }
            }
        }
    }
    
    private static String getDigAlgFromSF(byte[] byArray) {
        String string = new String(byArray);
        String string2 = null;
        int n = string.indexOf(MF_ENTRY_NEWLN_NAME);
        int n2 = string.length();
        if (n != -1 && n < n2) {
            int n3 = string.indexOf(MF_ENTRY_NEWLN_NAME, n + 1);
            if (n3 == -1) {
                n3 = string.length();
            }
            string2 = string.substring(n + 1, n3);
            string2 = SignatureBlockProcessor.stripContinuations(string2);
        }
        if (string2 != null) {
            String string3 = SignatureBlockProcessor.getDigestLine(string2, null);
            return SignatureBlockProcessor.getMessageDigestName(string3);
        }
        return null;
    }
    
    private static String getDigestLine(final String s, final String s2) {
        String s3 = null;
        int i = s.indexOf("-Digest: ");
        if (i == -1) {
            return null;
        }
        while (i != -1) {
            final int lastIndex = s.lastIndexOf(10, i);
            if (lastIndex == -1) {
                return null;
            }
            final int index = s.indexOf(10, i);
            if (index == -1) {
                return null;
            }
            int n = index;
            if (s.charAt(n - 1) == '\r') {
                --n;
            }
            final int n2 = lastIndex + 1;
            if (n2 >= n) {
                return null;
            }
            final String substring = s.substring(n2, n);
            final String messageDigestName = getMessageDigestName(substring);
            if (s2 != null && s2.equalsIgnoreCase(messageDigestName)) {
                return substring;
            }
            s3 = substring;
            i = s.indexOf("-Digest: ", index);
        }
        return s3;
    }
    
    private static String getMessageDigestName(final String s) {
        String substring = null;
        if (s != null) {
            final int index = s.indexOf("-Digest: ");
            if (index != -1) {
                substring = s.substring(0, index);
            }
        }
        return substring;
    }
    
    private static String stripContinuations(final String s) {
        if (s.indexOf("\n ") < 0) {
            return s;
        }
        final StringBuffer sb = new StringBuffer(s.length());
        int i = s.indexOf("\n ");
        int n = 0;
        while (i >= 0) {
            sb.append(s.substring(n, i - 1));
            n = i + 2;
            i = ((i + 2 < s.length()) ? s.indexOf("\n ", i + 2) : -1);
        }
        if (n < s.length()) {
            sb.append(s.substring(n));
        }
        return sb.toString();
    }
    
    static byte[] readIntoArray(final ZipFile zipFile, final ZipEntry zipEntry) throws IOException {
        final int n = (int)zipEntry.getSize();
        final InputStream inputStream = zipFile.getInputStream(zipEntry);
        final byte[] array = new byte[n];
        final int fully = readFully(inputStream, array);
        if (fully != n) {
            throw new IOException("Couldn't read all of " + zipEntry.getName() + ": " + fully + " != " + n);
        }
        return array;
    }
    
    private static int readFully(InputStream inputStream, byte[] byArray) throws IOException {
        int n2 = byArray.length;
        int n3 = 0;
        int n;
        while ((n = inputStream.read(byArray, n3, n2)) > 0) {
            n2 -= n;
            n3 += n;
        }
        return n3;
    }
    
    static {
        RSA_PUBLIC_EXP = BigInteger.valueOf(17L);
        digestManifestSearchLen = "-Digest-Manifest: ".length();
    }
}
