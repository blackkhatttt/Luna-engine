package com.lunaengine.app;

import android.content.Context;
import android.view.Surface;
import android.view.SurfaceHolder;
import android.view.SurfaceView;
import android.content.res.AssetManager;

public final class LunaSurface extends SurfaceView implements SurfaceHolder.Callback, Runnable {
    private Thread loop;
    private volatile boolean running;
    private String gameDirectory;

    public LunaSurface(Context context) {
        super(context);
        getHolder().addCallback(this);
        setFocusable(true);
    }

    private static native boolean nativeStart(Surface surface, AssetManager assets, String gameDirectory);
    private static native void nativeFrame(float dt);
    private static native void nativeStop();
    static { System.loadLibrary("luna_runtime"); }

    @Override public synchronized void surfaceCreated(SurfaceHolder holder) {
        startRuntime(holder.getSurface());
    }

    private synchronized void startRuntime(Surface surface) {
        if (!nativeStart(surface, getContext().getAssets(), gameDirectory)) return;
        running = true;
        loop = new Thread(this, "LUNA2D-Loop");
        loop.start();
    }

    public synchronized void openGame(String directory) {
        gameDirectory = directory;
        if (!getHolder().getSurface().isValid()) return;
        stopRuntime();
        startRuntime(getHolder().getSurface());
    }

    private synchronized void stopRuntime() {
        running = false;
        Thread old = loop;
        loop = null;
        if (old != null && old != Thread.currentThread()) {
            try { old.join(); } catch (InterruptedException e) { Thread.currentThread().interrupt(); }
        }
        nativeStop();
    }

    @Override public void surfaceChanged(SurfaceHolder holder, int format, int width, int height) {}

    @Override public synchronized void surfaceDestroyed(SurfaceHolder holder) {
        stopRuntime();
    }

    @Override public void run() {
        long previous = System.nanoTime();
        while (running) {
            long now = System.nanoTime();
            float dt = Math.min((now - previous) / 1_000_000_000.0f, 0.1f);
            previous = now;
            nativeFrame(dt);
            try { Thread.sleep(16); } catch (InterruptedException ignored) { Thread.currentThread().interrupt(); }
        }
    }
}
