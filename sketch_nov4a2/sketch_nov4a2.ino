
/*
  HW2 - Interactive Toy
  心情互動娃娃

  初始心情：10
  按下按鈕：心情 +1
  5 秒未互動：每秒 -1
  最高 20 分，最低 0 分

  RGB：
  0 分 = 紅色（難過）
  10 分 = 綠色（普通）
  20 分 = 藍色（開心）
*/

// ===== 腳位設定 =====
const int buttonPin = 2;
const int redPin = 9;
const int greenPin = 10;
const int bluePin = 11;

// 按鈕按下時為 HIGH
const int PRESSED = HIGH;

// ===== 心情設定 =====
int mood = 10;
const int MAX_MOOD = 20;
const int MIN_MOOD = 0;

// ===== 時間設定 =====
unsigned long lastPetTime = 0;
unsigned long lastSadTime = 0;

const unsigned long SAD_DELAY = 5000;
const unsigned long SAD_INTERVAL = 1000;

// ===== 按鈕防彈跳 =====
int lastButtonReading = LOW;
int stableButtonState = LOW;

unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 40;


// ===== 初始化 =====
void setup() {
  pinMode(buttonPin, INPUT);

  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);

  lastPetTime = millis();

  showMood();

  Serial.begin(9600);
  Serial.println("Interactive Toy Ready!");
}


// ===== 主程式 =====
void loop() {
  readButton();
  updateMood();
}


// ===== 讀取按鈕 =====
void readButton() {
  int reading = digitalRead(buttonPin);

  if (reading != lastButtonReading) {
    lastDebounceTime = millis();
  }

  if (millis() - lastDebounceTime > debounceDelay) {

    if (reading != stableButtonState) {
      stableButtonState = reading;

      // 只在按下的瞬間增加心情
      if (stableButtonState == PRESSED) {

        mood++;

        if (mood > MAX_MOOD) {
          mood = MAX_MOOD;
        }

        lastPetTime = millis();
        lastSadTime = millis();

        showMood();

        Serial.print("Pet! Mood = ");
        Serial.println(mood);
      }
    }
  }

  lastButtonReading = reading;
}


// ===== 沒有被摸摸時降低心情 =====
void updateMood() {
  unsigned long now = millis();

  if (now - lastPetTime >= SAD_DELAY) {

    if (now - lastSadTime >= SAD_INTERVAL) {

      if (mood > MIN_MOOD) {
        mood--;
        showMood();

        Serial.print("Sad... Mood = ");
        Serial.println(mood);
      }

      lastSadTime = now;
    }
  }
}


// ===== 顯示心情顏色 =====
void showMood() {
  int r = 0;
  int g = 0;
  int b = 0;

  if (mood <= 10) {
    // 紅色逐漸變成綠色
    r = map(mood, 0, 10, 255, 0);
    g = map(mood, 0, 10, 0, 255);
    b = 0;
  } else {
    // 綠色逐漸變成藍色
    r = 0;
    g = map(mood, 10, 20, 255, 0);
    b = map(mood, 10, 20, 0, 255);
  }

  // RGB 模組為反向 PWM
  analogWrite(redPin, 255 - r);
  analogWrite(greenPin, 255 - g);
  analogWrite(bluePin, 255 - b);
}

