#ifndef _SET_WIFI_H_
#define _SET_WIFI_H_

#include <Arduino.h>

// 开机联网：非阻塞的状态机，由主循环逐步推进（连接期间界面动画不会阻塞其他任务）
class set_wifi
{
public:
    void start_connect();   // 开始连接
    bool connect_task();    // 每次循环调用；返回 true 表示仍在进行中
    bool connect_ok() { return connect_result; }

private:
    enum
    {
        ST_IDLE,
        ST_SLIDE_IN,
        ST_WAIT,
        ST_SLIDE_OUT,
        ST_HOLD,
        ST_DONE
    } state = ST_IDLE;
    int8_t x = 0;
    int8_t dot_x = 92;
    uint8_t buf = 0;
    uint8_t count = 0;
    uint32_t next_ms = 0;
    bool connect_result = false;
};

extern set_wifi setwifi;

#endif
