#include <ESP8266WiFi.h>
// ---------- WiFi Settings ----------
const char* ssid = "YourWiFiName";       // your Wi-Fi SSID
const char* password = "YourWiFiPassword"; // your Wi-Fi password
WiFiServer server(80); // Web server on port 80
// ---------- Sensor Pins ----------
#define IR1 14  // GPIO14 (D5)
#define IR2 12  // GPIO12 (D6)
#define IR3 13  // GPIO13 (D7)
// ---------- Variables ----------
bool slot1, slot2, slot3;
bool lastSlot1, lastSlot2, lastSlot3; // To track changes
void setup() {
  Serial.begin(115200);
  delay(1000);
  pinMode(IR1, INPUT);
  pinMode(IR2, INPUT);
  pinMode(IR3, INPUT);
  // Initialize last states
  lastSlot1 = HIGH;
  lastSlot2 = HIGH;
  lastSlot3 = HIGH;
  // ---------- Connect to WiFi ----------
  Serial.println();
  Serial.print("Connecting to ");
  Serial.println(ssid = "OnePlus Nord");
  WiFi.begin(ssid = "OnePlus Nord", password = "y7xgxzzm");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("");
  Serial.println("WiFi connected ✅");
  Serial.print("Local IP: ");
  Serial.println(WiFi.localIP());
  
  server.begin();
  Serial.println("Web server started");
  Serial.println("\n========== Parking Status ==========");
}
void loop() {
  // ---------- Read Sensors ----------
  slot1 = digitalRead(IR1);
  slot2 = digitalRead(IR2);
  slot3 = digitalRead(IR3);
  // ---------- Print Sensor Status to Console ----------
  // Print only when status changes to avoid spam
  if (slot1 != lastSlot1) {
    Serial.print("Slot 1: ");
    if (slot1 == LOW) {
      Serial.println("Occupied ❌");
    } else {
      Serial.println("Free ✅");
    }
    lastSlot1 = slot1;
  }
  if (slot2 != lastSlot2) {
    Serial.print("Slot 2: ");
    if (slot2 == LOW) {
      Serial.println("Occupied ❌");
    } else {
      Serial.println("Free ✅");
    }
    lastSlot2 = slot2;
  }
  if (slot3 != lastSlot3) {
    Serial.print("Slot 3: ");
    if (slot3 == LOW) {
      Serial.println("Occupied ❌");
    } else {
      Serial.println("Free ✅");
    }
    lastSlot3 = slot3;
  }
  // ---------- Web Server ----------
  WiFiClient client = server.available();
  if (!client) return;
  Serial.println("\n--- New client connected ---");
  while (!client.available()) delay(1);
  // Read client request
  String req = client.readStringUntil('\r');
  client.flush();
  // ---------- Create HTML Page ----------
  String html = "<!DOCTYPE html><html><head>";
  html += "<style>";
  html += "body { font-family: Arial; text-align:center; background:#f2f2f2; }";
  html += ".slot { border-radius:10px; padding:15px; margin:10px auto; width:250px; font-size:20px; font-weight:bold; }";
  html += ".free { background-color:#4CAF50; color:white; }";
  html += ".occupied { background-color:#E53935; color:white; }";
  html += "</style>";
  html += "<script>";
  html += "setInterval(function() { location.reload(); }, 2000);"; // Refresh every 2 seconds
  html += "</script>";
  html += "</head><body>";
  html += "<h2> Smart Parking System</h2>";
  html += getSlotHTML("Slot 1", slot1);
  html += getSlotHTML("Slot 2", slot2);
  html += getSlotHTML("Slot 3", slot3);
  html += "<p style='font-size:14px;color:gray;'>ESP8266 | Updated automatically</p>";
  html += "</body></html>";
  // ---------- Send Response ----------
  client.print("HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n");
  client.print(html);
  delay(1);
  
  // Print current status when client requests page
  Serial.println("Current Status:");
  Serial.print("  Slot 1: "); Serial.println(slot1 == LOW ? "Occupied" : "Free");
  Serial.print("  Slot 2: "); Serial.println(slot2 == LOW ? "Occupied" : "Free");
  Serial.print("  Slot 3: "); Serial.println(slot3 == LOW ? "Occupied" : "Free");
  Serial.println("--- Client disconnected ---\n");
}
String getSlotHTML(String name, bool sensorState) {
  // If IR gives LOW = object detected → occupied
  if (sensorState == LOW) {
    return "<div class='slot occupied'>" + name + ": Occupied </div>";
  } else {
    return "<div class='slot free'>" + name + ": Free </div>";
  }
}
