#include "i18n.h"

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#include "Oled.h"
#include "oledfont.h"
#include "i18n_font8.h"
#include "user_datas.h"

#define I18N_SCROLL_MS 40  // 滚动速度：每 40ms 移动 1 像素
#define I18N_SCROLL_GAP 16 // 循环滚动时两段文字之间的间距
#define I18N_SCREEN_W 128
#define I18N_SCREEN_H 32

static const char *const lang_names[LANG_COUNT] = {
    "English", "中文", "Deutsch", "Français", "日本語", "Italiano", "Русский"};

const char *i18n_lang_name(uint8_t lang)
{
    return (lang < LANG_COUNT) ? lang_names[lang] : lang_names[LANG_EN];
}

// 字符串表列：0 英文，1 简体中文，2 繁体中文(找羊风格)，3 德语，4 法语，5 日语，6 意大利语，7 俄语
uint8_t i18n_col(void)
{
    switch (user_datas.language)
    {
    case LANG_ZH:
        return (user_datas.ui_style == UI_STYLE_ZHAOYANG) ? 2 : 1;
    case LANG_DE:
        return 3;
    case LANG_FR:
        return 4;
    case LANG_JA:
        return 5;
    case LANG_IT:
        return 6;
    case LANG_RU:
        return 7;
    default:
        return 0;
    }
}

// ---------- 字符解码 ----------
enum
{
    G_BLANK,  // 无字形：占 8 像素空白
    G_ASCII,  // F8X16 中的 ASCII
    G_EXT8,   // F8X16_EXT 中的拉丁/西里尔字母
    G_CJK16   // cfont16 中的 16x16 汉字/假名
};

typedef struct
{
    uint8_t kind;
    uint16_t idx;
    uint8_t len; // UTF-8 字节数
} glyph_ref_t;

static glyph_ref_t decode_char(const char *s)
{
    glyph_ref_t g = {G_BLANK, 0, 1};
    uint8_t b0 = (uint8_t)s[0];

    if (b0 < 0x80)
    {
        if (b0 >= 32 && b0 <= 126)
        {
            g.kind = G_ASCII;
            g.idx = b0 - 32;
        }
        return g;
    }
    if ((b0 & 0xE0) == 0xC0 && (uint8_t)s[1] != 0)
    {
        g.len = 2;
        uint32_t cp = ((uint32_t)(b0 & 0x1F) << 6) | ((uint8_t)s[1] & 0x3F);
        int idx = ext8_index(cp);
        if (idx >= 0)
        {
            g.kind = G_EXT8;
            g.idx = (uint16_t)idx;
        }
        return g;
    }
    if ((b0 & 0xF0) == 0xE0 && (uint8_t)s[1] != 0 && (uint8_t)s[2] != 0)
    {
        g.len = 3;
        uint16_t n = sizeof(cfont16) / sizeof(typFNT_GB16);
        for (uint16_t i = 0; i < n; i++)
        {
            if (memcmp(cfont16[i].Index, s, 3) == 0)
            {
                g.kind = G_CJK16;
                g.idx = i;
                break;
            }
        }
        return g;
    }
    return g;
}

static int16_t advance_of(glyph_ref_t g)
{
    return (g.kind == G_CJK16) ? 16 : 8;
}

int16_t i18n_text_width(const char *s)
{
    int16_t w = 0;
    while (*s)
    {
        glyph_ref_t g = decode_char(s);
        w += advance_of(g);
        s += g.len;
    }
    return w;
}

// ---------- 像素绘制 ----------
// 只点亮字形中的白色像素，不清除背景；x 小于 clip_l 的部分被裁掉（滚动时左侧留白）
static void put_px(int16_t x, int16_t y, int16_t clip_l)
{
    if (x < clip_l || x >= I18N_SCREEN_W || y < 0 || y >= I18N_SCREEN_H)
        return;
    oled.point((uint8_t)x, (uint8_t)y, 1);
}

// 8x16：g 为 16 字节，前 8 字节上半页、后 8 字节下半页，每字节低位在上
static void draw8(int16_t x, int16_t y, const uint8_t *g, int16_t clip_l)
{
    for (uint8_t c = 0; c < 8; c++)
    {
        for (uint8_t r = 0; r < 16; r++)
        {
            if ((g[(r >> 3) * 8 + c] >> (r & 7)) & 1)
                put_px(x + c, y + r, clip_l);
        }
    }
}

// 16x16：g 为 32 字节，前 16 字节上半页、后 16 字节下半页，每字节低位在上
static void draw16(int16_t x, int16_t y, const uint8_t *g, int16_t clip_l)
{
    for (uint8_t c = 0; c < 16; c++)
    {
        for (uint8_t r = 0; r < 16; r++)
        {
            if ((g[(r >> 3) * 16 + c] >> (r & 7)) & 1)
                put_px(x + c, y + r, clip_l);
        }
    }
}

// 从 x 开始绘制整串，返回绘制后的 x 坐标
static int16_t draw_run(int16_t x, int16_t y, const char *s, int16_t clip_l)
{
    while (*s)
    {
        glyph_ref_t g = decode_char(s);
        switch (g.kind)
        {
        case G_ASCII:
            draw8(x, y, &F8X16[g.idx * 16], clip_l);
            break;
        case G_EXT8:
            draw8(x, y, F8X16_EXT[g.idx], clip_l);
            break;
        case G_CJK16:
            draw16(x, y, (const uint8_t *)cfont16[g.idx].Msk, clip_l);
            break;
        default:
            break;
        }
        x += advance_of(g);
        s += g.len;
    }
    return x;
}

void i18n_text(int16_t x, int16_t y, const char *s)
{
    int16_t w = i18n_text_width(s);

    if (x + w <= I18N_SCREEN_W)
    {
        draw_run(x, y, s, 0);
        return;
    }

    // 跑马灯：文字循环向左滚动，三段副本保证屏幕区域始终被覆盖
    int16_t loop = w + I18N_SCROLL_GAP;
    int16_t offset = (int16_t)((millis() / I18N_SCROLL_MS) % (uint32_t)loop);
    for (int8_t k = -1; k <= 1; k++)
        draw_run(x - offset + k * loop, y, s, x);
}

void i18n_text_center(int16_t cx, int16_t y, const char *s)
{
    int16_t w = i18n_text_width(s);
    int16_t x = (w >= I18N_SCREEN_W) ? 0 : cx - w / 2;
    if (x < 0)
        x = 0;
    i18n_text(x, y, s);
}

void i18n_text_center_range(int16_t x0, int16_t x1, int16_t y, const char *s)
{
    int16_t w = i18n_text_width(s);
    int16_t avail = x1 - x0;
    int16_t x = (w >= avail) ? x0 : x0 + (avail - w) / 2;
    i18n_text(x, y, s); // 超出区域时 x0 为左边界，超出部分被 clip 掉并滚动
}

void i18n_printf(int16_t x, int16_t y, const char *fmt, ...)
{
    char buf[64];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    i18n_text(x, y, buf);
}
