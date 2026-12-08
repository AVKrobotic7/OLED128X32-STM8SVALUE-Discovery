#include "STM8S.h"
#include "SSD1306.h"
#include "stm8s_delay.h"
//OLED SSd1306 128X32
unsigned char buffer[buffer_size];
 //int w = 0;
 //int timer = 10;
 // 1. Оголошення змінних (Тільки тут!)
 //int year = 8;
 uint8_t col = 0;
 volatile uint16_t i=0;
 
 // Мапа символів клавіатури
const char keymap[4][4] = {
    {'1', '2', '3', 'A'},
    {'4', '5', '6', 'B'},
    {'7', '8', '9', 'C'},
    {'*', '0', '#', 'D'}
};
  char count_str[3]; // Масив на 3 символи: для цифр та нуль-термінатора
 /* 1. Оголошення ВСІХ змінних спочатку */
	char keys; 
  char str[2]; 
	uint16_t val; // Глобальна або локальна змінна
//строка переменных до 20 символов
  char display_buf[21]; // Буфер для тексту (20 символів + термінатор)
  uint8_t pos = 0;      // Поточна позиція
//ADC convertion
	char adc_str[6]; // Буфер для тексту (5 цифр + нуль-термінатор)
  uint16_t adc_val;



//Прототипы подпрограмм
void setup_clock(void);
void setup_GPIOs(void);
void Display_Number(int num);
void Add_Key_To_Buffer(char new_key);
void ADC_Config(void);
uint16_t Read_ADC(void);
void itoa_simple(uint16_t n, char *s);

//versia5 4х3
char Check_Keypad(void) {
    uint8_t c;
    for (c = 0; c < 4; c++) {
        // 1. Всі стовпці (PC4-PC7) у HIGH
        GPIO_WriteHigh(GPIOC, (GPIO_Pin_TypeDef)0xF0); 
        // 2. Один стовпець у LOW
        GPIO_WriteLow(GPIOC, (GPIO_Pin_TypeDef)(GPIO_PIN_4 << c));

        // Затримка для стабілізації (важливо для Cosmic)
        for(i = 0; i < 1000; i++); 

        // 3. Опитуємо ТІЛЬКИ робочі рядки PC2 та PC3
        // Ігноруємо PIN_0 та PIN_1, бо вони "закорочені"
        if (GPIO_ReadInputPin(GPIOC, GPIO_PIN_2) == RESET) return keymap[2][c];
        if (GPIO_ReadInputPin(GPIOC, GPIO_PIN_3) == RESET) return keymap[3][c];
				// НОВИЙ: Рядок 3 (PD2)
        // Повертаємо символи з відповідного масиву (наприклад, з індексу 1)
        if (GPIO_ReadInputPin(GPIOD, GPIO_PIN_2) == RESET) return keymap[1][c];
    }
    return 0; // Якщо натискань немає
}






void main(void)
{
         ADC_Config();     // Ваша функція конфігурації
				 OLED_init();
				 setup_GPIOs(); // ОБОВ'ЯЗКОВО викликати для роботи клавіатури!
     
    
         OLED_clear_buffer();
		     OLED_fill(0x00);
				 OLED_print_string(15, 1, "LEVIN SASHA 2026"); 
         					
					//Draw_Fast_Line(0, 0, 30);      // Ліва межа
					//Draw_Fast_Line(126, 0, 30);    // Права межа
					Draw_Fast_Line(2, 2, 28);      // Внутрішнє ліво
					Draw_Fast_Line(123, 2, 28);    // Внутрішнє право
					Draw_Line(2, 2, 123, 2, ON);   // Внутрішній верх
					Draw_Line(2, 27, 123, 27, ON); // Внутрішній низ
					Draw_Line(0, 1, 126, 1, ON);   // Верхня межа
					Draw_Line(0, 28, 126, 28, ON); // Нижня межа
					
					delay_ms(100);
					
				
					
				while (1) {
        // 1. Зчитуємо значення
        adc_val = Read_ADC();
				OLED_fill(0x00);
				//adc_val = 1234; // Тимчасово для тесту
				OLED_print_string(15, 1, "ADC");
        // 2. Перетворюємо число в рядок (наприклад, "00512")
        itoa_simple(adc_val, adc_str);

        // 3. Виводимо на екран (координати підберіть під дизайн)
        // Наприклад, у центрі під рамкою
       	OLED_print_string(45, 1, adc_str);
        delay_ms(200); // Пауза, щоб цифри не миготіли занадто швидко
        }
					
		 
}
//First clock	
/*
void setup_clock(void)
{
	CLK_DeInit();
	
	CLK_HSECmd(ENABLE);
	while(CLK_GetFlagStatus(CLK_FLAG_HSERDY) == FALSE);
	
	CLK_LSICmd(DISABLE);
	
	CLK_HSICmd(ENABLE);
	while(CLK_GetFlagStatus(CLK_FLAG_HSIRDY) == FALSE);
	
	CLK_ClockSwitchCmd(ENABLE);
	CLK_HSIPrescalerConfig(CLK_PRESCALER_HSIDIV8);
	CLK_SYSCLKConfig(CLK_PRESCALER_CPUDIV1);
	
	CLK_ClockSwitchConfig(CLK_SWITCHMODE_AUTO, CLK_SOURCE_HSE, 
	DISABLE, CLK_CURRENTCLOCKSTATE_ENABLE);
	
	CLK_PeripheralClockConfig(CLK_PERIPHERAL_SPI, DISABLE);
	CLK_PeripheralClockConfig(CLK_PERIPHERAL_I2C, ENABLE);
	CLK_PeripheralClockConfig(CLK_PERIPHERAL_ADC, DISABLE);
	CLK_PeripheralClockConfig(CLK_PERIPHERAL_AWU, DISABLE);
	CLK_PeripheralClockConfig(CLK_PERIPHERAL_UART2, DISABLE);
	CLK_PeripheralClockConfig(CLK_PERIPHERAL_TIMER1, DISABLE);
	CLK_PeripheralClockConfig(CLK_PERIPHERAL_TIMER2, DISABLE);
	CLK_PeripheralClockConfig(CLK_PERIPHERAL_TIMER3, DISABLE);
	CLK_PeripheralClockConfig(CLK_PERIPHERAL_TIMER4, DISABLE);
}
*/
//Is not quarz

//Variant 6

void setup_clock(void)
{
    CLK_DeInit();
    
    // Вмикаємо внутрішній генератор (HSI)
    CLK_HSICmd(ENABLE);
    while(CLK_GetFlagStatus(CLK_FLAG_HSIRDY) == FALSE);
    
    // Встановлюємо максимальну швидкість 16 МГц (без подільника)
    CLK_HSIPrescalerConfig(CLK_PRESCALER_HSIDIV1);
    CLK_SYSCLKConfig(CLK_PRESCALER_CPUDIV1);
    
    // Перемикаємо систему на HSI
    CLK_ClockSwitchConfig(CLK_SWITCHMODE_AUTO, CLK_SOURCE_HSI, 
                          DISABLE, CLK_CURRENTCLOCKSTATE_ENABLE);
    
    // Вмикаємо тактування I2C
    CLK_PeripheralClockConfig(CLK_PERIPHERAL_I2C, ENABLE);
    
		 CLK_PeripheralClockConfig(CLK_PERIPHERAL_ADC, ENABLE);
		
    // Вимикаємо все інше для стабільності
    CLK_PeripheralClockConfig(CLK_PERIPHERAL_SPI, DISABLE);
    //CLK_PeripheralClockConfig(CLK_PERIPHERAL_ADC, DISABLE);
    CLK_PeripheralClockConfig(CLK_PERIPHERAL_UART2, DISABLE);
    CLK_PeripheralClockConfig(CLK_PERIPHERAL_TIMER1, DISABLE);
}


/*
//variant 7
void setup_clock(void)
{
    CLK_DeInit();
    
    // Вмикаємо внутрішній високошвидкісний генератор (16 МГц)
    CLK_HSICmd(ENABLE);
    while(CLK_GetFlagStatus(CLK_FLAG_HSIRDY) == FALSE);
    
    // Встановлюємо максимальну частоту 16 МГц (без подільників)
    CLK_HSIPrescalerConfig(CLK_PRESCALER_HSIDIV1);
    
    // Вмикаємо тактування необхідних периферійних модулів
    CLK_PeripheralClockConfig(CLK_PERIPHERAL_I2C, ENABLE); // Для OLED
    CLK_PeripheralClockConfig(CLK_PERIPHERAL_ADC, ENABLE); // ДЛЯ АЦП (БУЛО DISABLE!)
    
    // Вимикаємо те, що не використовується (для енергозбереження)
    CLK_PeripheralClockConfig(CLK_PERIPHERAL_SPI, DISABLE);
    CLK_PeripheralClockConfig(CLK_PERIPHERAL_UART1, DISABLE); // У STM8S003F3 — UART1
    CLK_PeripheralClockConfig(CLK_PERIPHERAL_TIMER1, DISABLE);
    CLK_PeripheralClockConfig(CLK_PERIPHERAL_TIMER2, DISABLE);
    CLK_PeripheralClockConfig(CLK_PERIPHERAL_TIMER4, DISABLE);
}
*/

// Вмикаємо HSE (зовнішній кварц)
/*
void setup_clock(void)
{
    CLK_DeInit();
    
    // Вмикаємо HSE (зовнішній кварц)
    CLK_HSECmd(ENABLE);
    while(CLK_GetFlagStatus(CLK_FLAG_HSERDY) == FALSE);
    
    // Перемикаємо систему на HSE
    CLK_ClockSwitchConfig(CLK_SWITCHMODE_AUTO, CLK_SOURCE_HSE, 
                          DISABLE, CLK_CURRENTCLOCKSTATE_ENABLE);
    
    // Встановлюємо подільники на 1 (максимальна швидкість)
    CLK_HSIPrescalerConfig(CLK_PRESCALER_HSIDIV1);
    CLK_SYSCLKConfig(CLK_PRESCALER_CPUDIV1);
    
    // Вимикаємо зайве, вмикаємо I2C
    CLK_PeripheralClockConfig(CLK_PERIPHERAL_I2C, ENABLE);
    CLK_PeripheralClockConfig(CLK_PERIPHERAL_SPI, DISABLE);
    // ... інші вимкнення за вашим списком ...
}
*/


void setup_GPIOs(void)
{

     // Маска для рядків PC2, PC3 (0x0C = 00001100)
    GPIO_Init(GPIOC, (GPIO_Pin_TypeDef)(GPIO_PIN_2 | GPIO_PIN_3), GPIO_MODE_IN_PU_NO_IT);
    
    // Маска для стовпців PC4-PC7 (0xF0 = 11110000)
    
		GPIO_Init(GPIOC, (GPIO_Pin_TypeDef)(GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7), 
          GPIO_MODE_OUT_PP_HIGH_FAST);
					
		// ДОДАЄМО: Рядок на Port D (PD2)
    GPIO_Init(GPIOD, (GPIO_Pin_TypeDef)GPIO_PIN_2, GPIO_MODE_IN_PU_NO_IT);			

}

// счетчик цифр
void Display_Number(int num) {
    if (num < 10) {
        count_str[0] = (num % 10) + '0'; // Одиниці
        count_str[1] = '\0';             // Кінець рядка
    } else {
        count_str[0] = (num / 10) + '0'; // Десятки
        count_str[1] = (num % 10) + '0'; // Одиниці
        count_str[2] = '\0';             // Кінець рядка
    }

    OLED_fill(0x00); // Очистити екран
     
    OLED_print_string(60, 1, count_str); // Вивід числа по центру
}
//Формирователь строки букв и цифр вариант 1
/*
void Add_Key_To_Buffer(char new_key) {
    uint8_t j;

    if (pos < 20) {
        // Додаємо символ у поточну позицію
        display_buf[pos] = new_key;
        pos++;
        display_buf[pos] = '\0'; // Закриваємо рядок
    } else {
        // Якщо вже 20 символів — очищуємо масив
        for (j = 0; j < 21; j++) {
            display_buf[j] = '\0';
        }
        display_buf[0] = new_key; // Новий символ стає першим
        pos = 1;
    }
}
*/
//Формирователь строки букв и цифр вариант 2 
void Add_Key_To_Buffer(char new_key) {
    uint8_t j;

    // Перевірка: якщо вже введено 20 символів
    if (pos >= 20) {
        for (j = 0; j < 21; j++) {
            display_buf[j] = '\0'; // Повне занулення масиву
        }
        pos = 0; // Скидаємо вказівець на початок
        
        OLED_fill(0x00); // Очищуємо фізичний дисплей
        // Малюємо рамки заново після очищення
        Draw_Line(0, 1, 126, 1, ON);
        Draw_Line(0, 28, 126, 28, ON);
    }

    // Додаємо новий символ
    display_buf[pos] = new_key;
    pos++;
    display_buf[pos] = '\0'; // Закриваємо рядок
}
//ADC variant 1

void ADC_Config(void) {
    // 1. Тактування
    CLK_PeripheralClockConfig(CLK_PERIPHERAL_ADC, ENABLE);
    
    // 2. Базова ініціалізація
    // Важливо: ADC1_CONVERSIONMODE_SINGLE — це режим одного циклу.
    ADC1_Init(ADC1_CONVERSIONMODE_SINGLE, 
              ADC1_CHANNEL_3, 
              ADC1_PRESSEL_FCPU_D2, 
              ADC1_EXTTRIG_TIM, DISABLE, 
              ADC1_ALIGN_RIGHT, 
              ADC1_SCHMITTTRIG_CHANNEL3, DISABLE);
    
    // 3. Перше ввімкнення (виводить АЦП з режиму Power Down)
    ADC1_Cmd(ENABLE); 
}

uint16_t Read_ADC(void) {
    // Для STM8S після ввімкнення (Cmd ENABLE) потрібен ДРУГИЙ запуск 
    // для безпосереднього початку перетворення в одиночному режимі
    ADC1_StartConversion(); 
    
    // Чекаємо прапорець End Of Conversion
    while (ADC1_GetFlagStatus(ADC1_FLAG_EOC) == RESET); 
    
    // Зчитуємо результат (це автоматично скидає прапорець EOC у більшості випадків)
    val = ADC1_GetConversionValue();
    
    // Явне скидання прапорця (для надійності)
    ADC1_ClearFlag(ADC1_FLAG_EOC);
    
    return val;
}

//Hex to decimal 6 digit вариант 1
/*
void itoa_simple(uint16_t n, char *s) {
    s[4] = (n % 10) + '0';
    s[3] = ((n / 10) % 10) + '0';
    s[2] = ((n / 100) % 10) + '0';
    s[1] = ((n / 1000) % 10) + '0';
    s[0] = (n / 10000) + '0';
    s[5] = '\0'; // Кінець рядка
}
*/
void itoa_simple(uint16_t n, char *s) {
    s[0] = (n / 10000) + '0';
    s[1] = ((n / 1000) % 10) + '0';
    s[2] = ((n / 100) % 10) + '0';
    s[3] = ((n / 10) % 10) + '0';
    s[4] = (n % 10) + '0';
    s[5] = '\0';

    // Заміна лівих нулів на пробіли (опціонально)
    for( i = 0; i < 4; i++) {
        if(s[i] == '0') s[i] = ' '; 
        else break;
    }
}

