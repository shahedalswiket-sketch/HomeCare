/*
  HomeCare+ - Arduino Demonstrator
  ---------------------------------
  - PIR motion sensor (HC-SR501)  -> يكشف الحركة
  - LCD 16x2 I2C                  -> يعرض الحالة والرسائل
  - Buzzer + Red LED              -> تنبيه عند الحركة أو طلب مساعدة
  - IR receiver + remote          -> المريض يختار طلب من الريموت

  التوصيل (Wiring):
    PIR  OUT  -> D2      | VCC -> 5V | GND -> GND
    IR   OUT  -> D11     | VCC -> 5V | GND -> GND
    Buzzer +  -> D8      | -   -> GND
    LED  +    -> D7 (عبر مقاومة 220Ω) | - -> GND
    LCD  SDA  -> A4      | SCL -> A5 | VCC -> 5V | GND -> GND

  المكتبات (Library Manager):
    - LiquidCrystal I2C  (Frank de Brabander)
    - IRremote           (Armin Joachimsmeyer) الإصدار 4.x
*/

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <IRremote.hpp>

// ---------- Pins ----------
const int PIR_PIN    = 2;
const int IR_PIN     = 11;
const int BUZZER_PIN = 8;
const int LED_PIN    = 7;

// ---------- LCD ----------
// لو الشاشة ما طلع فيها شي جربي 0x3F بدل 0x27
LiquidCrystal_I2C lcd(0x27, 16, 2);

// ---------- Timing ----------
const unsigned long WARNING_TIME = 3000;  // مدة عرض تنبيه الحركة
const unsigned long REQUEST_TIME = 5000;  // مدة عرض طلب المريض

// ---------- State ----------
enum State { SAFE, MOTION_WARNING, PATIENT_REQUEST };
State state = SAFE;
unsigned long stateStart = 0;

// ---------- Helpers ----------
void showMessage(const char* line1, const char* line2) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(line1);
  lcd.setCursor(0, 1);
  lcd.print(line2);
}

void showSafe() {
  showMessage("Safe", "No Motion");
  digitalWrite(LED_PIN, LOW);
  noTone(BUZZER_PIN);
  state = SAFE;
}

void showMotionWarning() {
  showMessage("WARNING!", "Motion Detected");
  digitalWrite(LED_PIN, HIGH);
  tone(BUZZER_PIN, 1000, 500);   // صفارة نص ثانية
  state = MOTION_WARNING;
  stateStart = millis();
}

void showRequest(const char* line1, const char* line2) {
  showMessage(line1, line2);
  digitalWrite(LED_PIN, HIGH);
  // نغمتين قصيرتين عشان نفرق بين الطلب وتنبيه الحركة
  tone(BUZZER_PIN, 1500, 150);
  delay(200);
  tone(BUZZER_PIN, 1500, 150);
  state = PATIENT_REQUEST;
  stateStart = millis();
}

// ---------- IR handling ----------
// الأكواد هذي لريموت 21 زر (Car MP3) المشهور مع أطقم الأردوينو.
// لو ريموتك مختلف: افتحي Serial Monitor واضغطي الزر وانسخي الكود اللي يطلع.
void handleIR(uint8_t cmd) {
  switch (cmd) {
    case 0x0C: showRequest("Request:",  "Need Water");    break; // 1
    case 0x18: showRequest("Request:",  "Need Food");     break; // 2
    case 0x5E: showRequest("Request:",  "Medicine Time"); break; // 3
    case 0x08: showRequest("Request:",  "Bathroom");      break; // 4
    case 0x1C: showRequest("Request:",  "I Feel Pain");   break; // 5
    case 0x5A: showRequest("Request:",  "Call Family");   break; // 6
    case 0x42: showRequest("EMERGENCY!", "Need Help Now"); // 7
               tone(BUZZER_PIN, 2000, 1500);
               break;
    case 0x16: showSafe(); break;                                 // 0 = إلغاء / رجوع
    default: break;
  }
}

void setup() {
  Serial.begin(9600);

  pinMode(PIR_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);

  lcd.init();
  lcd.backlight();

  IrReceiver.begin(IR_PIN, DISABLE_LED_FEEDBACK);

  showMessage("Welcome to", "HomeCare+");
  delay(3000);   // الـ PIR يحتاج وقت يستقر أول ما يشتغل

  showSafe();
}

void loop() {
  // 1) الريموت له الأولوية
  if (IrReceiver.decode()) {
    if (!(IrReceiver.decodedIRData.flags & IRDATA_FLAGS_IS_REPEAT)) {
      uint8_t cmd = IrReceiver.decodedIRData.command;
      Serial.print("IR command: 0x");
      Serial.println(cmd, HEX);
      handleIR(cmd);
    }
    IrReceiver.resume();
  }

  // 2) طلب المريض يبقى معروض لين يخلص وقته
  if (state == PATIENT_REQUEST) {
    if (millis() - stateStart >= REQUEST_TIME) showSafe();
    return;
  }

  // 3) حساس الحركة
  int motion = digitalRead(PIR_PIN);

  if (motion == HIGH && state == SAFE) {
    Serial.println("Motion detected!");
    showMotionWarning();
  }

  if (state == MOTION_WARNING &&
      millis() - stateStart >= WARNING_TIME &&
      motion == LOW) {
    showSafe();
  }
}
