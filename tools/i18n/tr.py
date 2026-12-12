# -*- coding: utf-8 -*-
# Column order: EN, ZH_SC, ZH_TC, DE, FR, JA, IT, RU
# ZH_SC/ZH_TC are the original firmware strings (ui_style 0 / 1).
RAW_SVLINE = 'RAW:"SV:" HP_SOFTWARE_VERSION " HV:%1d.0"'

T = {
'back_option': ["Back","返回","返回","Zurück","Retour","戻る","Indietro","Назад"],
'menu0_option0': ["Reflow mode","回流焊模式","回流焊模式","Reflow-Modus","Mode reflow","リフロー","Modalità reflow","Режим пайки"],
'menu0_option1': ["Constant","恒温模式","恆溫模式","Konstant","Constant","恒温","Costante","Постоянный"],
'menu1_option0': ["Soak zone","活性区","活性區","Haltezone","Zone palier","予熱区","Zona soak","Зона выдержки"],
'menu1_option1': ["Reflow zone","回流区","回流區","Reflowzone","Zone reflow","リフロー区","Zona reflow","Зона пайки"],
'menu1_option_s': ["s","秒","秒","s","s","秒","s","с"],
'menu1_option_t': ["C","摄","攝","C","C","摂","C","C"],
'menu2_option0': ["min","分钟","分鐘","Min.","min","分","min","мин"],
'menu3_option0_0': ["Feature OFF","功能已关闭","功能已關閉","Funktion aus","Désactivé","機能オフ","Funzione OFF","Выключено"],
'menu3_option0_1': ["Feature ON","功能已开启","功能已開啟","Funktion ein","Activé","機能オン","Funzione ON","Включено"],
'menu3_option1_0': ["Set network key","配置网络密匙","配置網絡密匙","WLAN-Schlüssel","Clé WiFi","ネット鍵設定","Chiave WiFi","Ключ WiFi"],
'menu3_option1_1': ["Join hotspot","请连接至热点","請鏈接至熱點","Mit Hotspot verbinden","Connexion hotspot","ホットスポット接続","Connetti all'hotspot","Подкл. к точке"],
'menu3_option1_2': ["QF_HP"]*8,
'menu5_option0_0': ["Unplug and re-plug power if it won't start","无法开机时转转编码器重新插电试试","無法開機時轉轉編碼器重新插電試試","Bei Startproblemen Netz neu einstecken","Si ça ne démarre pas, rebranchez","起動しない時は電源を入れ直して","Se non si accende, ricollega la rete","Не включается? Переподключите питание"],
'menu5_option0_1': ["Just smile :)","只要微笑就好了","只要微笑就好了","Einfach lächeln","Souriez, ça suffit","笑顔でいましょう","Basta sorridere","Просто улыбнитесь"],
'menu6_option0_0': ["QF-HP Heater","启凡科创QF-HP","汎用恆溫加熱台","QF-HP Heizplatte","Plaque QF-HP","QF-HP加熱台","Piastra QF-HP","Нагреватель QF-HP"],
'menu6_option0_1': [RAW_SVLINE]*8,
'menu7_option0_0': ["Nominal temp","标称温度","標準溫度","Nenntemperatur","Temp. nominale","基準温度","Temp. nominale","Номин. темп."],
'menu7_option0_1': ["Auto calibrate","自动校准","自動校準","Auto-Kalibrierung","Étalonnage auto","自動校正","Calibr. auto","Автокалибровка"],
'menu7_option0_2': [":   `"]*8,
'menu7_option0_3': ["After calibration","校准结束后将","校準結束後將","Nach Kalibrierung","Après calibration","校正後に","Dopo la calibrazione","После калибровки"],
'menu7_option0_4': ["returns automatically","自动返回","自動返回","automatisch zurück","retour automatique","自動で戻る","torna in automatico","вернётся сам"],
'app_fan_option0_0': ["Auto cooling ON","开启自动降温","開啟自動降溫","Auto-Kühlung an","Refroid. auto ON","自動冷却 ON","Raffredd. auto ON","Автоохлажд. ВКЛ"],
'app_fan_option0_1': ["Auto cooling OFF","关闭自动降温","關閉自動降溫","Auto-Kühlung aus","Refroid. auto OFF","自動冷却 OFF","Raffredd. auto OFF","Автоохлажд. ВЫКЛ"],
'app_factory_option0_0': ["Factory reset","恢复出厂设置","恢復出廠設置","Werkseinstellung","Réinit. usine","初期化","Ripristino","Сброс настроек"],
'app_enc_rotation_option0_0': ["Forward","正向滚动","正向滾動","Vorwärts","Avant","正方向","Avanti","Вперёд"],
'app_enc_rotation_option0_1': ["Reverse","反向滚动","反向滾動","Rückwärts","Arrière","逆方向","Inverso","Обратно"],
'app_ui_style_option0_0': ["Default style","官方默认风格","官方默认风格","Standard-Stil","Style standard","標準スタイル","Stile standard","Стандартный"],
'app_ui_style_option0_1': ["Zhaoyang style","找羊初號機","找羊初號機","Zhaoyang-Stil","Style Zhaoyang","找羊スタイル","Stile Zhaoyang","Стиль Чжаояна"],
'app_pid_option0_0': ["P:%02.1f","比例系数P:%02.1f","比例係數P:%02.1f","Kp:%02.1f","Kp:%02.1f","比例P:%02.1f","Kp:%02.1f","Kp:%02.1f"],
'app_pid_option0_1': ["I low:%02.1f","低温积分I:%02.1f","低溫積分I:%02.1f","Ki niedrig:%02.1f","I bas:%02.1f","低温I:%02.1f","I bassa:%02.1f","Ki низк:%02.1f"],
'app_pid_option0_2': ["I high:%02.1f","高温积分I:%02.1f","高溫積分I:%02.1f","Ki hoch:%02.1f","I haut:%02.1f","高温I:%02.1f","I alta:%02.1f","Ki выс:%02.1f"],
'app_pid_option0_3': ["D:%02.1f","微分系数D:%02.1f","微分係數D:%02.1f","Kd:%02.1f","D:%02.1f","微分D:%02.1f","D:%02.1f","Kd:%02.1f"],
'app_pid_option0_4': ["Now T:%d`","当前温度T:%d`","當前溫度T:%d`","Ist T:%d`","Act T:%d`","現在T:%d`","Att T:%d`","Тек T:%d`"],
'mode_reflow_short': ["Reflow","回流","回流","Reflow","Reflow","リフロー","Reflow","Оплавл."],
'mode_const_short': ["Const.","恒温","恆溫","Konst.","Const.","恒温","Cost.","Постоян."],
'tip_reflow_1': ["Set reflow params","回流模式请到菜","回流模式請到菜","Reflow: Werte","Réglez le reflow","リフロー設定は","Reflow: imposta","Пайка: настройка"],
'tip_reflow_2': ["in the menu","单内设置参数","單內設置參數","im Menü","dans le menu","メニューで","nel menu","в меню"],
'wifi_connect': ["Connecting","连接至网络","啟動AT力場","Verbinde...","Connexion...","接続中","Connessione...","Подключение..."],
'wifi_ok': ["Connected","搞定","力場全开","Verbunden","Connecté","接続成功","Connesso","Подключено"],
'wifi_fail': ["Failed","失败","力場啟動失败","Fehlgeschlagen","Échec","失敗","Fallito","Ошибка"],
}

# Menu item names, in page2 enum order (15 items, language inserted after ui_style)
PAGE2 = [
 ["Mode","温控模式","溫控模式","Modus","Mode","モード","Modalità","Режим"],
 ["Reflow","回流参数","回流參數","Reflow","Reflow","リフロー","Reflow","Оплавл."],
 ["Constant","恒温参数","恆溫參數","Konstant","Constant","恒温","Costante","Постоян."],
 ["Calibration","温度校准","溫度校准","Kalibrierung","Étalonnage","温度校正","Calibrazione","Калибровка"],
 ["IoT","物联网","物聯網","IoT","IoT","IoT","IoT","IoT"],
 ["Brightness","屏幕亮度","屏幕亮度","Helligkeit","Luminosité","明るさ","Luminosità","Яркость"],
 ["Fan","风扇设置","風扇設置","Lüfter","Ventilateur","ファン","Ventola","Вентилятор"],
 ["Rotation","旋转方向","旋轉方向","Drehrichtung","Sens rotation","回転方向","Rotazione","Вращение"],
 ["UI style","界面风格","界面風格","UI-Stil","Style UI","UIスタイル","Stile UI","Стиль UI"],
 ["Language","语言","語言","Sprache","Langue","言語","Lingua","Язык"],
 ["PID tune","参数整定","參數整定","PID-Tuning","Réglage PID","PID調整","Taratura PID","Настр. PID"],
 ["Manual","使用说明","使用說明","Anleitung","Notice","取扱説明","Manuale","Инструкция"],
 ["Reset","恢复出厂","恢復出廠","Zurücksetzen","Réinitial.","初期化","Ripristino","Сброс"],
 ["About","关于","關於","Info","À propos","情報","Info","О системе"],
 ["Back","返回","返回","Zurück","Retour","戻る","Indietro","Назад"],
]

LANG_NAMES = ["English","中文","Deutsch","Français","日本語","Italiano","Русский"]

# Latin/Cyrillic code points that get an 8x16 glyph (index = position in this list)
EXT8_CP = list(range(0xC0,0x100)) + [0x401] + list(range(0x410,0x450)) + [0x451]
