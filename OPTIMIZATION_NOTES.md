# 优化说明 (Optimization notes)

本次优化只涉及时序与数据传输，未改动菜单结构与用户交互逻辑。

## 1. OLED 刷新：跳过未变化的页（I2C 流量下降最明显）
- 原来：每 25ms 无论画面是否变化，都整屏 512 字节通过 I2C 发送。
- 现在：`src/Oled.cpp` 保存"已发送到屏幕的内容"副本，只发送变化的页；局部刷新同步副本；
  `init()` 后副本失效；约每 1.5 秒整屏重发一次，防止屏幕意外复位后残留旧画面。
- 主机端模拟 SSD1306 显存验证：4000 次随机操作，显存结果与原驱动完全一致。
  静止画面下每帧 I2C 数据量由约 512 字节降到约 8 字节。

## 2. 界面动画改为非阻塞（不再阻塞主循环）
- 原来：`show_warning`、`temp_mode_move`、`choose_options_move`、`error_temp_fix_page_move`、
  `temp_time_switch` 内部使用 `delay()` 或忙等循环，期间整个主循环停止（编码器轮询、物联网、串口都停）。
  其中温度校准等待最长可阻塞 20 秒以上。
- 现在：同一时间只进行一个动画的状态机，每次主循环最多推进一帧，动画期间其余模块照常运行。
  动画的触发条件与菜单逻辑保持不变，只把"循环里 delay"改成"按时间点推进"。
- 动画期间不做整屏刷新，避免覆盖动画画面；动画启动后从下一次循环开始绘制。

## 3. 开机联网改为非阻塞
- 原来：`setup()` 中 `power_on_conect()` 阻塞最长约 10 秒，期间主循环完全停止。
- 现在：`set_wifi` 改为状态机，由主循环逐步推进；联网期间界面让出显示（由联网动画绘制）；
  联网完成后再启动 Blinker。动画时序（滑入、点号、结果、停留）与原来保持一致。
- 顺带修复：原来若开机时 WiFi 已经连接，`wifi_conect_flg` 不会被置位，导致 `Blinker.run()` 永不执行。现已修复。
- 顺带修复：Blinker ID 格式错误时，原来仍会调用 `Blinker.run()`。现在只有 Blinker 成功启动后才运行。

## 4. 串口与调试输出
- 原来：`User.h` 中全局 `#define DEBUG` 生效，调试信息、Blinker 调试流、EEPROM 写入日志都会编译进固件。
- 现在：串口始终初始化（上位机指令和 PID 串口调参依赖它）；详细调试输出由 `DEBUG_VERBOSE` 控制，默认关闭。
  如需调试，取消 `include/User.h` 中 `//#define DEBUG_VERBOSE` 的注释。

## 5. EEPROM：数据未变化时不擦写 flash
- 原来：每次 `write_task` 都会擦写并提交整个配置结构体，期间关闭编码器中断。
- 现在：与上次写入或读取的副本比较，完全一致则跳过。

## 6. Blinker 模块精简
- 删除 `lib/Blinker/src/modules/painlessMesh` 与 `TaskScheduler`：经预处理器分析（使用本项目的宏定义），
  当前配置下这两者都不会被包含，且没有任何参与编译的源文件引用它们。
  删除前后的可达头文件集合完全一致。
- 保留 `ArduinoJson`、`mqtt`、`WebSockets`、`AsyncTCP`、`ESPAsyncTCP`、`base64`：均被当前配置用到，或被保留的代码引用。
- 注意：如果将来启用 Blinker 的子设备（SubDevice）功能，需要重新加回 painlessMesh。

## 7. 编译选项
- `platformio.ini` 增加 `build_flags = -O2`（原为 ESP8266 Arduino 默认的 -Os）。
  速度提升幅度与固件体积增加幅度需要实际编译后测量。

## 8. 删除未使用代码
- 删除 `lib/qf_lib/beat_task.*` 与 `lib/qf_lib/key_value_transation.*`：全工程没有调用。

## 9. 其他小清理
- `loop()` 中无实际作用的计数与延时代码已删除。
- `miot.run_task()` 移到界面刷新之前，以便联网期间跳过界面刷新。

## 有意保留的阻塞
- `uart_app.cpp` 中重启前的 `delay(1000~3000)`：用于让回复发送出去，之后马上重启，属于有意设计。
- `WiFiManager.cpp` 中的配置门户循环：这是用户主动进入的模态配置界面，阻塞是设计本身。
- 启动阶段的 `delay(100)` 与 `delay(1)`：用于硬件引脚检测与上电稳定，时间很短。

## 验证情况
- 已验证：OLED 驱动（主机端显存模拟，零差异）。
- 已通过语法检查：main、ui、set_wifi、eeprom_flash、Oled、PWM、ADC、Tick_IRQ、uart_app。
- 未能完整编译：`MIOT.cpp` 依赖完整 Blinker 库与 ESP8266 平台头文件，本环境无法编译；`EC11.cpp`、`WiFiManager.cpp` 的语法检查错误与原始文件相同（缺少平台符号），不是本次改动引入的。
- 未验证：动画时序、联网流程、EEPROM 行为、`-O2` 的固件大小与速度。需要用 PlatformIO 编译并在实机上检查：
  屏幕动画是否正常、开机联网界面与结果、设置保存后重启是否保留、串口 PID 调参、物联网连接。
