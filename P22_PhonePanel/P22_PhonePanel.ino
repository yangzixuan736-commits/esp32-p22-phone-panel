#include "Board.h"
#include "Panel.h"
#include "Page.h"
#include <esp_timer.h>

int lamp = 0, speedPct = 0;
float tempC = NAN;
esp_timer_handle_t soundTimer = nullptr;
bool buzzerReady = false;
uint32_t lastSound = 0;

void lightMode(int mode) {
  lamp = mode;
  switch (mode) {
    case 1: board::color(110, 57, 18); break;
    case 2: board::color(100, 105, 110); break;
    case 3: board::color(2, 7, 23); break;
    default: board::color(0, 0, 0);
  }
}

void setFan(int speed) {
  speedPct = speed;
  board::fan(speed);
}

void silence(void *) {
  ledcWrite(board::BUZZER, 0);
}

void chirp() {
  if (!buzzerReady || (lastSound && millis() - lastSound < 450)) return;
  if (esp_timer_start_once(soundTimer, 200000) != ESP_OK) return;
  lastSound = millis();
  ledcWrite(board::BUZZER, 100);
}

void allOff() {
  lightMode(0);
  setFan(0);
  if (buzzerReady) silence(nullptr);
}

void state() {
  char reading[16] = "null";
  if (isfinite(tempC)) snprintf(reading, sizeof(reading), "%.1f", tempC);
  char json[146];
  snprintf(json, sizeof(json),
           "{\"temp\":%s,\"lamp\":%d,\"fan\":%d,\"up\":%lu,\"buzzer\":%d,\"rang\":%d}",
           reading, lamp, speedPct, (unsigned long)(esp_timer_get_time()/1000000),
           buzzerReady, lastSound != 0 && millis() - lastSound < 1000);
  respond(json);
}

void control() {
  int v;
  if (numberArg("lamp", 0, 3, v)) lightMode(v);
  else if (numberArg("fan", 0, 100, v) && (v == 0 || (v >= 45 && v % 5 == 0))) setFan(v);
  else if (numberArg("beep", 1, 1, v)) {
    if (!buzzerReady) return reject("蜂鸣器未就绪");
    chirp();
  } else if (numberArg("off", 1, 1, v)) allOff();
  else return reject("参数超出范围");
  state();
}

void setup() {
  Serial.begin(115200);
  board::beginKeys();
  board::beginPixels();
  board::beginFan();
  board::beginTemp();
  // 经典 ESP32 把蜂鸣器放到独立 PWM 定时器，避免改变风扇频率。
  esp_timer_create_args_t timer = {};
  timer.callback = silence;
  timer.name = "soundOff";
  buzzerReady = ledcAttachChannel(board::BUZZER, 1320, 8, 6) &&
                esp_timer_create(&timer, &soundTimer) == ESP_OK;
  allOff();
  beginPanel(PAGE, state, control);
}

void loop() {
  tempC = board::temperature();
  if (board::pressed(0)) lightMode((lamp + 1) % 4);
  if (board::pressed(1)) setFan(!speedPct ? 55 : speedPct < 75 ? 75 : speedPct < 100 ? 100 : 0);
  if (board::pressed(2)) chirp();
  if (board::pressed(3)) allOff();
  http.handleClient();
  delay(2);
}
