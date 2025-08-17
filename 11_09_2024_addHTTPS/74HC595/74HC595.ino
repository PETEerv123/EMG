#include "74HC595.h"

#define LATCH_pin 2  
#define CLOCK_pin 15 
#define DATA_pin 5
#define EN_pin 16

#define Test_LED_Xanh_La
#define Test_LED_Do

LIB_74HC595 _74HC595;
const int MangLuuChanNutNhan[] = { 13, 12, 14, 4 };  // {A, B, C, D}

void setup() {
  Serial.begin(115200);
  _74HC595.setup(LATCH_pin, DATA_pin, CLOCK_pin, EN_pin);
}

/*
  LED8            -> A
  LED7            -> B
  LED6            -> C
  LED5            -> D
  LEDBAT - U4(15) -> x
  Buzzer - U4(7)  -> y
  
  0BBBAAA0 xDDDCCCy
(ABC -> RGB; D -> BGR)
  
  0b0000000000000000 or 0x0000

  RED     - 100
  GREEN   - 010
  BLUE    - 001
*/

int nutDuocNhan;
bool ledDaNhay = false;
unsigned long preMillis = 0;
const long interval = 500;  // 5 giây
void loop() {
  for (int i = 0; i < sizeof(MangLuuChanNutNhan) / sizeof(MangLuuChanNutNhan[0]); i++) {
    // _74HC595.TatLED();
    if (!digitalRead(MangLuuChanNutNhan[i])) {
      delay(20);
      if (!digitalRead(MangLuuChanNutNhan[i])) {
        // LED
        _74HC595.BatLED(MangLuuChanNutNhan[i], LIB_74HC595::BLUE);
        nutDuocNhan = MangLuuChanNutNhan[i];
        preMillis = millis();
        ledDaNhay = false;

        while (!digitalRead(MangLuuChanNutNhan[i])) {
          delay(50);  // Trường hợp nhấn giữ nút
        }
      }
    }
  }

  if (millis() - preMillis >= interval && nutDuocNhan != 0 && !ledDaNhay) {

#ifdef Test_LED_Xanh_La
    _74HC595.NhayLEDGreen(nutDuocNhan);
#endif

#ifdef Test_LED_Do
    _74HC595.NhayLEDRed(nutDuocNhan);
#endif

    // _74HC595.NhayLEDBlue(nutDuocNhan);
    ledDaNhay = true;
  }

  // _74HC595.BatLED(13, LIB_74HC595::RED);
  // // _74HC595.send_data(0x0800);
  // delay(100);
  // _74HC595.TatLED();
  // delay(100);

// RED
  // _74HC595.send_data(0x0800); // A
  // delay(100);
  // _74HC595.send_data(0x4000); // B
  // delay(100);
  // _74HC595.send_data(0x0008); // C
  // delay(100);
  // _74HC595.send_data(0x0010); // D
  // delay(100);

// GREEN
  // _74HC595.send_data(0x0400); // A
  // delay(100);
  // _74HC595.send_data(0x2000); // B
  // delay(100);
  // _74HC595.send_data(0x0004); // C
  // delay(100);
  // _74HC595.send_data(0x0020); // D
  // delay(100);

// BLUE
  // _74HC595.send_data(0x0200); // A
  // delay(100);
  // _74HC595.send_data(0x1000); // B
  // delay(100);
  // _74HC595.send_data(0x0002); // C
  // delay(100);
  // _74HC595.send_data(0x0040); // D
  // delay(100);
}