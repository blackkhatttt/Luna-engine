package com.lunaengine.app;

import android.content.Context;
import android.net.Uri;

import java.io.File;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.util.zip.ZipEntry;
import java.util.zip.ZipInputStream;

public final class LunaPackage {
    private static final long MAX_ARCHIVE_BYTES = 64L * 1024L * 1024L;
    private static final long MAX_EXPANDED_BYTES = 128L * 1024L * 1024L;
    private static final int MAX_ENTRIES = 2000;

    private LunaPackage() {}

    public static File install(Context context, Uri uri) throws IOException {
        File root = new File(context.getCacheDir(), "luna_game");
        deleteTree(root);
        if (!root.mkdirs() && !root.isDirectory()) throw new IOException("No se pudo crear la carpeta del juego.");

        long expanded = 0;
        int entries = 0;
        boolean hasMain = false;
        byte[] buffer = new byte[16 * 1024];

        try (InputStream raw = context.getContentResolver().openInputStream(uri)) {
            if (raw == null) throw new IOException("No se pudo leer el archivo.");
            CountingInputStream counted = new CountingInputStream(raw, MAX_ARCHIVE_BYTES);
            try (ZipInputStream zip = new ZipInputStream(counted)) {
                ZipEntry entry;
                while ((entry = zip.getNextEntry()) != null) {
                    if (++entries > MAX_ENTRIES) throw new IOException("El paquete contiene demasiados archivos.");
                    String name = entry.getName();
                    validateEntryName(name);
                    File out = new File(root, name);
                    String rootPath = root.getCanonicalPath() + File.separator;
                    String outPath = out.getCanonicalPath();
                    if (!outPath.equals(root.getCanonicalPath()) && !outPath.startsWith(rootPath))
                        throw new IOException("Ruta no permitida dentro del paquete.");

                    if (entry.isDirectory()) {
                        if (!out.exists() && !out.mkdirs()) throw new IOException("No se pudo crear una carpeta.");
                    } else {
                        File parent = out.getParentFile();
                        if (parent != null && !parent.exists() && !parent.mkdirs())
                            throw new IOException("No se pudo crear una carpeta.");
                        try (FileOutputStream file = new FileOutputStream(out)) {
                            int read;
                            while ((read = zip.read(buffer)) != -1) {
                                expanded += read;
                                if (expanded > MAX_EXPANDED_BYTES) throw new IOException("El paquete supera el límite de extracción.");
                                file.write(buffer, 0, read);
                            }
                        }
                        if ("main.lua".equals(name)) hasMain = true;
                    }
                    zip.closeEntry();
                }
            }
        } catch (IOException error) {
            deleteTree(root);
            throw error;
        }

        if (!hasMain) {
            deleteTree(root);
            throw new IOException("El archivo .luna debe contener main.lua en la raíz.");
        }
        return root;
    }

    private static void validateEntryName(String name) throws IOException {
        if (name == null || name.isEmpty() || name.startsWith("/") ||
            name.indexOf('\\') >= 0 || name.indexOf(':') >= 0) {
            throw new IOException("El paquete contiene una ruta no válida.");
        }
        String[] parts = name.split("/");
        for (String part : parts) {
            if ("..".equals(part) || ".".equals(part) || part.isEmpty())
                throw new IOException("El paquete contiene una ruta no permitida.");
        }
    }

    private static void deleteTree(File file) {
        if (file == null || !file.exists()) return;
        if (file.isDirectory()) {
            File[] children = file.listFiles();
            if (children != null) for (File child : children) deleteTree(child);
        }
        file.delete();
    }

    private static final class CountingInputStream extends java.io.FilterInputStream {
        private final long limit;
        private long count;
        CountingInputStream(InputStream input, long limit) { super(input); this.limit = limit; }
        @Override public int read() throws IOException {
            int value = super.read();
            if (value != -1 && ++count > limit) throw new IOException("El archivo .luna supera 64 MB.");
            return value;
        }
        @Override public int read(byte[] b, int off, int len) throws IOException {
            int read = super.read(b, off, len);
            if (read > 0) {
                count += read;
                if (count > limit) throw new IOException("El archivo .luna supera 64 MB.");
            }
            return read;
        }
    }
}
