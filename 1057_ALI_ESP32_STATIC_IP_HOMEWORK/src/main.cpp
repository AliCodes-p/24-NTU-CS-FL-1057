#include <Arduino.h>
#include <WiFi.h>

// Phone hotspot credentials (ensure hotspot is set to 2.4 GHz)
const char *WIFI_SSID = "A";
const char *WIFI_PASSWORD = "22112211";

// Static IP configuration matching hotspot subnet (10.151.126.0/24)
IPAddress staticIP(10, 151, 126, 180);
IPAddress gateway(10, 151, 126, 107);
IPAddress subnet(255, 255, 255, 0);
IPAddress primaryDNS(8, 8, 8, 8);
IPAddress secondaryDNS(8, 8, 4, 4);

void setup()
{
  Serial.begin(115200);
  delay(1000);

  // 1. Configure ESP32 in Station (STA) mode
  WiFi.mode(WIFI_STA);

  // 2. Configure Static IP BEFORE calling WiFi.begin()
  if (!WiFi.config(staticIP, gateway, subnet, primaryDNS, secondaryDNS))
  {
    Serial.println("Failed to configure Static IP!");
  }

  // 3. Connect to the Wi-Fi network
  Serial.println("Connecting to WiFi...");
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  // 4. Wait until connected or timeout occurs
  unsigned long startAttemptTime = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - startAttemptTime < 20000)
  {
    Serial.print(".");
    delay(500);
  }
  Serial.println();

  // 5. Verify connection and print network configuration
  if (WiFi.status() == WL_CONNECTED)
  {
    Serial.println("WiFi Connected Successfully!");
    Serial.println("Network Configuration:");
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());
    Serial.print("Gateway: ");
    Serial.println(WiFi.gatewayIP());
    Serial.print("Subnet Mask: ");
    Serial.println(WiFi.subnetMask());
    Serial.print("Primary DNS: ");
    Serial.println(WiFi.dnsIP(0));
    Serial.print("Secondary DNS: ");
    Serial.println(WiFi.dnsIP(1));
  }
  else
  {
    Serial.print("WiFi Connection Failed! Status code: ");
    Serial.println(WiFi.status());
  }
}

void loop()
{
  // No continuous task required
}