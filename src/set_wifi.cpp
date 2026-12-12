#include "set_wifi.h"
#include "ui.h"
#include "User.h"
#include "user_datas.h"
#include "i18n.h"

set_wifi setwifi;

static const PROGMEM char *conect_wifi[8] = {"Connecting", "连接至网络", "啟動AT力場", "Verbinde...", "Connexion...", "接続中", "Connessione...", "Подключение..."};
static const PROGMEM char *wifi_ok[8] = {"Connected", "搞定", "力場全开", "Verbunden", "Connecté", "接続成功", "Connesso", "Подключено"};
static const PROGMEM char *wifi_fail[8] = {"Failed", "失败", "力場啟動失败", "Fehlgeschlagen", "Échec", "失敗", "Fallito", "Ошибка"};

void set_wifi::start_connect()
{
  WiFi.setAutoReconnect(true);
  x = 32;
  dot_x = 92;
  buf = 0;
  count = 0;
  connect_result = false;
  next_ms = 0;
  state = ST_SLIDE_IN;
}

// 返回 true 表示仍在进行中；连接结果通过 connect_ok() 获取
bool set_wifi::connect_task()
{
  if (state == ST_IDLE || state == ST_DONE)
    return false;

  uint32_t now = millis();
  if ((int32_t)(now - next_ms) < 0)
    return true;

  switch (state)
  {
  case ST_SLIDE_IN: // 标题从下向上滑入（原逻辑 x=32..8）
    oled.choose_clr(12, 0, 104, 4);
    i18n_text(12, x, conect_wifi[i18n_col()]);
    oled.choose_refresh(12, 0, 104, 4);
    if (--x <= 7)
    {
      WiFi.mode(WIFI_STA);
      Serial.println("Conect to WiFi:");
      Serial.println(WiFi.SSID());
      WiFi.begin();
      state = ST_WAIT;
    }
    next_ms = now;
    break;

  case ST_WAIT: // 每100ms检查一次连接状态，每500ms增加一个点
    if (WiFi.SSID() == "")
    {
      buf = 0;
      x = 32;
      state = ST_SLIDE_OUT;
      break;
    }
    count++;
    if (WiFi.status() == WL_CONNECTED)
    {
      buf = 1;
      x = 32;
      state = ST_SLIDE_OUT;
      break;
    }
    if (count == 5)
    {
      count = 0;
      buf++;
      if (buf == 20) // 约10秒超时
      {
        buf = 0;
        x = 32;
        state = ST_SLIDE_OUT;
        break;
      }
      oled.str(dot_x, 7, ".", 16, 1, 0);
      oled.choose_refresh(92, 0, 24, 4);
      dot_x += 8;
      if (dot_x == 116)
      {
        dot_x = 92;
        oled.choose_clr(92, 0, 24, 4);
      }
    }
    next_ms = now + 100;
    break;

  case ST_SLIDE_OUT: // 显示结果并滑出
    oled.choose_clr(8, 0, 120, 4);
    i18n_text(12, x, conect_wifi[i18n_col()]);
    if (i18n_col() == 2) // 找羊风格(繁体)保留原有排版
    {
      if (buf)
      {
        oled.str(24, x, "AT", 16, 1, 1);
        i18n_text(40, x, wifi_ok[2]);
      }
      else
      {
        oled.str(8, x, "AT", 16, 1, 1);
        i18n_text(24, x, wifi_fail[2]);
      }
    }
    else
    {
      i18n_text(48, x, buf ? wifi_ok[i18n_col()] : wifi_fail[i18n_col()]);
    }
    oled.choose_refresh(8, 0, 120, 4);
    if (--x <= 7)
    {
      state = ST_HOLD;
      next_ms = now + 500;
      break;
    }
    next_ms = now;
    break;

  case ST_HOLD:
    oled.roll(8, 0, 120, 4, 1, UP, 32);
    connect_result = (buf != 0);
    state = ST_DONE;
    return false;

  default:
    state = ST_IDLE;
    return false;
  }
  return true;
}
