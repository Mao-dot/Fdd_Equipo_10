#include <Arduino.h>
#include <BluetoothSerial.h>
#include <LiquidCrystal.h>
#include <esp_arduino_version.h>

constexpr char kBluetoothName[] = "ESP32_LCD_S14";
constexpr uint8_t kColumns = 16;
constexpr uint8_t kRows = 2;
constexpr uint8_t kCapacity = kColumns * kRows;
constexpr unsigned long kFrameTimeoutMs = 2000;

// RS, E, D4, D5, D6, D7. LCD R/W is wired to GND.
LiquidCrystal lcd(23, 22, 21, 19, 18, 17);
BluetoothSerial bluetooth;

struct Message {
  char text[kCapacity];
  uint8_t length = 0;
  uint8_t latinLead = 0;
  bool tooLong = false;
  unsigned long lastByteAt = 0;

  void reset() {
    length = 0;
    latinLead = 0;
    tooLong = false;
  }

  void append(char character) {
    if (length == kCapacity) {
      tooLong = true;
      return;
    }
    text[length++] = character;
  }

  void accept(uint8_t byte) {
    if (latinLead != 0 && (byte & 0xc0) == 0x80) {
      // Convert common Spanish characters to glyphs available on any LCD ROM.
      const char* capitals = "AAAAAA?CEEEEIIIIDNOOOOO?OUUUUY??";
      const char* lowercase = "aaaaaa?ceeeeiiiidnooooo?ouuuuy?y";
      if (latinLead == 0xc3) {
        append(byte < 0xa0 ? capitals[byte - 0x80] : lowercase[byte - 0xa0]);
      } else {
        append(byte == 0xa1 ? '!' : '?');
      }
      latinLead = 0;
    } else if ((byte & 0xc0) != 0x80) {
      latinLead = 0;
      if (byte == 0xc2 || byte == 0xc3) {
        latinLead = byte;
      } else {
        append(byte >= 32 && byte <= 126 ? static_cast<char>(byte) : '?');
      }
    }
  }
};

Message bluetoothMessage;
Message usbMessage;

void showMessage(const Message& message);
void readMessages(Stream& source, Message& message, bool fromBluetooth);

void showMessage(const Message& message) {
  for (uint8_t row = 0; row < kRows; ++row) {
    lcd.setCursor(0, row);
    for (uint8_t column = 0; column < kColumns; ++column) {
      const uint8_t index = row * kColumns + column;
      lcd.write(index < message.length ? message.text[index] : ' ');
    }
  }
}

void readMessages(Stream& source, Message& message, bool fromBluetooth) {
  if (millis() - message.lastByteAt >= kFrameTimeoutMs) {
    message.reset();
  }

  while (source.available() > 0) {
    const int byte = source.read();
    if (byte < 0) {
      break;
    }
    message.lastByteAt = millis();
    if (byte == '\n') {
      const bool accepted = message.length > 0 && !message.tooLong;
      if (accepted) {
        showMessage(message);
      }
      if (fromBluetooth) {
        source.write(accepted ? 'K' : 'E');
      }
      Serial.println(accepted ? "LCD actualizado" : "Mensaje vacio o mayor de 32 caracteres");
      message.reset();
    } else if (byte != '\r') {
      message.accept(static_cast<uint8_t>(byte));
    }
  }
}

void setup() {
  Serial.begin(115200);
  lcd.begin(kColumns, kRows);
  lcd.print("Taller S14");
  lcd.setCursor(0, 1);
#if ESP_ARDUINO_VERSION_MAJOR >= 4
  const bool bluetoothStarted = bluetooth.begin(kBluetoothName) == BTStatus::OK;
#else
  const bool bluetoothStarted = bluetooth.begin(kBluetoothName);
#endif
  if (bluetoothStarted) {
    lcd.print("Bluetooth listo");
    Serial.println("Emparejar con ESP32_LCD_S14");
  } else {
    lcd.print("Error Bluetooth");
    Serial.println("No se pudo iniciar Bluetooth clasico SPP");
  }
}

void loop() {
  if (bluetooth.hasClient()) {
    readMessages(bluetooth, bluetoothMessage, true);
  } else {
    bluetoothMessage.reset();
  }
  readMessages(Serial, usbMessage, false);
  delay(5);
}
