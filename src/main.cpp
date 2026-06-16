/*
 * ESP32-S3 语音陪伴机器人 - 实验1: LCD屏幕测试
 * 开发板: Hiwonder Exploit S3 (ESP32-S3-WROOM-1U-N16R8)
 *
 * LCD: ST7789, 320x240, SPI接口
 * 背光: 通过 XL9555 I/O扩展器控制 (I2C地址0x20, 引脚14)
 *
 * 引脚配置 (参考xiaozhi项目):
 *   SPI: MOSI=GPIO47, SCK=GPIO21, CS=GPIO2, DC=GPIO3
 *   I2C: SDA=GPIO38, SCL=GPIO48 (连接XL9555)
 */

#include <Arduino.h>
#include <SPI.h>
#include <TFT_eSPI.h>
#include <Wire.h>

// XL9555 I/O扩展器配置
#define XL9555_I2C_ADDR   0x20
#define XL9555_SDA        38
#define XL9555_SCL        48
#define XL9555_BL_PIN     14  // 背光引脚

// XL9555 寄存器
#define XL9555_INPUT_PORT0   0x00
#define XL9555_INPUT_PORT1   0x01
#define XL9555_OUTPUT_PORT0  0x02
#define XL9555_OUTPUT_PORT1  0x03
#define XL9555_INVERT_PORT0  0x04
#define XL9555_INVERT_PORT1  0x05
#define XL9555_CONFIG_PORT0  0x06
#define XL9555_CONFIG_PORT1  0x07

TFT_eSPI tft = TFT_eSPI();

// 写XL9555寄存器
void xl9555_write(uint8_t reg, uint8_t value) {
    Wire.beginTransmission(XL9555_I2C_ADDR);
    Wire.write(reg);
    Wire.write(value);
    Wire.endTransmission();
}

// 读XL9555寄存器
uint8_t xl9555_read(uint8_t reg) {
    Wire.beginTransmission(XL9555_I2C_ADDR);
    Wire.write(reg);
    Wire.endTransmission(false);
    Wire.requestFrom((uint8_t)XL9555_I2C_ADDR, (uint8_t)1);
    return Wire.read();
}

// 初始化XL9555并开启背光
void xl9555_init() {
    Wire.begin(XL9555_SDA, XL9555_SCL, 400000);

    // 测试I2C通信
    Wire.beginTransmission(XL9555_I2C_ADDR);
    if (Wire.endTransmission() == 0) {
        Serial.println("XL9555 I2C设备找到!");
    } else {
        Serial.println("错误: XL9555 I2C设备未找到!");
        return;
    }

    // 读取当前配置
    uint8_t config1 = xl9555_read(XL9555_CONFIG_PORT1);
    Serial.printf("XL9555 CONFIG_PORT1 原始值: 0x%02X\n", config1);

    // 设置pin14为输出 (config寄存器中: 0=输出, 1=输入)
    // pin14 在 PORT1 (pin8-15 对应 PORT1 的 bit0-7)
    // pin14 对应 PORT1 的 bit6
    config1 &= ~(1 << 6);  // 清除bit6，设为输出
    xl9555_write(XL9555_CONFIG_PORT1, config1);

    // 读取当前输出状态
    uint8_t output1 = xl9555_read(XL9555_OUTPUT_PORT1);
    Serial.printf("XL9555 OUTPUT_PORT1 原始值: 0x%02X\n", output1);

    // 设置pin14为高电平 (开启背光)
    output1 |= (1 << 6);  // 设置bit6
    xl9555_write(XL9555_OUTPUT_PORT1, output1);

    // 验证
    uint8_t verify = xl9555_read(XL9555_OUTPUT_PORT1);
    Serial.printf("XL9555 OUTPUT_PORT1 写入后: 0x%02X\n", verify);

    // 同时开启音频放大器 (pin15, PORT1 bit7)
    output1 |= (1 << 7);
    xl9555_write(XL9555_OUTPUT_PORT1, output1);

    Serial.println("XL9555 背光已开启");
}

void setup() {
    Serial.begin(115200);
    delay(1000);
    Serial.println("\n========================================");
    Serial.println("ESP32-S3 LCD屏幕测试 - 实验1");
    Serial.println("开发板: Hiwonder Exploit S3");
    Serial.println("========================================");

    // 初始化XL9555并开启背光
    Serial.println("\n[步骤1] 初始化XL9555 I/O扩展器...");
    xl9555_init();

    // 初始化LCD
    Serial.println("\n[步骤2] 初始化ST7789 LCD...");
    tft.init();
    tft.setRotation(1);  // 横屏 320x240
    Serial.printf("LCD尺寸: %d x %d\n", tft.width(), tft.height());

    // 测试1: 红色全屏
    Serial.println("\n[步骤3] 显示测试图案...");
    Serial.println("  -> 红色全屏");
    tft.fillScreen(TFT_RED);
    delay(1000);

    // 测试2: 绿色全屏
    Serial.println("  -> 绿色全屏");
    tft.fillScreen(TFT_GREEN);
    delay(1000);

    // 测试3: 蓝色全屏
    Serial.println("  -> 蓝色全屏");
    tft.fillScreen(TFT_BLUE);
    delay(1000);

    // 测试4: 黑色全屏 + 白色文字
    Serial.println("  -> 文字显示测试");
    tft.fillScreen(TFT_BLACK);
    tft.setTextColor(TFT_WHITE, TFT_BLACK);
    tft.setTextSize(3);
    tft.setCursor(20, 30);
    tft.println("ESP32-S3");
    tft.setCursor(20, 70);
    tft.println("LCD Test OK!");

    tft.setTextSize(2);
    tft.setTextColor(TFT_YELLOW, TFT_BLACK);
    tft.setCursor(20, 120);
    tft.println("ST7789 320x240");

    tft.setTextColor(TFT_CYAN, TFT_BLACK);
    tft.setCursor(20, 150);
    tft.printf("Rotation: %d", tft.getRotation());

    // 绘制彩色矩形
    tft.fillRect(20, 180, 60, 40, TFT_RED);
    tft.fillRect(90, 180, 60, 40, TFT_GREEN);
    tft.fillRect(160, 180, 60, 40, TFT_BLUE);
    tft.fillRect(230, 180, 60, 40, TFT_YELLOW);

    Serial.println("\n========================================");
    Serial.println("LCD测试完成! 屏幕应显示彩色图案和文字");
    Serial.println("========================================");
}

void loop() {
    // 每秒更新计数，证明程序在运行
    static uint32_t count = 0;
    count++;

    tft.setTextColor(TFT_WHITE, TFT_BLACK);
    tft.setTextSize(2);
    tft.setCursor(20, 200);
    tft.printf("Loop: %lu", count);

    delay(1000);
}
