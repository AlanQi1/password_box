#include <Arduino.h>
const char* password[] = {"AA", "BB", "CC", "DD"};
const int passwordLength = 4;
int currentStep = 0;

void setup() {
  Serial.begin(115200);
  delay(100);

  Serial.println(" 密码箱已启动 ");
  Serial.println("请输入密码序列:");
  currentStep = 0;
}

void loop() {
  if (Serial.available() > 0) {
    String input = Serial.readStringUntil('\n');
    input.trim(); 
    if (input.length() == 0) {
      return;
    }
    input.toUpperCase();
    if (input == password[currentStep]) {
      currentStep++;
      if (currentStep >= passwordLength) {
        Serial.println("密码正确");
        currentStep = 0;  
      }
    } else {
      Serial.println("密码错误");
      currentStep = 0;
    }
  }
}