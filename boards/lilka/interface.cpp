// #include "core/powerSave.h"
#include "powerSave.h"
#include <driver/adc.h>
#include <esp_adc_cal.h>
#include <interface.h>
#include <soc/adc_channel.h>
#include <soc/soc_caps.h>
static esp_adc_cal_characteristics_t adc_chars;

// extern "C" bool verifyRollbackLater() { return true; } /*for Lilka Keira Multiboot*/
/***************************************************************************************
** Function name: _setup_gpio()
** Location: main.cpp
** Description:   initial setup for the device
***************************************************************************************/
void _setup_gpio() {
    pinMode(SEL_BTN, INPUT_PULLUP);
    pinMode(ESC_BTN, INPUT_PULLUP);
    pinMode(UP_BTN, INPUT_PULLUP);
    pinMode(DW_BTN, INPUT_PULLUP);
    pinMode(L_BTN, INPUT_PULLUP);
    pinMode(R_BTN, INPUT_PULLUP);
    // battery.begin();
    adc1_config_width(ADC_WIDTH_BIT_12);
    adc1_config_channel_atten(adc1_channel_t(ADC1_GPIO3_CHANNEL), ADC_ATTEN_DB_11);
    esp_adc_cal_characterize(ADC_UNIT_1, ADC_ATTEN_DB_11, ADC_WIDTH_BIT_12, 1100, &adc_chars);
}

/***************************************************************************************
** Function name: getBattery()
** location: display.cpp
** Description:   Delivers the battery value from 1-100+
***************************************************************************************/
int getBattery() {
    uint8_t percent = 0;
    uint32_t raw_value = 0;
    for (int i = 0; i < 4; ++i) {
        int value = adc1_get_raw(adc1_channel_t(ADC1_GPIO3_CHANNEL));
        if (value < 0) return false;
        raw_value += esp_adc_cal_raw_to_voltage(value, &adc_chars);
    }
    raw_value /= 4;
    percent = ((raw_value * 1.33f - 3100.f) / (4123.f - 3100.f) * 100.f);
    return (percent < 0) ? 0 : (percent >= 100) ? 100 : percent;
}

/*********************************************************************
** Function: setBrightness
** location: settings.cpp
** set brightness value
**********************************************************************/
void _setBrightness(uint8_t brightval) {
    if (brightval == 0) {
        analogWrite(TFT_BL, brightval);
    } else {
        int bl = MINBRIGHT + round(((255 - MINBRIGHT) * brightval / 100));
        analogWrite(TFT_BL, bl);
    }
}

/*********************************************************************
** Function: InputHandler
** Handles the variables PrevPress, NextPress, SelPress, AnyKeyPress and EscPress
**********************************************************************/
void InputHandler(void) {
    static unsigned long tm = 0;
    if (millis() - tm < 200 && !LongPress) return;

    bool up = (digitalRead(UP_BTN) == BTN_ACT);
    bool sel = (digitalRead(SEL_BTN) == BTN_ACT);
    bool dw = (digitalRead(DW_BTN) == BTN_ACT);
    bool l = (digitalRead(L_BTN) == BTN_ACT);
    bool r = (digitalRead(R_BTN) == BTN_ACT);
    bool esc = (digitalRead(ESC_BTN) == BTN_ACT);

    bool anyPressed = up || sel || dw || l || r || esc;
    if (anyPressed) tm = millis();
    if (anyPressed && wakeUpScreen()) return;

    AnyKeyPress = anyPressed;
    PrevPress = l;
    EscPress = esc;
    NextPress = r;
    UpPress = up;
    DownPress = dw;
    SelPress = sel;
}

/*********************************************************************
** Function: powerOff
** location: mykeyboard.cpp
** Turns off the device (or try to)
**********************************************************************/
void powerOff() {}

/*********************************************************************
** Function: checkReboot
** location: mykeyboard.cpp
** Btn logic to tornoff the device (name is odd btw)
**********************************************************************/
void checkReboot() {}
/***************************************************************************************
** Function name: isCharging()
** Description:   Determines if the device is charging
***************************************************************************************/
bool isCharging() { return false; }
