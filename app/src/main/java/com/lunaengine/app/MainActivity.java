package com.lunaengine.app;

import android.app.Activity;
import android.content.Intent;
import android.net.Uri;
import android.os.Bundle;
import android.view.Gravity;
import android.view.WindowManager;
import android.widget.Button;
import android.widget.FrameLayout;
import android.widget.Toast;

import java.io.File;

public class MainActivity extends Activity {
    private static final int PICK_LUNA = 4102;
    private LunaSurface lunaSurface;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        getWindow().addFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);

        FrameLayout layout = new FrameLayout(this);
        lunaSurface = new LunaSurface(this);
        layout.addView(lunaSurface, new FrameLayout.LayoutParams(
                FrameLayout.LayoutParams.MATCH_PARENT, FrameLayout.LayoutParams.MATCH_PARENT));

        Button open = new Button(this);
        open.setText("ABRIR JUEGO .LUNA");
        FrameLayout.LayoutParams buttonParams = new FrameLayout.LayoutParams(
                FrameLayout.LayoutParams.WRAP_CONTENT, FrameLayout.LayoutParams.WRAP_CONTENT,
                Gravity.TOP | Gravity.END);
        buttonParams.setMargins(12, 12, 12, 12);
        layout.addView(open, buttonParams);
        open.setOnClickListener(v -> pickGame());

        setContentView(layout);
    }

    private void pickGame() {
        Intent intent = new Intent(Intent.ACTION_OPEN_DOCUMENT);
        intent.addCategory(Intent.CATEGORY_OPENABLE);
        intent.setType("*/*");
        startActivityForResult(intent, PICK_LUNA);
    }

    @Override
    protected void onActivityResult(int requestCode, int resultCode, Intent data) {
        super.onActivityResult(requestCode, resultCode, data);
        if (requestCode != PICK_LUNA || resultCode != RESULT_OK || data == null || data.getData() == null) return;
        Uri uri = data.getData();
        Toast.makeText(this, "Cargando juego...", Toast.LENGTH_SHORT).show();
        new Thread(() -> {
            try {
                File game = LunaPackage.install(this, uri);
                runOnUiThread(() -> {
                    lunaSurface.openGame(game.getAbsolutePath());
                    Toast.makeText(this, "Paquete .luna abierto", Toast.LENGTH_SHORT).show();
                });
            } catch (Exception error) {
                runOnUiThread(() -> Toast.makeText(this,
                        "No se pudo abrir: " + error.getMessage(), Toast.LENGTH_LONG).show());
            }
        }, "LUNA2D-PackageLoader").start();
    }
}
