import javassist.bytecode.ClassFile;
import javassist.bytecode.InnerClassesAttribute;

import java.io.BufferedReader;
import java.io.ByteArrayInputStream;
import java.io.ByteArrayOutputStream;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.FileOutputStream;
import java.io.FileReader;
import java.io.InputStream;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Enumeration;
import java.util.HashMap;
import java.util.List;
import java.util.Map;
import java.util.zip.ZipEntry;
import java.util.zip.ZipFile;
import java.util.zip.ZipOutputStream;

public class JxeCompact {
    public static void main(String[] args) throws Exception {
        Map<String, List<String>> members = new HashMap<>();
        try (BufferedReader r = new BufferedReader(new FileReader(args[2]))) {
            for (String line; (line = r.readLine()) != null;) {
                String[] f = line.split(" ");
                members.put(f[0], Arrays.asList(f).subList(1, f.length));
            }
        }
        try (ZipFile in = new ZipFile(args[0]); ZipOutputStream out = new ZipOutputStream(new FileOutputStream(args[1]))) {
            for (Enumeration<? extends ZipEntry> e = in.entries(); e.hasMoreElements();) {
                ZipEntry z = e.nextElement();
                if (z.isDirectory() || z.getName().equals("META-INF/JXE.MF") || z.getName().equals("META-INF/MANIFEST.MF")) {
                    continue;
                }
                byte[] data = read(in.getInputStream(z));
                if (z.getName().endsWith(".class")) {
                    ClassFile cf = new ClassFile(new DataInputStream(new ByteArrayInputStream(data)));
                    cf.removeAttribute("EnclosingMethod");
                    reorder(cf, members.get(cf.getName().replace('.', '/')));
                    cf.compact();
                    ByteArrayOutputStream bo = new ByteArrayOutputStream();
                    cf.write(new DataOutputStream(bo));
                    data = bo.toByteArray();
                }
                ZipEntry o = new ZipEntry(z.getName());
                o.setTime(315532800000L);
                out.putNextEntry(o);
                out.write(data);
                out.closeEntry();
            }
        }
    }

    static void reorder(ClassFile cf, List<String> order) {
        InnerClassesAttribute ic = (InnerClassesAttribute) cf.getAttribute(InnerClassesAttribute.tag);
        if (ic == null || order == null) {
            return;
        }
        List<Integer> slots = new ArrayList<>();
        List<int[]> entries = new ArrayList<>();
        for (int i = 0; i < ic.tableLength(); i++) {
            String name = ic.innerClass(i);
            if (name != null && order.contains(name.replace('.', '/'))) {
                slots.add(i);
                entries.add(new int[] {ic.innerClassIndex(i), ic.outerClassIndex(i), ic.innerNameIndex(i), ic.accessFlags(i)});
            }
        }
        entries.sort((a, b) -> Integer.compare(order.indexOf(ic.getConstPool().getClassInfo(a[0]).replace('.', '/')),
                order.indexOf(ic.getConstPool().getClassInfo(b[0]).replace('.', '/'))));
        for (int k = 0; k < slots.size(); k++) {
            int i = slots.get(k);
            int[] e = entries.get(k);
            ic.setInnerClassIndex(i, e[0]);
            ic.setOuterClassIndex(i, e[1]);
            ic.setInnerNameIndex(i, e[2]);
            ic.setAccessFlags(i, e[3]);
        }
    }

    static byte[] read(InputStream in) throws Exception {
        ByteArrayOutputStream b = new ByteArrayOutputStream();
        byte[] buf = new byte[65536];
        for (int n; (n = in.read(buf)) > 0;) {
            b.write(buf, 0, n);
        }
        return b.toByteArray();
    }
}
