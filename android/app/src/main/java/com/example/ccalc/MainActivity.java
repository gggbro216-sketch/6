package com.example.ccalc;

import android.os.Bundle;
import android.webkit.WebView;
import android.webkit.WebViewClient;
import androidx.appcompat.app.AppCompatActivity;

public class MainActivity extends AppCompatActivity {
    static { System.loadLibrary("nativecalc"); }
    public native String evaluate(String expr);

    private WebView webView;
    private String lastResult = "";

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        webView = new WebView(this);
        webView.getSettings().setJavaScriptEnabled(true);
        webView.setWebViewClient(new WebViewClient());
        webView.addJavascriptInterface(new Bridge(), "NativeCalc");
        setContentView(webView);
        webView.loadUrl("file:///android_asset/index.html");
    }

    public class Bridge {
        @android.webkit.JavascriptInterface
        public String eval(final String expr) {
            String r = evaluate(expr);
            lastResult = r;
            return r;
        }
        @android.webkit.JavascriptInterface
        public void set(final String text) {
            runOnUiThread(() -> webView.evaluateJavascript(
                "window.setCalcValue&&window.setCalcValue(" + jsQuote(text) + ")", null));
        }
    }

    private static String jsQuote(String s) {
        if (s == null) return "null";
        return "\"" + s.replace("\\", "\\\\").replace("\"", "\\\"") + "\"";
    }
}
