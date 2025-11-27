package com.example.bits_pilani_helloword;
import android.view.View;
import android.widget.Button;
import android.widget.TextView;
import android.webkit.WebView;

import android.view.Menu;
import android.view.MenuItem;
import android.support.v7.app.AppCompatActivity;
import android.os.Bundle;
import android.webkit.WebSettings;
import android.webkit.WebView;
import android.webkit.WebViewClient;
import android.net.Uri;
import android.content.Intent;

public class MainActivity extends AppCompatActivity {
//    TextView textView;
    WebView webview;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        Button button = (Button) findViewById(R.id.reload_btn);
        super.onCreate(savedInstanceState);
        setContentView(R.layout.activity_main);
        webview = (WebView) findViewById(R.id.webview);
        webView();
        button.setOnClickListener(new View.OnClickListener() {
            public void onClick(View v) {
                //webview.loadUrl( "javascript:window.location.reload( true )" );
                webview.loadUrl("http://192.168.1.9");
            }
        });
    }
        private void webView(){
            //Habilitar JavaScript (Videos youtube)
            webview.getSettings().setJavaScriptEnabled(true);

            //Handling Page Navigation
            webview.setWebViewClient(new MyWebViewClient());

            //Load a URL on WebView
           // webview.loadUrl("http://192.168.1.9");
        }

        // Metodo Navigating web page history
        @Override public void onBackPressed() {
            if(webview.canGoBack()) {
                webview.goBack();
            } else {
                super.onBackPressed();
            }
        }

        // Subclase WebViewClient() para Handling Page Navigation
        private class MyWebViewClient extends WebViewClient {
            @Override
            public boolean shouldOverrideUrlLoading(WebView view, String url) {
                if (Uri.parse(url).getHost().equals("stackoverflow.com")) { //Force to open the url in WEBVIEW
                    return false;
                }
                Intent intent = new Intent(Intent.ACTION_VIEW, Uri.parse(url));
                startActivity(intent);
                return true;
            }
        }

    }

