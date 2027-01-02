package de.audi.tghu.hmi.view;

import java.io.ByteArrayInputStream;
import java.io.ByteArrayOutputStream;
import java.io.FileInputStream;
import java.io.InputStream;
import java.util.zip.CRC32;
import java.util.zip.Deflater;
import java.util.zip.Inflater;

/**
 * Pure Java 1.4 in-memory PNG adapter for Stock 2009 Audi MMI Light Theme.
 * Converts dark-metallic graphite chrome (curved wings, fishcan borders, dials)
 * into brushed Audi aluminum silver and white monochrome icons into crisp dark
 * ink, while preserving 100% of Audi's Red, Orange, Green, and Blue glowing
 * accents. Runs once per image on load and caches in ImageLoader's bitmapCache.
 */
public final class PngLightAdapter {
    private static final byte[] PNG_SIG = new byte[]{(byte)137, 80, 78, 71, 13, 10, 26, 10};

    private PngLightAdapter() {
    }

    public static InputStream adaptFile(String path) {
        if (path == null) {
            return null;
        }
        // Skip QR code and large photographic splash/car renders if needed
        if (path.indexOf("endgame-qr") >= 0) {
            return null;
        }
        try {
            byte[] raw = readFile(path);
            if (raw == null || raw.length < 33) {
                return null;
            }
            for (int i = 0; i < 8; ++i) {
                if (raw[i] != PNG_SIG[i]) {
                    return null;
                }
            }
            byte[] adapted = transformPng(raw);
            if (adapted != null) {
                return new ByteArrayInputStream(adapted);
            }
        } catch (Throwable t) {
            // Safe fallback to original PNG file on any unexpected format
        }
        return null;
    }

    private static byte[] readFile(String path) throws Exception {
        FileInputStream fis = new FileInputStream(path);
        try {
            ByteArrayOutputStream baos = new ByteArrayOutputStream(8192);
            byte[] buf = new byte[4096];
            int n;
            while ((n = fis.read(buf)) > 0) {
                baos.write(buf, 0, n);
            }
            return baos.toByteArray();
        } finally {
            fis.close();
        }
    }

    private static int readInt(byte[] b, int off) {
        return ((b[off] & 0xFF) << 24) | ((b[off + 1] & 0xFF) << 16)
                | ((b[off + 2] & 0xFF) << 8) | (b[off + 3] & 0xFF);
    }

    private static void writeInt(ByteArrayOutputStream out, int v) {
        out.write((v >>> 24) & 0xFF);
        out.write((v >>> 16) & 0xFF);
        out.write((v >>> 8) & 0xFF);
        out.write(v & 0xFF);
    }

    private static void writeChunk(ByteArrayOutputStream out, byte[] type, byte[] data, int off, int len) {
        writeInt(out, len);
        out.write(type, 0, 4);
        if (len > 0) {
            out.write(data, off, len);
        }
        CRC32 crc = new CRC32();
        crc.update(type, 0, 4);
        if (len > 0) {
            crc.update(data, off, len);
        }
        writeInt(out, (int) crc.getValue());
    }

    private static byte[] transformPng(byte[] raw) throws Exception {
        int pos = 8;
        int width = 0, height = 0, bitDepth = 0, colorType = 0, interlace = 0;
        byte[] ihdrData = null;
        ByteArrayOutputStream idatStream = new ByteArrayOutputStream(raw.length);

        while (pos + 12 <= raw.length) {
            int len = readInt(raw, pos);
            int typeOff = pos + 4;
            int dataOff = pos + 8;
            if (len < 0 || dataOff + len + 4 > raw.length) {
                return null;
            }
            if (raw[typeOff] == 'I' && raw[typeOff + 1] == 'H' && raw[typeOff + 2] == 'D' && raw[typeOff + 3] == 'R') {
                if (len != 13) return null;
                width = readInt(raw, dataOff);
                height = readInt(raw, dataOff + 4);
                bitDepth = raw[dataOff + 8] & 0xFF;
                colorType = raw[dataOff + 9] & 0xFF;
                interlace = raw[dataOff + 12] & 0xFF;
                ihdrData = new byte[13];
                System.arraycopy(raw, dataOff, ihdrData, 0, 13);
            } else if (raw[typeOff] == 'I' && raw[typeOff + 1] == 'D' && raw[typeOff + 2] == 'A' && raw[typeOff + 3] == 'T') {
                idatStream.write(raw, dataOff, len);
            } else if (raw[typeOff] == 'I' && raw[typeOff + 1] == 'E' && raw[typeOff + 2] == 'N' && raw[typeOff + 3] == 'D') {
                break;
            }
            pos = dataOff + len + 4;
        }

        // Only handle non-interlaced 8-bit RGB (2) and RGBA (6)
        if (ihdrData == null || bitDepth != 8 || interlace != 0 || (colorType != 6 && colorType != 2)) {
            return null;
        }
        // Skip oversized full-screen bitmaps (>600px wide AND >360px tall, e.g. splash)
        if (width > 640 && height > 360) {
            return null;
        }

        int bpp = (colorType == 6) ? 4 : 3;
        int stride = width * bpp;
        int expectedLen = height * (stride + 1);

        byte[] comp = idatStream.toByteArray();
        Inflater inf = new Inflater();
        inf.setInput(comp);
        byte[] scan = new byte[expectedLen];
        int total = 0;
        while (total < expectedLen && !inf.finished()) {
            int n = inf.inflate(scan, total, expectedLen - total);
            if (n <= 0) break;
            total += n;
        }
        inf.end();
        if (total != expectedLen) {
            return null;
        }

        // Unfilter all scanlines in place into pixels[]
        byte[] pixels = new byte[height * stride];
        for (int y = 0; y < height; ++y) {
            int f = scan[y * (stride + 1)] & 0xFF;
            int srcOff = y * (stride + 1) + 1;
            int dstOff = y * stride;
            int prevOff = (y - 1) * stride;
            for (int x = 0; x < stride; ++x) {
                int rawB = scan[srcOff + x] & 0xFF;
                int a = (x >= bpp) ? (pixels[dstOff + x - bpp] & 0xFF) : 0;
                int b = (y > 0) ? (pixels[prevOff + x] & 0xFF) : 0;
                int c = (y > 0 && x >= bpp) ? (pixels[prevOff + x - bpp] & 0xFF) : 0;
                int val;
                if (f == 0) {
                    val = rawB;
                } else if (f == 1) {
                    val = (rawB + a) & 0xFF;
                } else if (f == 2) {
                    val = (rawB + b) & 0xFF;
                } else if (f == 3) {
                    val = (rawB + ((a + b) >> 1)) & 0xFF;
                } else if (f == 4) {
                    int p = a + b - c;
                    int pa = Math.abs(p - a);
                    int pb = Math.abs(p - b);
                    int pc = Math.abs(p - c);
                    int pr = (pa <= pb && pa <= pc) ? a : ((pb <= pc) ? b : c);
                    val = (rawB + pr) & 0xFF;
                } else {
                    return null;
                }
                pixels[dstOff + x] = (byte) val;
            }
        }

        // Transform pixels for Stock 2009 Daylight Silver/White theme:
        // Both the 4 curved side-wing housings AND their softkey lamp cutouts use this exact
        // brushed-aluminum curve so all 4 wing buttons turn light silver with zero seam!
        // - Achromatic/metallic graphite pixels -> brushed Audi aluminum silver / dark ink
        // - Colored glowing pixels (Red/Orange/Green/Blue arcs & icons) -> hue preserved!
        int totalPx = width * height;
        for (int i = 0; i < totalPx; ++i) {
            int pOff = i * bpp;
            if (bpp == 4 && (pixels[pOff + 3] & 0xFF) == 0) {
                continue;
            }
            int r = pixels[pOff] & 0xFF;
            int g = pixels[pOff + 1] & 0xFF;
            int b = pixels[pOff + 2] & 0xFF;

            int max = Math.max(r, Math.max(g, b));
            int min = Math.min(r, Math.min(g, b));
            int chroma = max - min;

            if (chroma <= 28) {
                int lum = (r * 77 + g * 150 + b * 29) >> 8;
                // Smooth brushed-aluminum inversion:
                // 0 (black/dark wing) -> 242 (pearl silver)
                // 45 (graphite wing) -> 204 (brushed Audi aluminum)
                // 128 (bevel highlight) -> 134 (silver bevel)
                // 255 (white icon/arrow) -> 22 (crisp obsidian ink)
                int nl = 242 - (lum * 220) / 255;
                int nr = nl + (r - lum) / 2;
                int ng = nl + (g - lum) / 2;
                int nb = nl + (b - lum) / 2 + 2; // subtle cool aluminum tint
                if (nr < 0) nr = 0; else if (nr > 255) nr = 255;
                if (ng < 0) ng = 0; else if (ng > 255) ng = 255;
                if (nb < 0) nb = 0; else if (nb > 255) nb = 255;
                pixels[pOff] = (byte) nr;
                pixels[pOff + 1] = (byte) ng;
                pixels[pOff + 2] = (byte) nb;
            } else {
                // Colored pixel: preserve Audi Red/Orange/Green/Blue hue!
                // - Dark burgundy/amber/emerald/navy fills (e.g. focused ComboBox/Timer boxes)
                //   are lifted into a crisp daylight pastel tint so black ink on top is ultra-legible.
                // - Vivid glowing accents (max >= 175: wing LED arcs, red shock, green tires) stay vivid!
                int lum = (r * 77 + g * 150 + b * 29) >> 8;
                if (lum < 95 && max < 175) {
                    int nr = 198 + (r * 52) / 175;
                    int ng = 194 + (g * 52) / 175;
                    int nb = 196 + (b * 52) / 175;
                    if (nr > 250) nr = 250;
                    if (ng > 246) ng = 246;
                    if (nb > 248) nb = 248;
                    pixels[pOff] = (byte) nr;
                    pixels[pOff + 1] = (byte) ng;
                    pixels[pOff + 2] = (byte) nb;
                } else if (lum > 140) {
                    pixels[pOff] = (byte) ((r * 86) / 100);
                    pixels[pOff + 1] = (byte) ((g * 82) / 100);
                    pixels[pOff + 2] = (byte) ((b * 82) / 100);
                }
            }
        }

        // Re-encode with filter type 0 (fast on SH-4A, Z_BEST_SPEED)
        byte[] outScan = new byte[expectedLen];
        for (int y = 0; y < height; ++y) {
            outScan[y * (stride + 1)] = 0;
            System.arraycopy(pixels, y * stride, outScan, y * (stride + 1) + 1, stride);
        }

        Deflater def = new Deflater(Deflater.BEST_SPEED);
        def.setInput(outScan);
        def.finish();
        ByteArrayOutputStream defOut = new ByteArrayOutputStream(raw.length);
        byte[] dbuf = new byte[4096];
        while (!def.finished()) {
            int n = def.deflate(dbuf);
            if (n > 0) defOut.write(dbuf, 0, n);
        }
        def.end();
        byte[] newIdat = defOut.toByteArray();

        ByteArrayOutputStream pngOut = new ByteArrayOutputStream(newIdat.length + 64);
        pngOut.write(PNG_SIG, 0, 8);
        writeChunk(pngOut, new byte[]{'I', 'H', 'D', 'R'}, ihdrData, 0, 13);
        writeChunk(pngOut, new byte[]{'I', 'D', 'A', 'T'}, newIdat, 0, newIdat.length);
        writeChunk(pngOut, new byte[]{'I', 'E', 'N', 'D'}, new byte[0], 0, 0);
        return pngOut.toByteArray();
    }
}
