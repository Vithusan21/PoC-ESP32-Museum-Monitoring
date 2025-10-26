#include "message.h"

void messageSend(String msg) {

    if ((WiFi.status() == WL_CONNECTED)) {
        HTTPClient http;

        Serial.print("[HTTP] begin...\n");
        String url = String("https://smsapi.free-mobile.fr/sendmsg?user=") + String(USER_ID) + "&pass="+String(USER_PASS)+"&msg="+String(msg);
        http.begin(url);

        Serial.print("[HTTP] GET...\n");       
        int httpCode = http.GET();
     
        if (httpCode > 0) {
            Serial.printf("[HTTP] GET... code: %d\n", httpCode);           
            if (httpCode == HTTP_CODE_OK) {
                String payload = http.getString();
                Serial.println(payload);
            }
        } else {
            Serial.printf("[HTTP] GET... failed, error: %s\n", http.errorToString(httpCode).c_str());
        }
        http.end();
    }
}