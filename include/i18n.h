#ifndef _I18N_H_
#define _I18N_H_

/*
  多语言文字渲染
  - 字符串为 UTF-8；ASCII、拉丁字母(带重音)、西里尔字母为 8x16，中日文为 16x16
  - 文字超出屏幕宽度时自动横向滚动（跑马灯），每 40ms 移动 1 像素
  - 所有绘制直接写入显存，由调用方决定何时 oled.refresh()
*/

#include <Arduino.h>
#include "user_datas.h"

// 当前语言对应的字符串表列下标（0~7），由 user_datas.language / ui_style 决定
uint8_t i18n_col(void);

// 语言的母语名称（用于语言选择界面），下标为 lang_t
const char *i18n_lang_name(uint8_t lang);

// 字符串像素宽度
int16_t i18n_text_width(const char *s);

// 在 (x,y) 绘制文字，x/y 为左上角；超出 128 像素时滚动显示
void i18n_text(int16_t x, int16_t y, const char *s);

// 以 cx 为中心绘制文字；超过屏幕宽度时从左侧开始滚动
void i18n_text_center(int16_t cx, int16_t y, const char *s);

// 在 [x0, x1) 区域内水平居中绘制（用于左侧有图标的菜单标题）；放不下时从 x0 开始滚动
void i18n_text_center_range(int16_t x0, int16_t x1, int16_t y, const char *s);

// 格式化后绘制（同 i18n_text）
void i18n_printf(int16_t x, int16_t y, const char *fmt, ...);

#endif
