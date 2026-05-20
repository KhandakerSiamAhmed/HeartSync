#include "wifi_manager.h"
#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <WebSocketsClient.h>
#include <ArduinoJson.h>
#include "secrets.h"

namespace WifiManager {

    WebSocketsClient webSocket;
    bool newPayloadAvailable = false;
    unsigned long lastHeartbeat = 0;
    
    // Store latest fetched data
    String latestSender = "";
    String latestMessage = "";
    String latestImagePath = "";

    void webSocketEvent(WStype_t type, uint8_t * payload, size_t length) {
        switch(type) {
            case WStype_DISCONNECTED:
                Serial.println("[WS] Disconnected!");
                break;
            case WStype_CONNECTED:
                Serial.println("[WS] Connected to Supabase Realtime!");
                // Join the Phoenix Channel for our table
                webSocket.sendTXT("{\"topic\":\"realtime:public:messages\",\"event\":\"phx_join\",\"payload\":{},\"ref\":\"1\"}");
                break;
            case WStype_TEXT:
                {
                    String msg = (char*)payload;
                    // Check if it's an INSERT event from Supabase
                    if (msg.indexOf("\"type\":\"INSERT\"") > 0) {
                        Serial.println("[WS] New Message Inserted!");
                        newPayloadAvailable = true;
                    }
                }
                break;
        }
    }

    bool connect() {
        Serial.print("[WIFI] Connecting to ");
        Serial.println(WIFI_SSID);
        
        WiFi.begin(WIFI_SSID, WIFI_PASS);
        int attempts = 0;
        while (WiFi.status() != WL_CONNECTED && attempts < 20) {
            delay(500);
            Serial.print(".");
            attempts++;
        }
        
        if (WiFi.status() != WL_CONNECTED) {
            Serial.println(" Failed!");
            return false;
        }
        Serial.println(" Connected!");

        // Setup WebSocket to Supabase Realtime
        String host = String(SUPABASE_URL);
        host.replace("https://", ""); // Strip protocol for WebSockets
        
        String path = "/realtime/v1/websocket?apikey=" + String(SUPABASE_KEY) + "&vsn=1.0.0";
        
        webSocket.beginSSL(host.c_str(), 443, path.c_str());
        webSocket.onEvent(webSocketEvent);
        
        return true; 
    }

    bool hasNewPayload() {
        webSocket.loop();
        
        // Phoenix Channels require a heartbeat every 30 seconds to stay alive
        if (millis() - lastHeartbeat > 30000) {
            webSocket.sendTXT("{\"topic\":\"phoenix\",\"event\":\"heartbeat\",\"payload\":{},\"ref\":\"2\"}");
            lastHeartbeat = millis();
        }

        if (newPayloadAvailable) {
            newPayloadAvailable = false; // Reset flag for next time
            return true;
        }
        return false;
    }

    bool downloadPayload() {
        Serial.println("[WIFI] Downloading payload via REST API...");
        
        HTTPClient http;
        // Query the latest unread message
        String url = String(SUPABASE_URL) + "/rest/v1/messages?select=sender_name,message_body,image_path&is_read=eq.false&order=created_at.desc&limit=1";
        
        http.begin(url);
        http.addHeader("apikey", SUPABASE_KEY);
        http.addHeader("Authorization", "Bearer " + String(SUPABASE_KEY));
        
        int httpCode = http.GET();
        if (httpCode == HTTP_CODE_OK) {
            String payload = http.getString();
            
            // Parse JSON using ArduinoJson
            StaticJsonDocument<512> doc;
            DeserializationError error = deserializeJson(doc, payload);
            
            if (!error && doc.size() > 0) {
                latestSender = doc[0]["sender_name"].as<String>();
                latestMessage = doc[0]["message_body"].as<String>();
                latestImagePath = doc[0]["image_path"].as<String>();
                
                Serial.println("[WIFI] Payload parsed successfully.");
                http.end();
                return true;
            } else {
                 Serial.println("[WIFI] JSON parse failed or empty array returned.");
            }
        } else {
             Serial.printf("[WIFI] HTTP GET failed, error code: %d\n", httpCode);
        }
        
        http.end();
        return false;
    }

}
