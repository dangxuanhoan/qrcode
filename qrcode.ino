#include <GxEPD2_3C.h>
#include <Fonts/Pacifico_Regular16pt7b.h>
#include "qrcode.h"

// --- Cấu hình chân kết nối (ESP32-C3) ---
#define E_BUSY 0
#define E_RST  1
#define E_DC   3
#define E_CS   2
#define E_CLK  7
#define E_MOSI 6

GxEPD2_3C<GxEPD2_290_Z13c, GxEPD2_290_Z13c::HEIGHT> display(GxEPD2_290_Z13c(E_CS, E_DC, E_RST, E_BUSY));

// --- Biến lưu trữ dữ liệu ---
String myLabel  = "Hello!";          // Chữ hiển thị bên trái
String myQRData = "Dang Xuan Hoan";  // Nội dung mã QR

void setup() {
  Serial.begin(115200);
  SPI.begin(E_CLK, -1, E_MOSI, E_CS); // Khởi tạo SPI
  display.init(115200, true, 1500, false);
  display.setRotation(1);             // Xoay ngang màn hình
  
  updateDisplay();                    // Hiển thị lần đầu
  Serial.println("Cu phap: Loi nhan | Link QR");
}

void loop() {
  if (Serial.available() > 0) {
    String incoming = Serial.readStringUntil('\n');
    incoming.trim();
    
    if (incoming.length() > 0) {
      int sep = incoming.indexOf('|'); // Tìm vị trí dấu phân cách
      if (sep != -1) {
        myLabel  = incoming.substring(0, sep);
        myQRData = incoming.substring(sep + 1);
        myLabel.trim(); myQRData.trim();
      } else {
        myLabel = myQRData = incoming; // Nếu không có '|', gán cả 2 bằng nhau
      }
      updateDisplay(); // Cập nhật màn hình
    }
  }
}

// --- Hàm vẽ mã QR ---
void drawQR(String text, int xOff, int yOff, int scale) {
  QRCode qrcode;
  uint8_t qData[qrcode_getBufferSize(3)]; 
  qrcode_initText(&qrcode, qData, 3, ECC_LOW, text.c_str());

  for (uint8_t y = 0; y < qrcode.size; y++) {
    for (uint8_t x = 0; x < qrcode.size; x++) {
      if (qrcode_getModule(&qrcode, x, y)) {
        display.fillRect(xOff + (x * scale), yOff + (y * scale), scale, scale, GxEPD_BLACK);
      }
    }
  }
}

// --- Hàm in chữ tự động xuống dòng ---
void printWrappedText(String text, int x, int y, int maxWidth) {
  display.setCursor(x, y);
  String line = "";
  
  for (char c : text) {
    line += c;
    int16_t x1, y1; uint16_t w, h;
    display.getTextBounds(line, x, y, &x1, &y1, &w, &h);
    
    if (w > maxWidth) { // Nếu vượt giới hạn vùng chữ
      display.println(line.substring(0, line.length() - 1));
      line = String(c);
    }
  }
  display.print(line);
}

// --- Hàm cập nhật màn hình ---
void updateDisplay() {
  display.setFullWindow();
  display.firstPage();
  do {
    display.fillScreen(GxEPD_WHITE);
    
    // 1. Vẽ khung viền & Vách ngăn
    display.drawRect(0, 0, 296, 128, GxEPD_RED);
    display.drawFastVLine(198, 10, 108, GxEPD_BLACK);

    // 2. Vẽ QR Code (Bên phải)
    drawQR(myQRData, 204, 20, 3);

    // 3. Vẽ Lời nhắn (Bên trái)
    display.setFont(&Pacifico_Regular16pt7b);
    display.setTextColor(GxEPD_BLACK);
    printWrappedText(myLabel, 10, 55, 180);

  } while (display.nextPage());
}