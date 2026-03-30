//=================================================================================================================================================================
///@file 
///@brief Основоной модуль программы
///
///В данной версиии программы основной модуль содержит основную прорграмму целиком.
///
///@author shader
//=================================================================================================================================================================
#include <libopencm3/stm32/gpio.h>
#include <libopencm3/stm32/rcc.h>
#include "ADC.h"

void fn_1(){}
void fn_2(){}

class LED{
public:
       LED(uint32_t a_port, uint16_t a_pin): port(a_port), pin(a_pin) {
            if(port==GPIOD) rcc_periph_clock_enable(RCC_GPIOD);
            if(port==GPIOE) rcc_periph_clock_enable(RCC_GPIOE);
            gpio_mode_setup(port, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, pin);
            gpio_set(port, pin);
       };
       void heart_beat(){
            gpio_toggle(port, pin);
          //32 битный мк каждый порт адрисуется
          //16 битный это для пина 
       };

private:
     uint32_t port;
     uint16_t pin;
};

//Line blue_led{GPIOD, GPIO12};

void delay_parrots(uint32_t d){
     for (volatile uint32_t i = 0; i < d; i++); 
}


class Clock_system
{
public:
     Clock_system(){rcc_clock_setup_pll(&rcc_hse_8mhz_3v3[RCC_CLOCK_3V3_168MHZ]);};//Глобальный объект тактовой подсистемы обеспечивает её настройку
};

Clock_system rcc;
//=================================================================================================================================================================
///@brief Стартовый модуль программы
int main() {

     //rcc_clock_setup_pll(&rcc_hse_8mhz_3v3[RCC_CLOCK_3V3_168MHZ]);

     LED blue_led{GPIOD, GPIO15};
     while (true) {
       blue_led.heart_beat();
       delay_parrots(1000000);
       fn_1();
       adc_setup();
     } 
}
//сегодня 2 марта сделали:
//1)создали функции высокго уровня
//2)параметризовали функции
//=================================================================================================================================================================