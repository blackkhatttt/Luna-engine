package com.lunaengine.app;

import android.content.Context;
import android.view.SurfaceHolder;
import android.view.SurfaceView;
import android.view.Surface;
import android.content.res.AssetManager;

public final class LunaSurface extends SurfaceView implements SurfaceHolder.Callback, Runnable {
    private Thread loop;
    private volatile boolean running;
    private boolean started;
    public LunaSurface(Context context) {
        super(context);
        getHolder().addCallback(this);
        setFocusable(true);
    }
    private static native boolean nativeStart(Surface surface, AssetManager assets);
    private static native void nativeFrame(float dt);
    private static native void nativeStop();
    static { System.loadLibrary("luna_runtime"); }

    @Override public void surfaceCreated(SurfaceHolder holder) {
        started = nativeStart(holder.getSurface(), getContext().getAssets());
        if (started) { running=true; loop=new Thread(this,"LUNA2D-Loop"); loop.start(); }
    }
    @Override public void surfaceChanged(SurfaceHolder holder,int format,int width,int height) {}
    @Override public void surfaceDestroyed(SurfaceHolder holder) {
        running=false;
        if(loop!=null) { try { loop.join(); } catch(InterruptedException ignored) {} }
        nativeStop(); started=false;
    }
    @Override public void run() {
        long previous=System.nanoTime();
        while(running) {
            long now=System.nanoTime();
            float dt=Math.min((now-previous)/1_000_000_000.0f,0.1f);
            previous=now;
            nativeFrame(dt);
            try { Thread.sleep(16); } catch(InterruptedException ignored) {}
        }
    }
}
