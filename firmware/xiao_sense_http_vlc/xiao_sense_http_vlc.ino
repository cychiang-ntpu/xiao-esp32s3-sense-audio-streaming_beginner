#include <WiFi.h>
#include <I2S.h>

const char* ssid = "YOUR_PHONE_HOTSPOT_SSID";
const char* password = "YOUR_PHONE_HOTSPOT_PASSWORD";

WiFiServer server(8080);
const int SAMPLE_RATE = 16000;
const int SAMPLES = 256;
int16_t sampleBuffer[SAMPLES];

void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) delay(500);

  I2S.setPinsPdmRx(42, 41);
  I2S.begin(I2S_MODE_PDM_RX, SAMPLE_RATE, I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_MONO);
  server.begin();
}

void loop() {
  WiFiClient client = server.available();
  if (client) {
    client.println("HTTP/1.1 200 OK");
    client.println("Content-Type: audio/wav");
    client.println();
    while (client.connected()) {
      size_t bytesRead = I2S.read(sampleBuffer, sizeof(sampleBuffer));
      if (bytesRead > 0) client.write((uint8_t*)sampleBuffer, bytesRead);
    }
    client.stop();
  }
}
