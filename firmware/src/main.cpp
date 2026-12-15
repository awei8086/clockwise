#include <Arduino.h>
#include <ESP32-HUB75-MatrixPanel-I2S-DMA.h>

// Clockface
#include <Clockface.h>
// Commons
#include <WiFiController.h>
#include <CWDateTime.h>
#include <CWPreferences.h>
#include <CWWebServer.h>
#include <StatusController.h>

#define MIN_BRIGHT_DISPLAY_ON 4
#define MIN_BRIGHT_DISPLAY_OFF 0

#define ESP32_LED_BUILTIN 21

MatrixPanel_I2S_DMA *dma_display = nullptr;

Clockface *clockface;

WiFiController wifi;
CWDateTime cwDateTime;

bool autoBrightEnabled;
long autoBrightMillis = 0;
uint8_t currentBrightSlot = -1;

bool isValidI2SSpeed(uint32_t speed) {
  return speed == 8000000 || speed == 16000000 || speed == 20000000;
}

bool isValidDriver(uint32_t drv) {
  return drv >= 0 && drv <= 5;
}



void displaySetup(bool swapBlueGreen, bool swapBlueRed, uint8_t displayBright, uint8_t displayRotation, uint8_t driver, uint32_t i2cSpeed, uint8_t E_pin)
{
  HUB75_I2S_CFG mxconfig(64, 64, 1);

  // ESP32-S3 SuperMini (FH4R2) wiring: R1 G1 B1 R2 G2 B2 A B C D CLK LAT OE + E
  mxconfig.gpio.r1  = 1;
  mxconfig.gpio.g1  = 2;
  mxconfig.gpio.b1  = 3;
  mxconfig.gpio.r2  = 4;
  mxconfig.gpio.g2  = 5;
  mxconfig.gpio.b2  = 6;
  mxconfig.gpio.a   = 7;
  mxconfig.gpio.b   = 8;
  mxconfig.gpio.c   = 9;
  mxconfig.gpio.d   = 10;
  mxconfig.gpio.clk = 11;
  mxconfig.gpio.lat = 12;
  mxconfig.gpio.oe  = 13;

  if (swapBlueGreen)
  {
    // Swap Blue and Green pins because the panel is RBG instead of RGB.
    mxconfig.gpio.b1 = 2;
    mxconfig.gpio.b2 = 5;
    mxconfig.gpio.g1 = 3;
    mxconfig.gpio.g2 = 6;
  }

  if (swapBlueRed)
  {
    // Swap Blue and Red pins. 
    mxconfig.gpio.b1 = 1;
    mxconfig.gpio.b2 = 4;
    mxconfig.gpio.r1 = 3;
    mxconfig.gpio.r2 = 6;
  }

  mxconfig.gpio.e = E_pin;
  mxconfig.clkphase = false;

  if (isValidDriver(driver)) {
    mxconfig.driver = static_cast<HUB75_I2S_CFG::shift_driver>(driver);
  } else {
    Serial.printf("[ERROR] Invalid driver from config:%d\n", driver);
  }
  if (isValidI2SSpeed(i2cSpeed)) {
    mxconfig.i2sspeed = static_cast<HUB75_I2S_CFG::clk_speed>(i2cSpeed);
  } else {
    Serial.printf("[ERROR] Invalid I2S speed from config:%d\n", i2cSpeed);
  }

  // Display Setup
  dma_display = new MatrixPanel_I2S_DMA(mxconfig);
  Serial.println("[CW] displaySetup: begin()");
  Serial.flush();
  bool ok = dma_display->begin();
  Serial.printf("[CW] displaySetup: begin() -> %d\n", (int)ok);
  Serial.flush();
  dma_display->setBrightness8(displayBright);
  dma_display->clearScreen();
  dma_display->setRotation(displayRotation);
}

void automaticBrightControl()
{
  if (autoBrightEnabled) {
    if (millis() - autoBrightMillis > 3000)
    {
      int16_t currentValue = analogRead(ClockwiseParams::getInstance()->ldrPin);

      uint16_t ldrMin = ClockwiseParams::getInstance()->autoBrightMin;
      uint16_t ldrMax = ClockwiseParams::getInstance()->autoBrightMax;

      const uint8_t minBright = (currentValue < ldrMin ? MIN_BRIGHT_DISPLAY_OFF : MIN_BRIGHT_DISPLAY_ON);
      uint8_t maxBright = ClockwiseParams::getInstance()->displayBright;

      uint8_t slots = 10; //10 slots
      uint8_t mapLDR = map(currentValue > ldrMax ? ldrMax : currentValue, ldrMin, ldrMax, 1, slots);
      uint8_t mapBright = map(mapLDR, 1, slots, minBright, maxBright);

      // Serial.printf("LDR: %d, mapLDR: %d, Bright: %d\n", currentValue, mapLDR, mapBright);
      if(abs(currentBrightSlot - mapLDR ) >= 2 || mapBright == 0){
           dma_display->setBrightness8(mapBright);
           currentBrightSlot=mapLDR;
          //  Serial.printf("setBrightness: %d , Update currentBrightSlot to %d\n", mapBright, mapLDR);
      }
      autoBrightMillis = millis();
    }
  }
}

void setup()
{
  Serial.begin(115200);
  delay(300);
  Serial.println();
  Serial.printf("[CW] boot start, reset=%d, heap=%u\n", (int)esp_reset_reason(), (unsigned)ESP.getFreeHeap());
  Serial.flush();

  Serial.printf("[CW] pinMode %d\n", ESP32_LED_BUILTIN);
  Serial.flush();
  pinMode(ESP32_LED_BUILTIN, OUTPUT);

  Serial.println("[CW] blink x5 start");
  Serial.flush();
  StatusController::getInstance()->blink_led(5, 100);
  Serial.println("[CW] blink x5 done");
  Serial.flush();

  Serial.println("[CW] load prefs");
  Serial.flush();
  ClockwiseParams::getInstance()->load();
  Serial.println("[CW] prefs ok");
  Serial.flush();

  pinMode(ClockwiseParams::getInstance()->ldrPin, INPUT);

  uint8_t driver = ClockwiseParams::getInstance()->driver;
  uint32_t i2cSpeed = ClockwiseParams::getInstance()->i2cSpeed;
  uint8_t E_pin = ClockwiseParams::getInstance()->E_pin;
  
  Serial.println("[CW] displaySetup: new panel");
  Serial.flush();
  displaySetup(ClockwiseParams::getInstance()->swapBlueGreen, ClockwiseParams::getInstance()->swapBlueRed, ClockwiseParams::getInstance()->displayBright, ClockwiseParams::getInstance()->displayRotation, driver, i2cSpeed, E_pin);
  Serial.println("[CW] displaySetup: done");
  Serial.flush();
  Serial.println("[CW] create clockface");
  Serial.flush();
  clockface = new Clockface(dma_display);
  Serial.println("[CW] clockface ok");
  Serial.flush();

  autoBrightEnabled = (ClockwiseParams::getInstance()->autoBrightMax > 0);

  StatusController::getInstance()->clockwiseLogo();
  delay(1000);

  StatusController::getInstance()->wifiConnecting();
  Serial.println("[CW] wifi.begin()");
  Serial.flush();
  WiFi.setSleep(false); // keep the modem awake so HTTP / Improv stay responsive
  wifi.begin(); // non-blocking; provisioning continues in loop()
}

// Runs once, as soon as Wi-Fi is up (stored credentials, Improv or AP portal).
void onNetworkReady()
{
  StatusController::getInstance()->ntpConnecting();
  cwDateTime.begin(ClockwiseParams::getInstance()->timeZone.c_str(), 
      ClockwiseParams::getInstance()->use24hFormat, 
      ClockwiseParams::getInstance()->ntpServer.c_str(),
      ClockwiseParams::getInstance()->manualPosix.c_str());
  clockface->setup(&cwDateTime);
}

void loop()
{
  static uint32_t lastBeat = 0;
  if (millis() - lastBeat > 5000) {
    lastBeat = millis();
    Serial.printf("[CW] hb %lus wifi=%d ip=%s rssi=%d heap=%u t=%s ntp=%d\n",
                  (unsigned long)(millis() / 1000), (int)WiFi.status(),
                  WiFi.localIP().toString().c_str(), (int)WiFi.RSSI(),
                  (unsigned)ESP.getFreeHeap(),
                  cwDateTime.getFormattedTime().c_str(), (int)ezt::timeStatus());
    Serial.flush();
  }

  cwDateTime.update();

  if (wifi.update()) // also services Improv Serial on every pass
  {
    onNetworkReady();
  }

  if (wifi.isConnected())
  {
    ClockwiseWebServer::getInstance()->handleHttpRequest();
    ezt::events();
  }

  if (wifi.connectionSucessfulOnce)
  {
    clockface->update();
  }

  automaticBrightControl();
}
