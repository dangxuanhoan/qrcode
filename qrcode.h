#ifndef QRCODE_H
#define QRCODE_H

#include <stdint.h>
#include <stdbool.h>

// Định nghĩa các chế độ (Modes) - Đây là phần còn thiếu gây ra lỗi
#define MODE_NUMERIC        0
#define MODE_ALPHANUMERIC   1
#define MODE_BYTE           2

// Định nghĩa mức độ sửa lỗi
#define ECC_LOW             0
#define ECC_MEDIUM          1
#define ECC_QUARTILE        2
#define ECC_HIGH            3

// Cấu hình phiên bản (0 có nghĩa là hỗ trợ tất cả các phiên bản từ 1-40)
#define LOCK_VERSION        0

typedef struct {
    uint8_t version;
    uint8_t size;
    uint8_t ecc;
    uint8_t mode;
    uint8_t mask;
    uint8_t *modules;
} QRCode;

#ifdef __cplusplus
extern "C" {
#endif

// Các hàm khai báo để file .ino có thể gọi
uint16_t qrcode_getBufferSize(uint8_t version);
int8_t qrcode_initBytes(QRCode *qrcode, uint8_t *modules, uint8_t version, uint8_t ecc, uint8_t *data, uint16_t length);
int8_t qrcode_initText(QRCode *qrcode, uint8_t *modules, uint8_t version, uint8_t ecc, const char *data);
bool qrcode_getModule(QRCode *qrcode, uint8_t x, uint8_t y);

#ifdef __cplusplus
}
#endif

#endif