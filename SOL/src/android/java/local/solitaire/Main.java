package local.solitaire;

import android.app.Activity;
import android.os.Bundle;
import android.view.KeyEvent;
import android.view.View;
import android.webkit.JavascriptInterface;
import android.webkit.WebResourceRequest;
import android.webkit.WebSettings;
import android.webkit.WebView;
import android.webkit.WebViewClient;

/** Shows the game page and turns gamepad buttons into keys. */
public class Main extends Activity {
    private WebView web;

    @Override protected void onCreate(Bundle state) {
        super.onCreate(state);
        web = new WebView(this);
        web.setBackgroundColor(0xFF008000);
        WebSettings s = web.getSettings();
        s.setJavaScriptEnabled(true);
        s.setDomStorageEnabled(true);
        s.setTextZoom(100);
        web.setOverScrollMode(View.OVER_SCROLL_NEVER);
        web.setHapticFeedbackEnabled(false);
        web.addJavascriptInterface(new Object() {
            @JavascriptInterface public void exit() { runOnUiThread(() -> finishAndRemoveTask()); }
        }, "Android");
        web.setWebViewClient(new WebViewClient() {
            @Override public boolean shouldOverrideUrlLoading(WebView v, WebResourceRequest r) { return true; }
        });
        setContentView(web);
        web.loadUrl("file:///android_asset/Solitaire.html");
    }

    @Override public void onWindowFocusChanged(boolean focus) {
        super.onWindowFocusChanged(focus);
        if (focus) getWindow().getDecorView().setSystemUiVisibility(View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY
                | View.SYSTEM_UI_FLAG_FULLSCREEN | View.SYSTEM_UI_FLAG_HIDE_NAVIGATION
                | View.SYSTEM_UI_FLAG_LAYOUT_STABLE | View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN
                | View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION);
    }
    @Override protected void onPause() { super.onPause(); web.onPause(); }
    @Override protected void onResume() { super.onResume(); web.onResume(); }
    @Override protected void onDestroy() { web.destroy(); super.onDestroy(); }

    private static String script(int code, boolean shift) {
        switch (code) {
        case KeyEvent.KEYCODE_DPAD_LEFT:  return "solKey('ArrowLeft'," + shift + ")";
        case KeyEvent.KEYCODE_DPAD_RIGHT: return "solKey('ArrowRight'," + shift + ")";
        case KeyEvent.KEYCODE_DPAD_UP:    return "solKey('ArrowUp')";
        case KeyEvent.KEYCODE_DPAD_DOWN:  return "solKey('ArrowDown')";
        case KeyEvent.KEYCODE_DPAD_CENTER:
        case KeyEvent.KEYCODE_BUTTON_A:   return "solKey('Enter')";
        case KeyEvent.KEYCODE_BUTTON_B:   return "solKey('Escape')";
        case KeyEvent.KEYCODE_BUTTON_X:   return "solCommand('undo')";
        case KeyEvent.KEYCODE_BUTTON_Y:   return "solCommand('deck')";
        case KeyEvent.KEYCODE_BUTTON_L1:  return "solKey('Tab',true)";
        case KeyEvent.KEYCODE_BUTTON_R1:  return "solKey('Tab',false)";
        case KeyEvent.KEYCODE_MENU:
        case KeyEvent.KEYCODE_BUTTON_START: return "solCommand('menu')";
        }
        return null;
    }
    @Override public boolean dispatchKeyEvent(KeyEvent e) {
        int code = e.getKeyCode();
        if (code == KeyEvent.KEYCODE_BACK) {        /* also covers B on pads that send Back */
            if (e.getAction() == KeyEvent.ACTION_UP && !e.isCanceled())
                web.evaluateJavascript("window.solBack?solBack():false", r -> { if (!"true".equals(r)) moveTaskToBack(true); });
            return true;
        }
        String js = script(code, e.isShiftPressed());
        if (js == null) return super.dispatchKeyEvent(e);
        boolean arrow = code >= KeyEvent.KEYCODE_DPAD_UP && code <= KeyEvent.KEYCODE_DPAD_RIGHT;
        if (e.getAction() == KeyEvent.ACTION_DOWN && (arrow || e.getRepeatCount() == 0))
            web.evaluateJavascript("window.solKey&&" + js, null);
        return true;
    }
}
