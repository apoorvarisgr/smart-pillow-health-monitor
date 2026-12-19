
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <MAX30105.h>
#include "spo2_algorithm.h"
#include <OneWire.h>
#include <DallasTemperature.h>

// OLED
Adafruit_SSD1306 display(128, 64, &Wire, -1);

// PRESSURE
#define PRESSURE_PIN 34
#define PRESSURE_ON 500
#define PRESSURE_OFF 300

// TEMPERATURE
#define TEMP_PIN 4

OneWire oneWire(TEMP_PIN);
DallasTemperature tempSensor(&oneWire);

float temperature = DEVICE_DISCONNECTED_C;

// MAX30102
MAX30105 particleSensor;

#define BUFFER_SIZE 100

uint32_t irBuffer[BUFFER_SIZE];
uint32_t redBuffer[BUFFER_SIZE];

int32_t spo2 = 0;
int8_t validSPO2 = 0;

int32_t heartRate = 0;
int8_t validHeartRate = 0;

bool pressureActive = false;

unsigned long lastTempRead = 0;

void readTemperature()
{
  if (millis() - lastTempRead >= 1000)
  {
    lastTempRead = millis();

    tempSensor.requestTemperatures();
    temperature = tempSensor.getTempCByIndex(0);
  }
}

void showWaiting(int pressure)
{
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);

  display.setCursor(0, 0);
  display.println("SMART SLEEP PILLOW");
  display.drawLine(0, 12, 127, 12, WHITE);

  display.setCursor(0, 23);
  display.println("APPLY PRESSURE");

  display.setCursor(0, 39);
  display.print("Pressure: ");
  display.println(pressure);

  display.setCursor(0, 52);
  display.print("Temperature: ");

  if (temperature != DEVICE_DISCONNECTED_C &&
      temperature > -55 && temperature <= 125)
  {
    display.print(temperature, 1);
    display.print(" C");
  }
  else
  {
    display.print("ERROR");
  }

  display.display();
}

void setup()
{
  Serial.begin(115200);

  Wire.begin(21, 22);
  analogReadResolution(12);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C))
  {
    while (1);
  }

  // DS18B20
  tempSensor.begin();
  tempSensor.setResolution(10);

  // MAX30102
  if (!particleSensor.begin(Wire, I2C_SPEED_FAST))
  {
    display.clearDisplay();
    display.setCursor(0, 0);
    display.println("MAX30102 ERROR");
    display.display();
    while (1);
  }

  particleSensor.setup(60, 4, 2, 100, 411, 4096);

  particleSensor.setPulseAmplitudeRed(0x1F);
  particleSensor.setPulseAmplitudeIR(0x1F);
  particleSensor.setPulseAmplitudeGreen(0);

  pinMode(PRESSURE_PIN, INPUT);

  showWaiting(0);
}

void loop()
{
  readTemperature();

  int pressure = analogRead(PRESSURE_PIN);

  // PRESSURE ACTIVATION
  if (!pressureActive && pressure >= PRESSURE_ON)
  {
    pressureActive = true;
  }

  if (pressureActive && pressure <= PRESSURE_OFF)
  {
    pressureActive = false;
    showWaiting(pressure);
    delay(50);
    return;
  }

  // NO PRESSURE
  if (!pressureActive)
  {
    showWaiting(pressure);
    delay(100);
    return;
  }

  // COLLECT MAX30102 DATA
  int count = 0;

  while (count < BUFFER_SIZE)
  {
    particleSensor.check();

    // Keep checking pressure
    pressure = analogRead(PRESSURE_PIN);

    if (pressure <= PRESSURE_OFF)
    {
      pressureActive = false;
      showWaiting(pressure);
      return;
    }

    if (particleSensor.available())
    {
      redBuffer[count] = particleSensor.getRed();
      irBuffer[count] = particleSensor.getIR();

      count++;

      particleSensor.nextSample();
    }
  }

  // CALCULATE HEART RATE AND SPO2
  maxim_heart_rate_and_oxygen_saturation(
    irBuffer,
    BUFFER_SIZE,
    redBuffer,
    &spo2,
    &validSPO2,
    &heartRate,
    &validHeartRate
  );

  bool fingerDetected =
    irBuffer[BUFFER_SIZE - 1] > 50000;

  readTemperature();

  // DISPLAY ALL RESULTS
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);

  display.setCursor(0, 0);
  display.println("SMART SLEEP PILLOW");
  display.drawLine(0, 12, 127, 12, WHITE);

  display.setCursor(0, 17);
  display.print("Pressure: ");
  display.println(pressure);

  display.setCursor(0, 29);
  display.print("Heart Rate: ");

  if (fingerDetected && validHeartRate)
  {
    display.print(heartRate);
    display.println(" BPM");
  }
  else
  {
    display.println("--");
  }

  display.setCursor(0, 41);
  display.print("SpO2: ");

  if (fingerDetected && validSPO2)
  {
    display.print(spo2);
    display.println(" %");
  }
  else
  {
    display.println("--");
  }

  display.setCursor(0, 53);
  display.print("Temperature: ");

  if (temperature != DEVICE_DISCONNECTED_C &&
      temperature > -55 && temperature <= 125)
  {
    display.print(temperature, 1);
    display.print(" C");
  }
  else
  {
    display.print("ERROR");
  }

  display.display();

  Serial.print("Pressure: ");
  Serial.print(pressure);

  Serial.print(" | HR: ");
  Serial.print(heartRate);

  Serial.print(" | SpO2: ");
  Serial.print(spo2);

  Serial.print(" | Temp: ");
  Serial.println(temperature);
}

