#include "eeprom_flash.h"
#include "User.h"
#include "PID.h"
#include "qf_key_chek.h"
#include <string.h>

// 上次写入（或读取）到flash的数据副本，用于判断是否真的需要擦写
static user_datas_t saved_datas;
static bool saved_valid = false;
extern void get_mac(uint8_t *mac_ret);
extern void get_sn(uint8_t *sn_ret);

eeprom_flash eeprom;

void eeprom_flash::data_init()
{
    // EEPROM初始化数据

    user_datas_init();

    write_flg = 2;

    EEPROM.write(eeprom_write_add, ee_head_0);
    EEPROM.write(eeprom_write_add + 1, ee_head_1);
}

void eeprom_flash::resume_factory()
{
    EEPROM.begin(eeprom_size);
    data_init();
    EEPROM.commit();
    EEPROM.end();
    write_flg = 2;
    write_task();
    ESP.restart();
}

uint8_t eeprom_flash::userdata_updata_user_key(uint8_t *sn)
{
    uint8_t mac[6];
    uint8_t key[6];
    get_mac(mac);
    qf_pass_key_get(mac, key, 6);

    if (memcmp(sn, key, sizeof(key)))
        return 0;

    memcpy(user_datas.key, sn, sizeof(user_datas.key));
    write_flg = 2;
    write_task();
    return 1;
}

void eeprom_flash::read_all_data()
{

    ec11.int_close();
    EEPROM.begin(eeprom_size);
    if (EEPROM.read(eeprom_write_add) != ee_head_0 || EEPROM.read(eeprom_write_add + 1) != ee_head_1)
    {
        data_init();
        write_bytes(eeprom_write_add + 2, &user_datas, sizeof(user_datas));
        EEPROM.commit();
    }
    else
    {
        read_bytes(eeprom_write_add + 2, &user_datas, sizeof(user_datas));
        // 旧版本固件保存的数据没有 language 字段，读到的值无效时回退为英文
        if (user_datas.language >= LANG_COUNT)
            user_datas.language = LANG_EN;
        Serial.print("Blinker ID:");
        Serial.println(user_datas.blinker_id);
    }
    saved_datas = user_datas;
    saved_valid = true;

    EEPROM.end();

    ec11.int_work();
    oled.light(user_datas.ui_oled_light);
}

void eeprom_flash::read_bytes(int add, void *buf, size_t size)
{
    uint8_t *p = (uint8_t *)buf;
    while (size--)
        *p++ = EEPROM.read(add++);
}

void eeprom_flash::write_bytes(int add, void *buf, size_t size)
{
    uint8_t *p = (uint8_t *)buf;
    while (size--)
        EEPROM.write(add++, *p++);
}

void eeprom_flash::write_task()
{
    if (write_flg == 2)
    {
        write_flg = 0;
        // 数据与flash中已有内容一致时直接跳过：擦写flash耗时长且会关闭编码器中断
        if (saved_valid && memcmp(&user_datas, &saved_datas, sizeof(user_datas)) == 0)
            return;
        ec11.int_close();
#ifdef DEBUG_VERBOSE
        Serial.println("EE WRITE");
#endif
        EEPROM.begin(eeprom_size);
        write_bytes(eeprom_write_add + 2, &user_datas, sizeof(user_datas));
        EEPROM.commit();
        EEPROM.end();
        saved_datas = user_datas;
        saved_valid = true;
#ifdef DEBUG_VERBOSE
        Serial.println("END");
#endif
        ec11.int_work();
    }
}
