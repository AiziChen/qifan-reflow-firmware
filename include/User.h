#ifndef _User_H_
#define _User_H_

// 串口默认始终开启（上位机指令、PID串口调参依赖它）
// 取消注释可输出更多调试信息（Blinker调试流、EEPROM写入日志）
//#define DEBUG_VERBOSE

#include <Arduino.h>
#include <Ticker.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClientSecure.h>
#include <ESP8266WiFi.h>
#include <EEPROM.h>

#include "Oled.h"
#include "ui.h"
#include "EC11.h"
#include "Tick_IRQ.h"
#include "set_wifi.h"
#include "eeprom_flash.h"
#include "ADC.h"
#include "PWM.h"
#include "MIOT.h"
#include "WiFiManager.h"
#include "user_datas.h"

#include "uart_cmd.h"

#define HP_SOFTWARE_VERSION "2.4" // 1.67
#define JUST_OTA 0                // 0:重装所有数据升级 1:仅OTA更新保留数据

#endif
