import java.io.ByteArrayInputStream;
import java.io.ByteArrayOutputStream;
import java.io.File;
import java.io.FileOutputStream;
import java.io.InputStream;
import java.util.Enumeration;
import java.util.zip.Adler32;
import java.util.zip.CRC32;
import java.util.zip.Deflater;
import java.util.zip.DeflaterOutputStream;
import java.util.zip.InflaterInputStream;
import java.util.zip.ZipEntry;
import java.util.zip.ZipFile;
import java.util.zip.ZipInputStream;
import java.util.zip.ZipOutputStream;

public class Zip {
    static byte[] data() {
        StringBuffer sb = new StringBuffer();
        for (int i = 0; i < 3000; i++) sb.append("line ").append(i % 97).append(' ').append(i * 31 % 1000).append('\n');
        return sb.toString().getBytes();
    }

    static byte[] readAll(InputStream in) throws Exception {
        ByteArrayOutputStream bo = new ByteArrayOutputStream();
        byte[] b = new byte[777];
        int n;
        while ((n = in.read(b)) > 0) bo.write(b, 0, n);
        return bo.toByteArray();
    }

    public static void main(String[] args) throws Exception {
        byte[] d = data();
        CRC32 crc = new CRC32();
        crc.update(d);
        crc.update(7);
        Adler32 ad = new Adler32();
        ad.update(d, 5, 1000);
        System.out.println("sums " + d.length + " " + crc.getValue() + " " + ad.getValue());

        ByteArrayOutputStream bo = new ByteArrayOutputStream();
        DeflaterOutputStream dout = new DeflaterOutputStream(bo, new Deflater(9));
        dout.write(d);
        dout.close();
        byte[] packed = bo.toByteArray();
        byte[] back = readAll(new InflaterInputStream(new ByteArrayInputStream(packed)));
        System.out.println("deflate " + (packed.length < d.length / 4) + " " + java.util.Arrays.equals(d, back));

        File f = new File("zip-test.zip");
        ZipOutputStream zo = new ZipOutputStream(new FileOutputStream(f));
        zo.putNextEntry(new ZipEntry("dir/"));
        zo.closeEntry();
        zo.putNextEntry(new ZipEntry("dir/a.txt"));
        zo.write(d);
        zo.closeEntry();
        ZipEntry st = new ZipEntry("b.bin");
        st.setMethod(ZipEntry.STORED);
        st.setSize(5);
        st.setCompressedSize(5);
        CRC32 c5 = new CRC32();
        c5.update(new byte[] {1, 2, 3, 4, 5});
        st.setCrc(c5.getValue());
        zo.putNextEntry(st);
        zo.write(new byte[] {1, 2, 3, 4, 5});
        zo.closeEntry();
        zo.close();

        ZipFile zf = new ZipFile(f);
        for (Enumeration e = zf.entries(); e.hasMoreElements();) {
            ZipEntry ze = (ZipEntry) e.nextElement();
            System.out.println(ze.getName() + " " + ze.getSize() + " " + ze.getMethod() + " " + ze.isDirectory());
        }
        System.out.println(zf.size() + " " + (zf.getEntry("dir") != null) + " " + (zf.getEntry("nope") == null));
        byte[] a = readAll(zf.getInputStream(zf.getEntry("dir/a.txt")));
        byte[] b = readAll(zf.getInputStream(zf.getEntry("b.bin")));
        System.out.println("entries " + java.util.Arrays.equals(a, d) + " " + b.length + " " + b[4]);
        zf.close();

        ZipInputStream zi = new ZipInputStream(new java.io.FileInputStream(f));
        ZipEntry ze;
        int total = 0;
        while ((ze = zi.getNextEntry()) != null) total += readAll(zi).length;
        zi.close();
        System.out.println("stream " + total);
        f.delete();
    }
}
