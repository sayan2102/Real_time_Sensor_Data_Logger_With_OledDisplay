#include <Wire.h>
#include <U8g2lib.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

U8G2_SH1106_128X64_NONAME_F_HW_I2C display(U8G2_R0, U8X8_PIN_NONE, 21, 20);
Adafruit_MPU6050 mpu;

void setup() {
  Serial.begin(115200);
  Wire.begin(20, 21); // Initialize shared I2C bus first

  display.begin();
  display.setFont(u8g2_font_6x10_tf);
 if (!mpu.begin(0x68, &Wire)) {
    display.clearBuffer();
    display.drawStr(0, 12, "MPU6050 not found!");
    display.sendBuffer();
    while (1) delay(10);
  }
  mpu.setAccelerometerRange(MPU6050_RANGE_2_G);
  mpu.setGyroRange(MPU6050_RANGE_250_DEG);
  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ); // Reduces high-frequency vibration noise
}

void loop() {
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);

  char line1[24], line2[24], line3[24];
  snprintf(line1, sizeof(line1), "AX:%.2f AY:%.2f", a.acceleration.x, a.acceleration.y);
  snprintf(line2, sizeof(line2), "AZ:%.2f m/s2", a.acceleration.z);
  snprintf(line3, sizeof(line3), "GZ:%.2f rad/s", g.gyro.z);

  display.clearBuffer();
  display.drawStr(0, 12, line1);
  display.drawStr(0, 26, line2);
  display.drawStr(0, 40, line3);
  display.sendBuffer();

  delay(100);
}