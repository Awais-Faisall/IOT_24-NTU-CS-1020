
#include <Arduino.h>
#include <WiFi.h>

// Wi-Fi credentials
const char *WIFI_SSID = "Wokwi-GUEST";
const char *WIFI_PASSWORD = "";

//Awais Faisal
//24- NTU-CS-FL-1020
// Static IP configuration
IPAddress staticIP(10, 10, 0, 50);
IPAddress gatewayIP(10, 10, 0, 1);
IPAddress subnetMask(255, 255, 255, 0);
IPAddress primaryDNS(8, 8, 8, 8);
IPAddress secondaryDNS(8, 8, 4, 4);

const unsigned long WIFI_TIMEOUT_MS = 30000;

void printNetworkInfo()
{
    Serial.println("\nWiFi Connected Successfully!");
    Serial.println("----------------------------");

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

    Serial.println("----------------------------");
}

void connectWiFi()
{
    WiFi.mode(WIFI_STA);

    // Configure static IP BEFORE connecting
    if (!WiFi.config(staticIP, gatewayIP, subnetMask,
                     primaryDNS, secondaryDNS))
    {
        Serial.println("Static IP configuration failed!");
        return;
    }

    Serial.println("Connecting to Wokwi WiFi...");

    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    unsigned long startTime = millis();

    while (WiFi.status() != WL_CONNECTED &&
           millis() - startTime < WIFI_TIMEOUT_MS)
    {
        delay(500);
        Serial.print(".");
    }

    Serial.println();

    if (WiFi.status() == WL_CONNECTED)
    {
        printNetworkInfo();
    }
    else
    {
        Serial.println("WiFi connection failed!");
        Serial.print("WiFi status: ");
        Serial.println(WiFi.status());
    }
}

void setup()
{
    Serial.begin(115200);
    delay(1000);

    connectWiFi();
}

void loop()
{
    if (WiFi.status() != WL_CONNECTED)
    {
        Serial.println("WiFi disconnected. Reconnecting...");
        connectWiFi();
    }

    delay(10000);
}
