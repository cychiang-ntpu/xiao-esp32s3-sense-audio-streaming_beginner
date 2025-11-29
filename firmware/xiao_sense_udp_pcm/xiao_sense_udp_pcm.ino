#include <WiFi.h>
#include <WiFiUdp.h>
#include <I2S.h>

const char* ssid = "YOUR_SSID";
const char* password = "YOUR_PASSWORD";
const char* udpHost = "192.168.1.100";
const int udpPort = 50005;

WiFiUDP udp;
const int SAMPLE_RATE = 16000;
const int SAMPLES = 512;
int16_t sampleBuffer[SAMPLES];

void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) delay(500);

  I2S.setPinsPdmRx(42, 41);
  I2S.begin(I2S_MODE_PDM_RX, SAMPLE_RATE, I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_MONO);
  udp.begin(udpPort);
}

void loop() {
  size_t bytesRead = I2S.read(sampleBuffer, sizeof(sampleBuffer));
  if (bytesRead > 0) {
    udp.beginPacket(udpHost, udpPort);
    udp.write((uint8_t*)sampleBuffer, bytesRead);
    udp.endPacket();
  }
}
