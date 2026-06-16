/*
 * ESP32-S3 最底层测试 - 不用TFT_eSPI，直接用SPI发送数据
 * 测试SPI引脚是否正常，LCD是否能响应
 */

#include <Arduino.h>
#include <SPI.h>

#define LCD_CS   2
#define LCD_DC   3
#define LCD_SCK  21
#define LCD_MOSI 47

// 发送命令到LCD
void lcd_cmd(uint8_t cmd) {
    digitalWrite(LCD_DC, LOW);   // DC=0 表示命令
    digitalWrite(LCD_CS, LOW);
    SPI.transfer(cmd);
    digitalWrite(LCD_CS, HIGH);
}

// 发送数据到LCD
void lcd_data(uint8_t data) {
    digitalWrite(LCD_DC, HIGH);  // DC=1 表示数据
    digitalWrite(LCD_CS, LOW);
    SPI.transfer(data);
    digitalWrite(LCD_CS, HIGH);
}

// 发送多字节数据
void lcd_data_multi(const uint8_t* data, int len) {
    digitalWrite(LCD_DC, HIGH);
    digitalWrite(LCD_CS, LOW);
    for (int i = 0; i < len; i++) {
        SPI.transfer(data[i]);
    }
    digitalWrite(LCD_CS, HIGH);
}

// 填充全屏单色
void lcd_fill(uint16_t color) {
    // 设置窗口 320x240
    lcd_cmd(0x2A); // Column address set
    lcd_data(0x00); lcd_data(0x00); // Start col = 0
    lcd_data(0x01); lcd_data(0x3F); // End col = 319

    lcd_cmd(0x2B); // Row address set
    lcd_data(0x00); lcd_data(0x00); // Start row = 0
    lcd_data(0x00); lcd_data(0xEF); // End row = 239

    lcd_cmd(0x2C); // Memory write

    uint8_t hi = color >> 8;
    uint8_t lo = color & 0xFF;

    digitalWrite(LCD_DC, HIGH);
    digitalWrite(LCD_CS, LOW);
    for (int i = 0; i < 320 * 240; i++) {
        SPI.transfer(hi);
        SPI.transfer(lo);
    }
    digitalWrite(LCD_CS, HIGH);
}

// ST7789 初始化序列
void lcd_init() {
    Serial.println("  硬件复位...");
    // 没有RST引脚，用软件复位
    lcd_cmd(0x01); // Software reset
    delay(150);

    Serial.println("  发送初始化命令...");
    lcd_cmd(0x11); // Sleep out
    delay(120);

    lcd_cmd(0x36); // Memory access control
    lcd_data(0x70); // 横屏 RGB

    lcd_cmd(0x3A); // Pixel format
    lcd_data(0x55); // 16-bit RGB565

    lcd_cmd(0x21); // Display inversion on (ST7789需要)
    lcd_cmd(0x29); // Display on
    delay(50);

    Serial.println("  ✅ LCD初始化完成");
}

void setup() {
    Serial.begin(115200);
    delay(500);

    Serial.println("\n========================================");
    Serial.println("ESP32-S3 SPI底层测试 (不用TFT_eSPI)");
    Serial.println("========================================");

    // 初始化引脚
    Serial.println("\n[步骤1] 初始化SPI引脚...");
    pinMode(LCD_CS, OUTPUT);
    pinMode(LCD_DC, OUTPUT);
    digitalWrite(LCD_CS, HIGH);
    digitalWrite(LCD_DC, HIGH);
    Serial.printf("  CS=GPIO%d, DC=GPIO%d, SCK=GPIO%d, MOSI=GPIO%d\n",
                  LCD_CS, LCD_DC, LCD_SCK, LCD_MOSI);

    // 初始化SPI
    Serial.println("\n[步骤2] 初始化SPI总线...");
    SPI.begin(LCD_SCK, -1, LCD_MOSI, LCD_CS); // SCK, MISO(-1), MOSI, CS
    SPI.setFrequency(40000000); // 40MHz
    SPI.setDataMode(SPI_MODE0);
    Serial.println("  ✅ SPI初始化完成");

    // 初始化LCD
    Serial.println("\n[步骤3] 初始化ST7789 LCD...");
    lcd_init();

    // 测试颜色
    Serial.println("\n[步骤4] 颜色测试...");
    Serial.println("  红色...");
    lcd_fill(0xF800); // 红色
    delay(1000);

    Serial.println("  绿色...");
    lcd_fill(0x07E0); // 绿色
    delay(1000);

    Serial.println("  蓝色...");
    lcd_fill(0x001F); // 蓝色
    delay(1000);

    Serial.println("  白色...");
    lcd_fill(0xFFFF); // 白色
    delay(1000);

    Serial.println("\n========================================");
    Serial.println("✅ 全部测试完成!");
    Serial.println("========================================");
}

void loop() {
    // 什么都不做
    delay(1000);
}
