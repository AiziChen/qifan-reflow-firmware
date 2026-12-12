#include "User.h"
#include "bmp.h"
#include "i18n.h"

// 菜单标题区域左边界：左侧图标占 x=12~44，文字从 52 开始
#define PAGE2_TEXT_X0 52

UI ui;
extern Ticker adc_max_temp_tic;

typedef enum
{
    temp_mode_menu_num,      // 温度模式
    backflow_menu_num,       // 回流参数
    set_temp_time_menu_num,  // 恒温时长
    error_temp_fix_num,      // 温度校准
    iot_menu_num,            // 物联网
    oled_light_menu_num,     // 屏幕亮度
    fan_set_menu_num,        // 风扇设置
    enc_mode_menu_num,       // 旋转方向
    ui_style_menu_num,       // 界面风格
    language_menu_num,       // 界面语言
    pid_menu_num,            // 参数整定
    use_menu_num,            // 使用说明
    resume_factory_menu_num, // 恢复出厂
    about_menu_num,          // 关于
    back_menu_num,           // 返回
    page2_menu_num_max
} page2_menu_num_type;

static int8_t page_num = 0;

/*菜单页定义*/
static int8_t page2_menu_num = 0;
static int8_t page2_move_tmp = 0;
static int8_t page2_move_flg = 0;
static user_datas_t user_datas_tmp;
static uint8_t lang_sel_tmp = 0; // 语言选择界面的临时选项

extern void PWM_PID_SYNC();

const PROGMEM char *page2_str_ptr[15][8] = {
    {"Mode", "温控模式", "溫控模式", "Modus", "Mode", "モード", "Modalità", "Режим"},
    {"Reflow", "回流参数", "回流參數", "Reflow", "Reflow", "リフロー", "Reflow", "Оплавл."},
    {"Constant", "恒温参数", "恆溫參數", "Konstant", "Constant", "恒温", "Costante", "Постоян."},
    {"Calibration", "温度校准", "溫度校准", "Kalibrierung", "Étalonnage", "温度校正", "Calibrazione", "Калибровка"},
    {"IoT", "物联网", "物聯網", "IoT", "IoT", "IoT", "IoT", "IoT"},
    {"Brightness", "屏幕亮度", "屏幕亮度", "Helligkeit", "Luminosité", "明るさ", "Luminosità", "Яркость"},
    {"Fan", "风扇设置", "風扇設置", "Lüfter", "Ventilateur", "ファン", "Ventola", "Вентилятор"},
    {"Rotation", "旋转方向", "旋轉方向", "Drehrichtung", "Sens rotation", "回転方向", "Rotazione", "Вращение"},
    {"UI style", "界面风格", "界面風格", "UI-Stil", "Style UI", "UIスタイル", "Stile UI", "Стиль UI"},
    {"Language", "语言", "語言", "Sprache", "Langue", "言語", "Lingua", "Язык"},
    {"PID tune", "参数整定", "參數整定", "PID-Tuning", "Réglage PID", "PID調整", "Taratura PID", "Настр. PID"},
    {"Manual", "使用说明", "使用說明", "Anleitung", "Notice", "取扱説明", "Manuale", "Инструкция"},
    {"Reset", "恢复出厂", "恢復出廠", "Zurücksetzen", "Réinitial.", "初期化", "Ripristino", "Сброс"},
    {"About", "关于", "關於", "Info", "À propos", "情報", "Info", "О системе"},
    {"Back", "返回", "返回", "Zurück", "Retour", "戻る", "Indietro", "Назад"}};

const unsigned char *page2_bmp_ptr[] = {
    page2_bmp_mode,
    page2_bmp_line,
    page2_bmp_timer,
    page2_bmp_temp,
    page2_bmp_iot,
    page2_bmp_light,
    page2_bmp_fan,
    page2_bmp_enc_rotation,
    page2_bmp_ui_style,
    page2_bmp_ui_style, // 界面语言(复用界面风格图标)
    page2_bmp_pid,
    page2_bmp_useinfo,
    page2_bmp_factory,
    page2_bmp_about,
    page2_bmp_back};
/************************/

/*设置页定义*/
static int8_t page3_switch_flg = 0;

static const PROGMEM char *back_option[8] = {"Back", "返回", "返回", "Zurück", "Retour", "戻る", "Indietro", "Назад"};
static const PROGMEM char *mode_reflow_short[8] = {"Reflow", "回流", "回流", "Reflow", "Reflow", "リフロー", "Reflow", "Оплавл."};
static const PROGMEM char *mode_const_short[8] = {"Const.", "恒温", "恆溫", "Konst.", "Const.", "恒温", "Cost.", "Постоян."};
static const PROGMEM char *tip_reflow_1[8] = {"Set reflow params", "回流模式请到菜", "回流模式請到菜", "Reflow: Werte", "Réglez le reflow", "リフロー設定は", "Reflow: imposta", "Пайка: настройка"};
static const PROGMEM char *tip_reflow_2[8] = {"in the menu", "单内设置参数", "單內設置參數", "im Menü", "dans le menu", "メニューで", "nel menu", "в меню"};
static const PROGMEM char *menu0_option0[8] = {"Reflow mode", "回流焊模式", "回流焊模式", "Reflow-Modus", "Mode reflow", "リフロー", "Modalità reflow", "Режим пайки"};
static const PROGMEM char *menu0_option1[8] = {"Constant", "恒温模式", "恆溫模式", "Konstant", "Constant", "恒温", "Costante", "Постоянный"};
static const PROGMEM char *menu1_option0[8] = {"Soak zone", "活性区", "活性區", "Haltezone", "Zone palier", "予熱区", "Zona soak", "Зона выдержки"};
static const PROGMEM char *menu1_option1[8] = {"Reflow zone", "回流区", "回流區", "Reflowzone", "Zone reflow", "リフロー区", "Zona reflow", "Зона пайки"};
static const PROGMEM char *menu1_option_s[8] = {"s", "秒", "秒", "s", "s", "秒", "s", "с"};
static const PROGMEM char *menu1_option_t[8] = {"C", "摄", "攝", "C", "C", "摂", "C", "C"};
static int8_t temp_mode0_option = 0; // 回流曲线设置项 0：活性区温度 1：活性区时间 2：回流区温度 3：回流区时间, 4：保存 5：丢弃

static const char *menu2_option0[8] = {"min", "分钟", "分鐘", "Min.", "min", "分", "min", "мин"};

static const PROGMEM char *menu3_option0_0[8] = {"Feature OFF", "功能已关闭", "功能已關閉", "Funktion aus", "Désactivé", "機能オフ", "Funzione OFF", "Выключено"};
static const PROGMEM char *menu3_option0_1[8] = {"Feature ON", "功能已开启", "功能已開啟", "Funktion ein", "Activé", "機能オン", "Funzione ON", "Включено"};
static const PROGMEM char *menu3_option1_0[8] = {"Set network key", "配置网络密匙", "配置網絡密匙", "WLAN-Schlüssel", "Clé WiFi", "ネット鍵設定", "Chiave WiFi", "Ключ WiFi"};
static const PROGMEM char *menu3_option1_1[8] = {"Join hotspot", "请连接至热点", "請鏈接至熱點", "Mit Hotspot verbinden", "Connexion hotspot", "ホットスポット接続", "Connetti all'hotspot", "Подкл. к точке"};
static const PROGMEM char *menu3_option1_2[8] = {"QF_HP", "QF_HP", "QF_HP", "QF_HP", "QF_HP", "QF_HP", "QF_HP", "QF_HP"};
static const PROGMEM char *menu5_option0_0[8] = {"Unplug and re-plug power if it won't start", "无法开机时转转编码器重新插电试试", "無法開機時轉轉編碼器重新插電試試", "Bei Startproblemen Netz neu einstecken", "Si ça ne démarre pas, rebranchez", "起動しない時は電源を入れ直して", "Se non si accende, ricollega la rete", "Не включается? Переподключите питание"};
static const PROGMEM char *menu5_option0_1[8] = {"Just smile :)", "只要微笑就好了", "只要微笑就好了", "Einfach lächeln", "Souriez, ça suffit", "笑顔でいましょう", "Basta sorridere", "Просто улыбнитесь"};
static const PROGMEM char *menu6_option0_0[8] = {"QF-HP Heater", "启凡科创QF-HP", "汎用恆溫加熱台", "QF-HP Heizplatte", "Plaque QF-HP", "QF-HP加熱台", "Piastra QF-HP", "Нагреватель QF-HP"};
static const PROGMEM char *menu6_option0_1[8] = {"SV:" HP_SOFTWARE_VERSION " HV:%1d.0", "SV:" HP_SOFTWARE_VERSION " HV:%1d.0", "SV:" HP_SOFTWARE_VERSION " HV:%1d.0", "SV:" HP_SOFTWARE_VERSION " HV:%1d.0", "SV:" HP_SOFTWARE_VERSION " HV:%1d.0", "SV:" HP_SOFTWARE_VERSION " HV:%1d.0", "SV:" HP_SOFTWARE_VERSION " HV:%1d.0", "SV:" HP_SOFTWARE_VERSION " HV:%1d.0"};
static const PROGMEM char *menu7_option0_0[8] = {"Nominal temp", "标称温度", "標準溫度", "Nenntemperatur", "Temp. nominale", "基準温度", "Temp. nominale", "Номин. темп."};
static const PROGMEM char *menu7_option0_1[8] = {"Auto calibrate", "自动校准", "自動校準", "Auto-Kalibrierung", "Étalonnage auto", "自動校正", "Calibr. auto", "Автокалибровка"};
static const PROGMEM char *menu7_option0_2[8] = {":   `", ":   `", ":   `", ":   `", ":   `", ":   `", ":   `", ":   `"};
static const PROGMEM char *menu7_option0_3[8] = {"After calibration", "校准结束后将", "校準結束後將", "Nach Kalibrierung", "Après calibration", "校正後に", "Dopo la calibrazione", "После калибровки"};
static const PROGMEM char *menu7_option0_4[8] = {"returns automatically", "自动返回", "自動返回", "automatisch zurück", "retour automatique", "自動で戻る", "torna in automatico", "вернётся сам"};

static const PROGMEM char *app_fan_option0_0[8] = {"Auto cooling ON", "开启自动降温", "開啟自動降溫", "Auto-Kühlung an", "Refroid. auto ON", "自動冷却 ON", "Raffredd. auto ON", "Автоохлажд. ВКЛ"};
static const PROGMEM char *app_fan_option0_1[8] = {"Auto cooling OFF", "关闭自动降温", "關閉自動降溫", "Auto-Kühlung aus", "Refroid. auto OFF", "自動冷却 OFF", "Raffredd. auto OFF", "Автоохлажд. ВЫКЛ"};
static const PROGMEM char *app_factory_option0_0[8] = {"Factory reset", "恢复出厂设置", "恢復出廠設置", "Werkseinstellung", "Réinit. usine", "初期化", "Ripristino", "Сброс настроек"};
static const PROGMEM char *app_enc_rotation_option0_0[8] = {"Forward", "正向滚动", "正向滾動", "Vorwärts", "Avant", "正方向", "Avanti", "Вперёд"};
static const PROGMEM char *app_enc_rotation_option0_1[8] = {"Reverse", "反向滚动", "反向滾動", "Rückwärts", "Arrière", "逆方向", "Inverso", "Обратно"};
static const PROGMEM char *app_ui_style_option0_0[8] = {"Default style", "官方默认风格", "官方默认风格", "Standard-Stil", "Style standard", "標準スタイル", "Stile standard", "Стандартный"};
static const PROGMEM char *app_ui_style_option0_1[8] = {"Zhaoyang style", "找羊初號機", "找羊初號機", "Zhaoyang-Stil", "Style Zhaoyang", "找羊スタイル", "Stile Zhaoyang", "Стиль Чжаояна"};
static const PROGMEM char *app_pid_option0_0[8] = {"P:%02.1f", "比例系数P:%02.1f", "比例係數P:%02.1f", "Kp:%02.1f", "Kp:%02.1f", "比例P:%02.1f", "Kp:%02.1f", "Kp:%02.1f"};
static const PROGMEM char *app_pid_option0_1[8] = {"I low:%02.1f", "低温积分I:%02.1f", "低溫積分I:%02.1f", "Ki niedrig:%02.1f", "I bas:%02.1f", "低温I:%02.1f", "I bassa:%02.1f", "Ki низк:%02.1f"};
static const PROGMEM char *app_pid_option0_2[8] = {"I high:%02.1f", "高温积分I:%02.1f", "高溫積分I:%02.1f", "Ki hoch:%02.1f", "I haut:%02.1f", "高温I:%02.1f", "I alta:%02.1f", "Ki выс:%02.1f"};
static const PROGMEM char *app_pid_option0_3[8] = {"D:%02.1f", "微分系数D:%02.1f", "微分係數D:%02.1f", "Kd:%02.1f", "D:%02.1f", "微分D:%02.1f", "D:%02.1f", "Kd:%02.1f"};
static const PROGMEM char *app_pid_option0_4[8] = {"Now T:%d`", "当前温度T:%d`", "當前溫度T:%d`", "Ist T:%d`", "Act T:%d`", "現在T:%d`", "Att T:%d`", "Тек T:%d`"};
static int8_t app_pid_option = 0; // 0: P 1: I 2: D

// 非阻塞动画状态机（同一时间只进行一个动画）
typedef enum
{
    ANIM_NONE,
    ANIM_TEMP_MODE,
    ANIM_CIRCLE,
    ANIM_SCROLL,
    ANIM_CAL,
    ANIM_WARN_UP,
    ANIM_WARN_HOLD,
    ANIM_WARN_DOWN,
    ANIM_TIME_SWITCH,
} ui_anim_t;
static ui_anim_t anim_kind = ANIM_NONE;
static int16_t anim_pos = 0;     // 当前帧的位置（y或tmp）
static int8_t anim_dir = 0;      // 每帧位置增量
static uint8_t anim_cnt = 0;     // 剩余帧数
static bool anim_then_cal = 0;   // 滚动结束后是否进入温度校准
static uint32_t anim_next_ms = 0; // 下一帧绘制时间点

/************************/

/**
 * @brief 非阻塞动画的逐帧推进：到达时间点才绘制下一帧，动画结束后恢复正常界面
 */
void UI::anim_step()
{
    uint32_t now = millis();
    if ((int32_t)(now - anim_next_ms) < 0)
        return;

    switch (anim_kind)
    {
    case ANIM_TEMP_MODE:
        oled.choose_clr(69, 0, 32, 2);
        if (user_datas.pwm_temp_mode == Re_So)
        {
            i18n_text(69, anim_pos + 16, mode_reflow_short[i18n_col()]);
            i18n_text(69, anim_pos, mode_const_short[i18n_col()]);
        }
        else
        {
            i18n_text(69, anim_pos, mode_reflow_short[i18n_col()]);
            i18n_text(69, anim_pos + 16, mode_const_short[i18n_col()]);
        }
        oled.choose_refresh(69, 0, 32, 2);
        anim_next_ms = now + 8;
        if (anim_pos <= -16)
            anim_kind = ANIM_NONE;
        else
            anim_pos--;
        break;

    case ANIM_CIRCLE:
        oled.choose_clr(118, 0, 9, 4);
        oled.BMP(118, anim_pos, circle_kong);
        oled.choose_refresh(118, 0, 9, 4);
        anim_pos += anim_dir;
        anim_next_ms = now + 10;
        if (--anim_cnt == 0)
            anim_kind = ANIM_NONE;
        break;

    case ANIM_SCROLL:
        oled.clr();
        show_page(0, anim_pos, 3);
        i18n_text(0, anim_pos + 32, menu7_option0_3[i18n_col()]);
        i18n_text(0, anim_pos + 48, menu7_option0_4[i18n_col()]);
        oled.BMP(95, anim_pos + 34, 32, 28, heating, 1);
        oled.num(64, anim_pos + 48, adc.now_temp, 3, 16, LEFT, 1);
        oled.refresh();
        anim_pos += anim_dir;
        anim_next_ms = now;
        if (--anim_cnt == 0)
        {
            if (anim_then_cal)
            {
                // 开始温度校准（与原逻辑一致）
                anim_then_cal = 0;
                adc.adc_max_temp_auto_flg = 0;
                digitalWrite(PWM_IO, HIGH);
                adc_max_temp_tic.attach(20, adc_max_temp_auto_feed);
                error_temp_fix_page_buf = 4;
                anim_kind = ANIM_CAL;
                anim_next_ms = now;
            }
            else
            {
                anim_kind = ANIM_NONE;
            }
        }
        break;

    case ANIM_CAL:
        if (error_temp_fix_page_buf != 4 || adc.adc_max_temp_auto())
        {
            // 校准完成或被打断：收尾后向上滚动回到正常页面
            digitalWrite(PWM_IO, LOW);
            adc_max_temp_tic.detach();
            error_temp_fix_page_buf = 2;
            adc.adc_max_temp_auto_flg = 1;
            anim_kind = ANIM_SCROLL;
            anim_pos = -32;
            anim_dir = 1;
            anim_cnt = 33;
            anim_then_cal = 0;
            anim_next_ms = now;
            break;
        }
        oled.choose_clr(64, 2, 24, 2);
        oled.num(64, 16, adc.now_temp, 3, 16, LEFT, 1);
        oled.refresh();
        anim_next_ms = now + 1000;
        break;

    case ANIM_WARN_UP:
        oled.clr();
        show_page(0, anim_pos, 4);
        show_page(0, anim_pos - 32, 1);
        oled.refresh();
        anim_pos--;
        anim_next_ms = now + 1;
        if (--anim_cnt == 0)
        {
            anim_kind = ANIM_WARN_HOLD;
            anim_next_ms = now + 1000;
        }
        break;

    case ANIM_WARN_HOLD:
        anim_kind = ANIM_WARN_DOWN;
        anim_pos = 0;
        anim_cnt = 32;
        anim_next_ms = now;
        break;

    case ANIM_WARN_DOWN:
        oled.clr();
        show_page(0, anim_pos, 4);
        show_page(0, anim_pos - 32, 1);
        oled.refresh();
        anim_pos++;
        anim_next_ms = now + 1;
        if (--anim_cnt == 0)
            anim_kind = ANIM_NONE;
        break;

    case ANIM_TIME_SWITCH:
        oled.choose_clr(69, 2, 24, 2);
        if (pwm.temp_reached_flg)
            oled.num(93, anim_pos, temp_time_buf, 3, 16, RIGHT, 1);
        else
            oled.num(93, anim_pos, user_datas.pwm_temp_buf, 3, 16, RIGHT, 1);
        oled.choose_refresh(69, 2, 24, 2);
        anim_pos--;
        anim_next_ms = now + 10;
        if (--anim_cnt == 0)
            anim_kind = ANIM_NONE;
        break;

    default:
        anim_kind = ANIM_NONE;
        break;
    }
}

/**
 * @brief 循环处理任务
 */
void UI::run_task()
{
    // 动画进行中：每次循环只推进一帧就返回，编码器、物联网、串口等其余模块照常运行
    if (anim_kind != ANIM_NONE)
    {
        anim_step();
        return;
    }

    wake_sleep_page();

    if (oled_sleep_flg)
        return;
    switch (page_num)
    {
    case 1:
        temp_move();
        temp_mode_move();
        heat_move();
        temp_time_switch();
        if (show_warning_flg && anim_kind == ANIM_NONE)
        {
            show_warning();
            show_warning_flg = 0;
        }
        page2_move_flg = 0;
        break;
    case 2:
        page2_move();
        break;
    case 3:
        page3_switch();
        blinker_config();
        error_temp_fix_page_move();
        choose_options_move();
        page2_move_flg = 0;
        break;
    }

    // 刚启动的动画从下一次循环开始绘制，避免本次整屏刷新覆盖动画
    if (anim_kind != ANIM_NONE)
        return;

    if (page2_move_flg)
        return;

    page_switch(switch_buf);

    if (!oled_flg)
        return;
    oled_flg = 0;
    oled.clr();

    show_page(0, 0, page_num);
    write_oled_light();

    oled.refresh();
}

/**
 * @brief 显示警告
 */
void UI::show_warning()
{
    // 启动警告动画（非阻塞），逐帧由 anim_step() 推进
    anim_kind = ANIM_WARN_UP;
    anim_pos = 32;
    anim_cnt = 33;
    anim_next_ms = 0;
}

/**
 * @brief 主界面按键处理
 *
 * @param ec_type
 * @param ec_value
 */
void UI::page1_key(ec11_task_result_type ec_type, int16_t ec_value) // 主界面按键对应功能
{
    if (ec_type == ec11_task_is_key)
    {
        switch (ec_value)
        {
        case sw_click:
            if (pwm.power)
            {
                pwm.end();
                if (user_datas.fan_auto_flg == 1)
                    pwm.fan(1);
            }
            else
            {
                pwm.begin();
            }
            break;
        case sw_long:
            switch_buf = sure;
            page_switch_flg = 1;
            ec11.speed_up(false);
            break;
        case sw_double:
            pwm.fan_state = !pwm.fan_state;
            pwm.fan(pwm.fan_state);
            break;

        default:
            break;
        }
    }
    else
    {
        if (user_datas.pwm_temp_mode)
        {
            user_datas.pwm_temp_buf += ec_value;

            if (user_datas.pwm_temp_buf > user_datas.adc_hotbed_max_temp)
                user_datas.pwm_temp_buf = user_datas.adc_hotbed_max_temp;
            else if (user_datas.pwm_temp_buf < 40)
                user_datas.pwm_temp_buf = 40;
            eeprom.write_flg = 1;
            if (show_temp_mode != show_set_temp)
            {
                show_temp_mode = show_set_temp;
                temp_move_flg = 1;
            }
        }
        else
        {
            show_warning_flg = 1;
        }
    }
}

/**
 * @brief 菜单页案件处理
 *
 * @param ec_type
 * @param ec_value
 */
void UI::page2_key(ec11_task_result_type ec_type, int16_t ec_value) // 界面2按键对应功能
{
    if (ec_type == ec11_task_is_key)
    {
        switch (ec_value)
        {
        case sw_double:
            switch_buf = back;
            page_switch_flg = 1;
            ec11.speed_up(true);
            break;
        case sw_long:
            switch_buf = back;
            page_switch_flg = 1;
            ec11.speed_up(true);
            break;
        default:
            if (page2_menu_num == back_menu_num)
            {
                switch_buf = back;
                page_switch_flg = 1;
                ec11.speed_up(true);
                break;
            }
            ec11.double_click(false);
            switch_buf = sure;
            page_switch_flg = 1;
            if (page2_menu_num == set_temp_time_menu_num || page2_menu_num == oled_light_menu_num || page2_menu_num == backflow_menu_num || page2_menu_num == pid_menu_num)
                ec11.speed_up(true);

            if (page2_menu_num == fan_set_menu_num)
                set_var_tmp = user_datas.fan_auto_flg;
            else if (page2_menu_num == resume_factory_menu_num)
                set_var_tmp = 0;
            else if (page2_menu_num == enc_mode_menu_num)
            {
                if (user_datas.encoder_rotation == ENC_ROTATION_CW)
                    set_var_tmp = 1;
                else
                    set_var_tmp = 0;
            }
            else if (page2_menu_num == ui_style_menu_num)
            {
                if (user_datas.ui_style == UI_STYLE_QFTEK)
                    set_var_tmp = 1;
                else
                    set_var_tmp = 0;
            }
            else if (page2_menu_num == language_menu_num)
            {
                lang_sel_tmp = user_datas.language;
            }
            else if (page2_menu_num == pid_menu_num)
            {
                app_pid_option = 0;
            }
            user_datas_tmp = user_datas;
            break;
        }
    }
    else
    {
        if (page2_move_tmp < 0 && ec_value == 1)
            page2_move_tmp = -1;
        else if (page2_move_tmp > 0 && ec_value == -1)
            page2_move_tmp = 1;
        page2_move_tmp += ec_value;
        page2_move_flg = 1;
    }
}

void UI::page3_push_back()
{
    switch_buf = back;
    page_switch_flg = 1;
    ec11.speed_up(false);
    if (memcmp(&user_datas_tmp, &user_datas, sizeof(user_datas)))
    {
        // Serial.println("write");
        eeprom.write_flg = 1;
    }
    else
    {
        // Serial.println("no write");
    }

    ec11.double_click(true);
}

/**
 * @brief app页按键处理
 *
 * @param ec_type
 * @param ec_value
 */
void UI::page3_key(ec11_task_result_type ec_type, int16_t ec_value) // 界面3按键对应功能
{
    if (ec_type == ec11_task_is_key) // 按键事件
    {
        if (ec_value == sw_click) // 单击
        {

            if (page2_menu_num == backflow_menu_num)
            {
                if (!page3_switch_flg)
                {
                    page3_switch_flg = 1;
                    temp_mode0_option++;
                    if (temp_mode0_option == 4)
                        temp_mode0_option = 0;
                }
                return;
            }

            if (page2_menu_num == iot_menu_num)
            {
                if (!page3_switch_flg)
                {
                    if (miot_option_buf == 1)
                    {
                        blinker_config_flg = 1;
                    }
                    else if (miot_option_buf == 0)
                    {
                        page3_switch_flg = 1;
                        user_datas.miot_miot_able = !user_datas.miot_miot_able;
                    }
                    else
                    {
                        page3_push_back();
                    }
                }
                return;
            }

            if (page2_menu_num == error_temp_fix_num)
            {
                switch (error_temp_fix_page_buf)
                {
                case 0:
                    error_temp_fix_page_buf = 1;
                    break;
                case 1:
                    error_temp_fix_page_buf = 0;
                    break;
                case 2:
                    if (user_datas.hardware_version == 1)
                        break;
                    if (pwm.power == 0 && adc.now_temp < 150)
                    {
                        error_temp_fix_page_buf = 3;
                        error_temp_fix_page_move_buf = 2;
                    }
                    break;
                default:
                    if (user_datas.hardware_version == 1)
                        break;
                    error_temp_fix_page_buf = 2;
                    error_temp_fix_page_move_buf = 2;
                    break;
                }
                return;
            }

            if (page2_menu_num == resume_factory_menu_num)
            {
                if (set_var_tmp == 1)
                    eeprom.resume_factory();
                else
                    page3_push_back();
                return;
            }

            if (page2_menu_num == enc_mode_menu_num)
            {
                if (set_var_tmp == 1)
                {
                    user_datas.encoder_rotation = ENC_ROTATION_CW;
                    ec11.set_rotation(ec11_cw);
                }
                else
                {
                    user_datas.encoder_rotation = ENC_ROTATION_CCW;
                    ec11.set_rotation(ec11_ccw);
                }
                page3_push_back();
                return;
            }

            if (page2_menu_num == language_menu_num)
            {
                user_datas.language = lang_sel_tmp;
                page3_push_back();
                return;
            }

            if (page2_menu_num == ui_style_menu_num)
            {

                if (set_var_tmp == 1)
                    user_datas.ui_style = UI_STYLE_QFTEK;
                else
                    user_datas.ui_style = UI_STYLE_ZHAOYANG;

                page3_push_back();

                return;
            }

            if (page2_menu_num == temp_mode_menu_num)
            {
                if (pwm.power)
                    pwm.end();
                page3_push_back();
                return;
            }

            if (page2_menu_num == pid_menu_num)
            {
                app_pid_option++;
                if (app_pid_option == 4)
                    app_pid_option = 0;
                page3_switch_flg++;
            }

            if (page2_menu_num == fan_set_menu_num ||
                page2_menu_num == set_temp_time_menu_num ||
                page2_menu_num == oled_light_menu_num ||
                page2_menu_num == use_menu_num ||
                page2_menu_num == resume_factory_menu_num ||
                page2_menu_num == about_menu_num)
            {
                page3_push_back();
            }
            return;
        }
        // 长按、双击

        if (wifima.wifima_flg)
        {
            wifima.back_flg = 1;
            return;
        }
        else
        {
            if (error_temp_fix_page_buf == 1)
                error_temp_fix_page_buf = 0;
            if (error_temp_fix_page_buf == 3)
                error_temp_fix_page_buf = 2;

            page3_push_back();

            if (pwm.power && page2_menu_num == temp_mode_menu_num)
            {
                pwm.end();
                return;
            }
            if (page2_menu_num == iot_menu_num)
            {
                if (user_datas.miot_miot_able && !miot.open_flg)
                {
                    user_datas.miot_miot_able = 1;
                    eeprom.write_flg = 2;
                    eeprom.write_task();
                    ESP.reset();
                }
                return;
            }

            if (page2_menu_num == resume_factory_menu_num)
            {
                if (set_var_tmp == 1)
                    eeprom.resume_factory();
                return;
            }
        }

        return;
    }
    // 编码器事件

    float tmp_f = ec_value;

    switch (page2_menu_num)
    {
    case temp_mode_menu_num: // 温控模式
        if (!page3_switch_flg)
            user_datas.pwm_temp_mode = !user_datas.pwm_temp_mode;
        break;

    case backflow_menu_num: // 回流参数
        if (!page3_switch_flg)
        {
            switch (temp_mode0_option)
            {
            case 0:
                user_datas.curve_temp_buf[0] += ec_value;
                if (user_datas.curve_temp_buf[0] < 110)
                    user_datas.curve_temp_buf[0] = 110;
                else if (user_datas.curve_temp_buf[0] > 200)
                    user_datas.curve_temp_buf[0] = 200;
                break;

            case 1:
                user_datas.curve_temp_buf[1] += ec_value;
                if (user_datas.curve_temp_buf[1] < 60)
                    user_datas.curve_temp_buf[1] = 60;
                else if (user_datas.curve_temp_buf[1] > 120)
                    user_datas.curve_temp_buf[1] = 120;
                break;

            case 2:
                user_datas.curve_temp_buf[2] += ec_value;
                if (user_datas.curve_temp_buf[2] < 180)
                    user_datas.curve_temp_buf[2] = 180;
                else if (user_datas.curve_temp_buf[2] > user_datas.adc_hotbed_max_temp)
                    user_datas.curve_temp_buf[2] = user_datas.adc_hotbed_max_temp;
                break;

            case 3:
                user_datas.curve_temp_buf[3] += ec_value;
                if (user_datas.curve_temp_buf[3] < 30)
                    user_datas.curve_temp_buf[3] = 30;
                else if (user_datas.curve_temp_buf[3] > 90)
                    user_datas.curve_temp_buf[3] = 90;
                break;
            }
        }
        break;

    case set_temp_time_menu_num: // 恒温参数
        user_datas.pwm_temp_mode1_time += ec_value;
        if (user_datas.pwm_temp_mode1_time < 0)
            user_datas.pwm_temp_mode1_time = 999;
        else if (user_datas.pwm_temp_mode1_time > 999)
            user_datas.pwm_temp_mode1_time = 0;
        break;

    case iot_menu_num: // iot
        if (!page3_switch_flg)
        {
            miot_option_buf += ec_value;
            if (miot_option_buf < 0)
                miot_option_buf = 2;
            else if (miot_option_buf > 2)
                miot_option_buf = 0;
        }
        break;

    case oled_light_menu_num: // 屏幕亮度
    {
        // ui_oled_light 为 uint8_t，需用有符号数计算后再限幅，否则会回绕
        int16_t light_tmp = (int16_t)user_datas.ui_oled_light + ec_value;
        if (light_tmp < 0)
            light_tmp = 0;
        else if (light_tmp > 255)
            light_tmp = 255;
        user_datas.ui_oled_light = (uint8_t)light_tmp;
    }
        write_oled_flg = 1;
        break;

    case fan_set_menu_num:
        user_datas.fan_auto_flg = !user_datas.fan_auto_flg;
        circle_move_buf = user_datas.fan_auto_flg | 0x2;
        break;

    case resume_factory_menu_num:
        set_var_tmp = !set_var_tmp;
        circle_move_buf = set_var_tmp | 0x2;
        break;

    case ui_style_menu_num:
        set_var_tmp = !set_var_tmp;
        circle_move_buf = set_var_tmp | 0x2;
        break;

    case language_menu_num:
        lang_sel_tmp = (uint8_t)((lang_sel_tmp + ec_value % (int)LANG_COUNT + LANG_COUNT) % LANG_COUNT);
        break;

    case enc_mode_menu_num:
        set_var_tmp = !set_var_tmp;
        circle_move_buf = set_var_tmp | 0x2;
        break;

    case pid_menu_num:
        if (!page3_switch_flg)
        {

            tmp_f /= 10;
            if (app_pid_option == 0)
            {
                user_datas.kp += tmp_f;
            }
            else if (app_pid_option == 1)
            {
                user_datas.ki += tmp_f;
            }
            else if (app_pid_option == 2)
            {
                user_datas.kih += tmp_f;
            }
            else if (app_pid_option == 3)
            {
                user_datas.kd += tmp_f;
            }
            PWM_PID_SYNC();
        }
        break;

    case error_temp_fix_num: // 温度校准
        switch (error_temp_fix_page_buf)
        {
        case 0:
            if (user_datas.hardware_version == 0 && ec_value > 0)
            {
                error_temp_fix_page_buf = 2;
                error_temp_fix_page_move_buf = 1;
            }
            break;
        case 1:
        {
            user_datas.adc_hotbed_max_temp += ec_value;
            if (user_datas.adc_hotbed_max_temp < 240)
                user_datas.adc_hotbed_max_temp = 240;
            else if (user_datas.adc_hotbed_max_temp > 300)
                user_datas.adc_hotbed_max_temp = 300;
        }
        break;
        case 2:
            if (user_datas.hardware_version == 0 && ec_value < 0)
            {
                error_temp_fix_page_buf = 0;
                error_temp_fix_page_move_buf = 1;
            }
            break;
        default:
            break;
        }
    default:
        break;
        return;
    }
    if (page2_menu_num == temp_mode_menu_num || page2_menu_num == iot_menu_num)
    {
        page3_switch_flg = ec_value;
        return;
    }
}

void UI::blinker_config()
{
    int8_t y;
    if (!blinker_config_flg)
        return;
    blinker_config_flg = 0;

    y = -1;
    for (;;)
    {
        if (y == -33)
            break;
        oled.clr();
        show_page(0, y, 3);
        i18n_text(16, y + 32, menu3_option1_1[i18n_col()]);
        i18n_text(44, y + 48, menu3_option1_2[i18n_col()]);
        oled.refresh();
        y--;
        yield();
    }
    Serial.println("Start ap config");
    wifima.startConfigPortal("QF_HP");
    Serial.println("End ap config");

    y = 1;
    for (;;)
    {
        if (y == 32)
            break;
        oled.clr();
        show_page(0, y - 32, 3);
        i18n_text(16, y, menu3_option1_1[i18n_col()]);
        i18n_text(44, y + 16, menu3_option1_2[i18n_col()]);
        oled.refresh();
        y++;
        yield();
    }
}

bool UI::oled_display_set()
{
    if (ui.wake_sleep_change_flg)
        return 1;
    if (!ui.oled_sleep_flg)
    {
        oled_sleep_t = 0;
        return 0;
    }
    else
    {
        ui.wake_sleep_change_flg = 1;
        oled_sleep_t = 0;
        return 1;
    }
}

void ui_key_callb(ec11_task_result_type ec_type, int16_t ec_value) // 按键事件中断处理
{
    if (ui.oled_display_set())
        return;

    switch (page_num)
    {
    case 1:
        ui.page1_key(ec_type, ec_value);
        break;
    case 2:
        ui.page2_key(ec_type, ec_value);
        break;
    case 3:
        ui.page3_key(ec_type, ec_value);
        break;
    }
    eeprom.write_t = 0;
}

void UI::write_oled_light()
{
    if (write_oled_flg)
    {
        write_oled_flg = 0;
        oled.light(user_datas.ui_oled_light);
    }
}

bool UI::page_switch(uint8_t mode)
{
    if (!page_switch_flg)
        return 0;
    page_switch_flg = false;

    int8_t next_page;
    int8_t show_y = 0;
    int8_t next_y;
    if (mode == back)
    {
        next_page = page_num - 1;
        next_y = -32;
    }
    else if (mode == sure)
    {
        next_page = page_num + 1;
        next_y = 32;
    }
    else
        return 0;

    for (;;)
    {
        oled.clr();
        show_page(0, show_y, page_num);
        show_page(0, next_y, next_page);
        oled.refresh();

        if (mode == back)
        {
            show_y++;
            next_y++;
        }
        else
        {
            show_y--;
            next_y--;
        }
        if (show_y == 33 || show_y == -33)
            break;
        yield();
    }

    page_num = next_page;

    return 1;
}

void UI::show_page(short x, short y, uint8_t page)
{
    uint8_t mode_tmp = ui.show_temp_mode;
    switch (page)
    {
    case 1:
        if (show_temp_mode == show_now_temp)
            show_temp(x, y, 93, y + 18);
        else
            show_temp(x, y, 0, 0);
        oled.xy_set(0, 0, 128, 4);
        if (user_datas.pwm_temp_mode == Re_So)
            i18n_text(69, y, mode_reflow_short[i18n_col()]);
        else
            i18n_text(69, y, mode_const_short[i18n_col()]);
        if (pwm.power)
            oled.BMP(95, y + 2, 32, 28, heating, 1);

        if (pwm.get_fan_sta())
        {
            static uint8_t mode = 0;
            mode++;
            if (mode == 4)
                mode = 0;
            oled.BMP(y, bmp_fan[mode]);
        }
        break;
    case 2:

        oled.xy_set(0, 0, 128, 4);
        i18n_text_center_range(PAGE2_TEXT_X0, 128, y + 8, page2_str_ptr[page2_menu_num][i18n_col()]);
        oled.BMP(y, page2_bmp_ptr[page2_menu_num]);
        break;
    case 3:
        switch (page2_menu_num)
        {
        case temp_mode_menu_num: // 模式设置
            if (user_datas.pwm_temp_mode)
                i18n_text(32, y + 8, menu0_option1[i18n_col()]);
            else
                i18n_text(24, y + 8, menu0_option0[i18n_col()]);
            break;

        case backflow_menu_num: // 回流曲线
            if (page3_switch_flg)
            {
                show_curve(0, y);
            }
            else
            {
                show_curve(y, y);
            }
            break;

        case set_temp_time_menu_num:                 // 恒温时长
            if (user_datas.pwm_temp_mode1_time == 0) // 无限时长
            {
                oled.BMP(y, bmp_infinite);
            }
            else
            {
                ui.show_temp_mode = show_temp_mode1_time;
                show_temp(12, y, 0, 0);
                i18n_text(84, y + 16, menu2_option0[i18n_col()]);
                ui.show_temp_mode = mode_tmp;
            }
            break;
        case iot_menu_num: // 物联网
            if (miot_option_buf == 1)
            {
                i18n_text(16, y + 8, menu3_option1_0[i18n_col()]);
            }
            else if (miot_option_buf == 0)
            {
                if (user_datas.miot_miot_able)
                    i18n_text(24, y + 8, menu3_option0_1[i18n_col()]);
                else
                    i18n_text(24, y + 8, menu3_option0_0[i18n_col()]);
            }
            else
            {
                i18n_text(48, y + 8, back_option[i18n_col()]);
            }
            break;

        case oled_light_menu_num: // 屏幕亮度
            ui.show_temp_mode = show_set_light;
            show_temp(28, y, 0, 0);
            ui.show_temp_mode = mode_tmp;
            break;

        case use_menu_num: // 使用说明

            if (user_datas.hardware_version == 0)
            {
                // if (user_datas.ui_style)
                i18n_text(0, y, menu5_option0_0[i18n_col()]);
                // else
                //     i18n_text(0, y, menu5_option0_0[i18n_col()]);
            }
            else
            {
                // if (user_datas.ui_style)
                i18n_text(8, y + 8, menu5_option0_1[i18n_col()]);
                // else
                //     i18n_text(8, y + 8, menu5_option0_1[i18n_col()]);
            }

            break;

        case fan_set_menu_num: // 风扇设置
            i18n_text(0, y, app_fan_option0_0[i18n_col()]);
            i18n_text(0, y + 16, app_fan_option0_1[i18n_col()]);
            if (user_datas.fan_auto_flg == 1)
                oled.BMP(118, y + 4, circle_kong);
            else
                oled.BMP(118, y + 20, circle_kong);
            break;

        case resume_factory_menu_num: // 恢复出厂设置
            i18n_text(0, y, app_factory_option0_0[i18n_col()]);
            i18n_text(0, y + 16, back_option[i18n_col()]);
            if (set_var_tmp == 1)
                oled.BMP(118, y + 4, circle_kong);
            else
                oled.BMP(118, y + 20, circle_kong);
            break;

        case enc_mode_menu_num: // 编码器方向
            i18n_text(0, y, app_enc_rotation_option0_0[i18n_col()]);
            i18n_text(0, y + 16, app_enc_rotation_option0_1[i18n_col()]);
            if (set_var_tmp == 1)
                oled.BMP(118, y + 4, circle_kong);
            else
                oled.BMP(118, y + 20, circle_kong);
            break;

        case ui_style_menu_num: // 界面风格
            i18n_text(0, y, app_ui_style_option0_0[i18n_col()]);
            i18n_text(0, y + 16, app_ui_style_option0_1[i18n_col()]);
            if (set_var_tmp == 1)
                oled.BMP(118, y + 4, circle_kong);
            else
                oled.BMP(118, y + 20, circle_kong);
            break;

        case language_menu_num: // 界面语言
            i18n_text_center(64, y, i18n_lang_name(lang_sel_tmp));
            {
                char lang_idx[8];
                snprintf(lang_idx, sizeof(lang_idx), "%d/%d", lang_sel_tmp + 1, (int)LANG_COUNT);
                i18n_text_center(64, y + 16, lang_idx);
            }
            break;

        case pid_menu_num: // PID参数
            if (app_pid_option == 0)
            {
                i18n_printf(8, y, app_pid_option0_0[i18n_col()], user_datas.kp);
            }
            else if (app_pid_option == 1)
            {
                i18n_printf(8, y, app_pid_option0_1[i18n_col()], user_datas.ki);
            }
            else if (app_pid_option == 2)
            {
                i18n_printf(8, y, app_pid_option0_2[i18n_col()], user_datas.kih);
            }
            else if (app_pid_option == 3)
            {
                i18n_printf(8, y, app_pid_option0_3[i18n_col()], user_datas.kd);
            }
            i18n_printf(8, y + 16, app_pid_option0_4[i18n_col()], adc.now_temp);
            break;

        case about_menu_num: // 关于
            if (i18n_col() == 2) // 找羊风格(繁体)保留原有排版
            {
                i18n_text(8, y, menu6_option0_0[2]);
                i18n_text(28, y + 16, "量產機");
                i18n_text(84, y + 16, "02");
            }
            else
            {
                i18n_text(12, y, menu6_option0_0[i18n_col()]);
                i18n_printf(12, y + 16, menu6_option0_1[i18n_col()], user_datas.hardware_version + 1);
            }
            break;

        case error_temp_fix_num: // 温度校准

            if (user_datas.hardware_version == 0)
            {
                i18n_text(0, y, menu7_option0_0[i18n_col()]);
                i18n_text(64, y, menu7_option0_2[i18n_col()]);
                oled.num(72, y, user_datas.adc_hotbed_max_temp, 3, 16, LEFT, 1);
                i18n_text(0, y + 16, menu7_option0_1[i18n_col()]);
                i18n_text(64, y + 16, menu7_option0_2[i18n_col()]);
                oled.num(72, y + 16, user_datas.adc_adc_max_temp, 3, 16, LEFT, 1);
            }
            else
            {
                i18n_text(0, y + 8, menu7_option0_0[i18n_col()]);
                i18n_text(64, y + 8, menu7_option0_2[i18n_col()]);
                oled.num(72, y + 8, user_datas.adc_hotbed_max_temp, 3, 16, LEFT, 1);
            }

            uint8_t add = user_datas.hardware_version * 8;

            switch (error_temp_fix_page_buf)
            {
            case 0:

                oled.BMP(118, y + 4 + add, circle_kong);
                break;
            case 1:
                oled.BMP(118, y + 4 + add, circle_shi);
                break;
            default:
                oled.BMP(118, y + 20, circle_kong);
                break;
            }
            break;
        }

        break;
    case 4: // 显示提示
        i18n_text(x + 8, y, tip_reflow_1[i18n_col()]);
        i18n_text(x + 16, y + 16, tip_reflow_2[i18n_col()]);
        break;
    default:
        break;
    }
}

void UI::wake_sleep_page()
{
    if (wake_sleep_change_flg)
    {

        oled.display_on();
        if (oled_sleep_flg)
        {
            for (int8_t i = 32; i > 0; i--)
            {
                oled.clr();
                show_page(0, i, page_num);
                oled.refresh();
                yield();
            }
        }
        else
        {
            oled.roll(0, 0, 128, 4, 1, UP, 32);
            oled.display_off();
        }
        oled_sleep_flg = !oled_sleep_flg;
        wake_sleep_change_flg = 0;
    }
}

void UI::page3_switch()
{

    if (!page3_switch_flg)
        return;
    int8_t y;

    if (page3_switch_flg < 0)
    {
        oled.roll(0, 0, 128, 4, 2, DOWN, 16);
        y = -32;
    }
    else
    {
        if (page2_menu_num == backflow_menu_num)
            oled.roll(72, 0, 48, 4, 1, UP, 32);
        else
            oled.roll(0, 0, 128, 4, 2, UP, 16);
        y = 32;
    }

    for (;;)
    {
        if (y == 0)
            break;
        oled.clr();
        show_page(0, y, 3);
        oled.refresh();
        if (y < 0)
            y++;
        else
            y--;
        yield();
    }

    page3_switch_flg = 0;
}

void UI::page2_move()
{

    if (!page2_move_flg)
        return;
    int8_t num_tmp;
    int8_t now_y = 0;
    int8_t next_y;

    if (page2_move_tmp < 0)
    {
        num_tmp = page2_menu_num - 1;
        next_y = -32;
    }
    else
    {
        num_tmp = page2_menu_num + 1;
        next_y = 32;
    }
    if (num_tmp < 0)
        num_tmp = page2_menu_num_max - 1;
    else if (num_tmp == page2_menu_num_max)
        num_tmp = 0;

    for (;;)
    {
        if (page2_move_tmp == 0)
        {
            if (next_y < 0)
                page2_move_tmp = -1;
            else
                page2_move_tmp = 1;
        }
        now_y -= page2_move_tmp;
        next_y -= page2_move_tmp;
        if (now_y < -32 || now_y > 32)
            break;
        oled.clr();
        i18n_text_center_range(PAGE2_TEXT_X0, 128, now_y + 8, page2_str_ptr[page2_menu_num][i18n_col()]);
        oled.BMP(now_y, page2_bmp_ptr[page2_menu_num]);

        i18n_text_center_range(PAGE2_TEXT_X0, 128, next_y + 8, page2_str_ptr[num_tmp][i18n_col()]);
        oled.BMP(next_y, page2_bmp_ptr[num_tmp]);

        oled.refresh();
        yield();
    }
    if (page2_move_tmp < 0)
    {
        page2_move_tmp++;
    }
    else
    {
        page2_move_tmp--;
    }
    if (page2_move_tmp == 0)
        page2_move_flg = 0;
    page2_menu_num = num_tmp;
}

void UI::heat_move()
{
    if (!heat_flg)
        return;
    heat_flg = 0;
    int8_t y;
    if (pwm.power)
        y = 32;
    else
        y = 2;
    oled.xy_set(0, 0, 128, 4);
    for (;;)
    {
        if (pwm.power)
            y--;
        else
            y++;
        oled.choose_clr(101, 0, 26, 2);
        oled.choose_clr(95, 2, 32, 2);
        oled.BMP(95, y, 32, 28, heating, 1);
        oled.choose_refresh(95, 0, 32, 4);
        if (y == 2 || y == 32)
            return;
        yield();
    }
}

void UI::temp_mode_move()
{
    if (anim_kind != ANIM_NONE || !temp_mode_flg)
        return;
    temp_mode_flg = 0;
    oled.xy_set(0, 0, 128, 2);
    anim_kind = ANIM_TEMP_MODE;
    anim_pos = 0;
    anim_next_ms = 0;
}

void UI::choose_options_move()
{
    if (anim_kind != ANIM_NONE || (circle_move_buf & 0x2) == 0)
        return;
    bool up = (circle_move_buf == 0x2);
    circle_move_buf = 0;
    anim_pos = up ? 4 : 20;
    anim_dir = up ? 1 : -1;
    anim_cnt = 16;
    anim_kind = ANIM_CIRCLE;
    anim_next_ms = 0;
}

void UI::error_temp_fix_page_move()
{
    if (anim_kind != ANIM_NONE || error_temp_fix_page_move_buf == 0)
        return;

    uint8_t mode = error_temp_fix_page_move_buf;
    error_temp_fix_page_move_buf = 0;

    if (mode == 1)
    {
        // 圆圈动画
        bool up = (error_temp_fix_page_buf != 0);
        anim_pos = up ? 4 : 20;
        anim_dir = up ? 1 : -1;
        anim_cnt = 16;
        anim_kind = ANIM_CIRCLE;
    }
    else
    {
        // 页面滚动；模式3在滚动结束后进入温度校准
        bool up = (error_temp_fix_page_buf == 2);
        anim_pos = up ? -32 : 0;
        anim_dir = up ? 1 : -1;
        anim_cnt = 33;
        anim_kind = ANIM_SCROLL;
        anim_then_cal = (error_temp_fix_page_buf == 3);
    }
    anim_next_ms = 0;
}

void UI::temp_move()
{
    if (!temp_move_flg)
        return;
    temp_move_flg = 0;
    int8_t temp_x;
    uint8_t temp_y;
    uint8_t small_x;
    if (show_temp_mode == show_now_temp)
    {
        temp_x = 0;
    }
    else
    {
        oled.roll(0, 0, 68, 4, 2, UP, 16);
        temp_x = 68;
    }
    for (;;)
    {
        if (show_temp_mode == show_now_temp)
        {
            temp_x += 4;
        }
        else if (show_temp_mode == show_set_temp)
        {
            temp_x -= 4;
        }

        temp_y = temp_x * 1000 / 2125;
        small_x = temp_x * 100 / 283 + 69;

        oled.choose_clr(0, 0, 68, 4);
        oled.choose_clr(68, 2, 24, 2);
        show_temp(temp_x, temp_y, small_x, 18);

        oled.choose_refresh(0, 0, 68, 4);
        oled.choose_refresh(68, 2, 24, 2);
        if (temp_x >= 68 || temp_x <= 0)
            break;
        yield();
    }
    if (show_temp_mode == show_now_temp)
    {
        for (temp_y = 32; temp_y > 0; temp_y -= 2)
        {
            oled.choose_clr(0, 0, 68, 4);
            show_temp(0, temp_y, 0, 18);
            oled.choose_refresh(0, 0, 68, 4);
            yield();
        }
    }
}

void UI::show_temp(int8_t x, int8_t y, int8_t xx, int8_t yy)
{
    uint8_t dat_buf[3];
    uint16_t tmp;
    if (show_temp_mode == show_now_temp)
    {
        tmp = adc.now_temp;
        if (user_datas.hardware_version == 0 && adc.now_temp <= 38)
            oled.BMP(x + 2, y, less);
    }
    else if (show_temp_mode == show_set_temp)
    {
        tmp = user_datas.pwm_temp_buf;
    }
    else if (show_temp_mode == show_set_light)
    {
        tmp = user_datas.ui_oled_light;
    }
    else if (show_temp_mode == show_temp_mode1_time)
    {
        tmp = user_datas.pwm_temp_mode1_time;
    }
    else
        return;
    oled.xy_set(68, 0, 128, 4);
    if (user_datas.pwm_temp_mode)
    {
        if (pwm.temp_reached_flg)
            oled.num(xx, yy, temp_time_buf, 3, 16, RIGHT, 1);
        else
            oled.num(xx, yy, user_datas.pwm_temp_buf, 3, 16, RIGHT, 1);
    }
    else
        oled.num(xx, yy, tick_get_backflow_percent(), 3, 16, RIGHT, 1);

    dat_buf[0] = tmp / 100 % 10;
    dat_buf[1] = tmp / 10 % 10;
    dat_buf[2] = tmp % 10;
    if (show_temp_mode < 3)
        oled.xy_set(0, 0, 68, 4);
    else
        oled.xy_set(0, 0, 128, 4);
    if (dat_buf[0])
        oled.BMP(x, y, 20, 32, number[dat_buf[0]], 1);
    if (dat_buf[0] || dat_buf[1])
        oled.BMP(x + 24, y, 20, 32, number[dat_buf[1]], 1);
    oled.BMP(x + 48, y, 20, 32, number[dat_buf[2]], 1);
}

void UI::show_curve(int8_t y, int8_t data_y)
{
    int8_t y_tmp;
    int8_t i;
    int8_t y_buf;
    int8_t x_tmp;
    int8_t x_buf;

    y_tmp = -((user_datas.curve_temp_buf[0] - 40) * 100000 / 671875) + 32;
    y_buf = y_tmp;

    oled.point(11, y_buf + 1 + y, 1);

    for (i = 10; i > 0; i--) // 升温曲线1
    {
        oled.point(i, ++y_buf + y, 1);
    }
    x_tmp = user_datas.curve_temp_buf[1] / 5;
    x_buf = user_datas.curve_temp_buf[3] / 5;

    for (i = 0; i < x_tmp; i++) // 保温曲线
    {
        oled.point(12 + i, y_tmp + y, 1);
    }
    x_tmp += 12;

    y_tmp--;

    oled.point(x_tmp++, y_tmp + y, 1);

    y_buf = -((user_datas.curve_temp_buf[2] - 40) * 100000 / 671875) + 32;

    for (i = 10; i > 0; i--) // 升温曲线2
    {
        oled.point(x_tmp++, y_tmp + y, 1);
        y_tmp--;
        if (y_tmp == y_buf)
            break;
        if (y_tmp < 6)
        {
            x_buf -= 2;
        }
    }

    oled.point(x_tmp++, y_tmp + 1 + y, 1);
    x_buf -= 2;

    for (i = 0; i < x_buf; i++)
    {
        oled.point(x_tmp++, y_tmp + y, 1);
    }
    y_tmp++;
    oled.point(x_tmp++, y_tmp + y, 1);

    for (i = 0; i < 10; i++)
    {
        oled.point(x_tmp++, y_tmp + y, 1);
        y_tmp++;
        if (x_tmp == 72)
            break;
    }

    if (temp_mode0_option < 2)
        i18n_text(72, data_y, menu1_option0[i18n_col()]);
    else
        i18n_text(72, data_y, menu1_option1[i18n_col()]);

    oled.num(100, data_y + 16, user_datas.curve_temp_buf[temp_mode0_option], 3, 16, RIGHT, 1);

    if (temp_mode0_option == 0 || temp_mode0_option == 2)
        i18n_text(100, data_y + 16, menu1_option_t[i18n_col()]);
    else
        i18n_text(100, data_y + 16, menu1_option_s[i18n_col()]);
}

void UI::temp_time_switch()
{
    if (anim_kind != ANIM_NONE || temp_time_switch_flg == false)
        return;
    temp_time_switch_flg = false;

    if (pwm.temp_reached_flg == false)
        min_count = 0;

    pwm.temp_reached_flg = !pwm.temp_reached_flg;
    if (pwm.power == 0)
        pwm.temp_reached_flg = 0;

    oled.roll(69, 2, 24, 2, 1, UP, 16);

    anim_kind = ANIM_TIME_SWITCH;
    anim_pos = 32;
    anim_cnt = 14;
    anim_next_ms = 0;
}
