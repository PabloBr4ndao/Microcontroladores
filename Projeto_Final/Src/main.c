#include <stdint.h>

// --- REGISTRADORES DE CLOCK (RCC) ---
#define RCC_BASE        0x40021000
#define RCC_APB2ENR     *(volatile uint32_t*)(RCC_BASE + 0x18)
#define RCC_APB1ENR     *(volatile uint32_t*)(RCC_BASE + 0x1C)

// --- REGISTRADORES GPIO ---
#define GPIOA_BASE      0x40010800
#define GPIOA_CRL       *(volatile uint32_t*)(GPIOA_BASE + 0x00)
#define GPIOA_CRH       *(volatile uint32_t*)(GPIOA_BASE + 0x04)
#define GPIOA_ODR       *(volatile uint32_t*)(GPIOA_BASE + 0x0C)

#define GPIOB_BASE      0x40010C00
#define GPIOB_CRL       *(volatile uint32_t*)(GPIOB_BASE + 0x00)

// --- REGISTRADORES ADC1 (Sensor HW-038) ---
#define ADC1_BASE       0x40012400
#define ADC1_SR         *(volatile uint32_t*)(ADC1_BASE + 0x00)
#define ADC1_CR2        *(volatile uint32_t*)(ADC1_BASE + 0x08)
#define ADC1_SQR3       *(volatile uint32_t*)(ADC1_BASE + 0x34)
#define ADC1_DR         *(volatile uint32_t*)(ADC1_BASE + 0x4C)

// --- REGISTRADORES I2C1 (Display OLED) ---
#define I2C1_BASE       0x40005400
#define I2C1_CR1        *(volatile uint32_t*)(I2C1_BASE + 0x00)
#define I2C1_CR2        *(volatile uint32_t*)(I2C1_BASE + 0x04)
#define I2C1_DR         *(volatile uint32_t*)(I2C1_BASE + 0x10)
#define I2C1_SR1        *(volatile uint32_t*)(I2C1_BASE + 0x14)
#define I2C1_SR2        *(volatile uint32_t*)(I2C1_BASE + 0x18)
#define I2C1_CCR        *(volatile uint32_t*)(I2C1_BASE + 0x1C)
#define I2C1_TRISE      *(volatile uint32_t*)(I2C1_BASE + 0x20)

// --- REGISTRADORES SYSTICK (Timer de Hardware) ---
#define SYSTICK_CSR     *(volatile uint32_t*)(0xE000E010)
#define SYSTICK_RVR     *(volatile uint32_t*)(0xE000E014)
#define SYSTICK_CVR     *(volatile uint32_t*)(0xE000E018)

// --- VARIÁVEL GLOBAL DO TIMER ---
volatile uint32_t ms_ticks = 0;

// Handler de interrupção do SysTick (Dispara a cada 1ms)
void SysTick_Handler(void) {
    ms_ticks++;
}

// --- MACROS DE HARDWARE E TEMPORIZAÇÃO ---
// Temporização 100% baseada em Timer (Sem loops vazios)
#define WAIT_MS(ms) do { uint32_t start = ms_ticks; while((ms_ticks - start) < (ms)); } while(0)

// Operações diretas de GPIO convertidas em Macros (Conforme exigência)
#define BUZZER_ON()     (GPIOA_ODR |= (1 << 2))
#define BUZZER_OFF()    (GPIOA_ODR &= ~(1 << 2))
#define RELAY_ON()      (GPIOA_ODR &= ~(1 << 9))  // Active Low
#define RELAY_OFF()     (GPIOA_ODR |= (1 << 9))   // Active Low

#define BUZZER_BEEPS_RAPIDOS() do { \
    for(int i=0; i<2; i++) { \
        BUZZER_ON(); WAIT_MS(100); BUZZER_OFF(); WAIT_MS(100); \
    } \
} while(0)

#define BUZZER_ALARME_LONGO() do { \
    BUZZER_ON(); WAIT_MS(3000); BUZZER_OFF(); \
} while(0)

// --- MATRIZ DE FONTES ASCII (Do Espaço até o Z) ---
const uint8_t FONT_ASCII[59][6] = {
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00}, // 32: Espaço
    {0x00, 0x00, 0x4F, 0x00, 0x00, 0x00}, // 33: !
    {0x00, 0x07, 0x00, 0x07, 0x00, 0x00}, // 34: "
    {0x14, 0x7F, 0x14, 0x7F, 0x14, 0x00}, // 35: #
    {0x24, 0x2A, 0x7F, 0x2A, 0x12, 0x00}, // 36: $
    {0x23, 0x13, 0x08, 0x64, 0x62, 0x00}, // 37: %
    {0x36, 0x49, 0x55, 0x22, 0x50, 0x00}, // 38: &
    {0x00, 0x05, 0x03, 0x00, 0x00, 0x00}, // 39: '
    {0x00, 0x1C, 0x22, 0x41, 0x00, 0x00}, // 40: (
    {0x00, 0x41, 0x22, 0x1C, 0x00, 0x00}, // 41: )
    {0x14, 0x08, 0x3E, 0x08, 0x14, 0x00}, // 42: *
    {0x08, 0x08, 0x3E, 0x08, 0x08, 0x00}, // 43: +
    {0x00, 0x50, 0x30, 0x00, 0x00, 0x00}, // 44: ,
    {0x08, 0x08, 0x08, 0x08, 0x08, 0x00}, // 45: -
    {0x00, 0x60, 0x60, 0x00, 0x00, 0x00}, // 46: .
    {0x20, 0x10, 0x08, 0x04, 0x02, 0x00}, // 47: /
    {0x3E, 0x51, 0x49, 0x45, 0x3E, 0x00}, // 48: 0
    {0x00, 0x42, 0x7F, 0x40, 0x00, 0x00}, // 49: 1
    {0x42, 0x61, 0x51, 0x49, 0x46, 0x00}, // 50: 2
    {0x21, 0x41, 0x45, 0x4B, 0x31, 0x00}, // 51: 3
    {0x18, 0x14, 0x12, 0x7F, 0x10, 0x00}, // 52: 4
    {0x27, 0x45, 0x45, 0x45, 0x39, 0x00}, // 53: 5
    {0x3C, 0x4A, 0x49, 0x49, 0x30, 0x00}, // 54: 6
    {0x01, 0x71, 0x09, 0x05, 0x03, 0x00}, // 55: 7
    {0x36, 0x49, 0x49, 0x49, 0x36, 0x00}, // 56: 8
    {0x06, 0x49, 0x49, 0x29, 0x1E, 0x00}, // 57: 9
    {0x00, 0x36, 0x36, 0x00, 0x00, 0x00}, // 58: :
    {0x00, 0x56, 0x36, 0x00, 0x00, 0x00}, // 59: ;
    {0x08, 0x14, 0x22, 0x41, 0x00, 0x00}, // 60: <
    {0x14, 0x14, 0x14, 0x14, 0x14, 0x00}, // 61: =
    {0x00, 0x41, 0x22, 0x14, 0x08, 0x00}, // 62: >
    {0x02, 0x01, 0x51, 0x09, 0x06, 0x00}, // 63: ?
    {0x32, 0x49, 0x79, 0x41, 0x3E, 0x00}, // 64: @
    {0x7E, 0x11, 0x11, 0x11, 0x7E, 0x00}, // 65: A
    {0x7F, 0x49, 0x49, 0x49, 0x36, 0x00}, // 66: B
    {0x3E, 0x41, 0x41, 0x41, 0x22, 0x00}, // 67: C
    {0x7F, 0x41, 0x41, 0x22, 0x1C, 0x00}, // 68: D
    {0x7F, 0x49, 0x49, 0x49, 0x41, 0x00}, // 69: E
    {0x7F, 0x09, 0x09, 0x09, 0x01, 0x00}, // 70: F
    {0x3E, 0x41, 0x49, 0x49, 0x7A, 0x00}, // 71: G
    {0x7F, 0x08, 0x08, 0x08, 0x7F, 0x00}, // 72: H
    {0x00, 0x41, 0x7F, 0x41, 0x00, 0x00}, // 73: I
    {0x20, 0x40, 0x41, 0x3F, 0x01, 0x00}, // 74: J
    {0x7F, 0x08, 0x14, 0x22, 0x41, 0x00}, // 75: K
    {0x7F, 0x40, 0x40, 0x40, 0x40, 0x00}, // 76: L
    {0x7F, 0x02, 0x0C, 0x02, 0x7F, 0x00}, // 77: M
    {0x7F, 0x04, 0x08, 0x10, 0x7F, 0x00}, // 78: N
    {0x3E, 0x41, 0x41, 0x41, 0x3E, 0x00}, // 79: O
    {0x7F, 0x09, 0x09, 0x09, 0x06, 0x00}, // 80: P
    {0x3E, 0x41, 0x51, 0x21, 0x5E, 0x00}, // 81: Q
    {0x7F, 0x09, 0x19, 0x29, 0x46, 0x00}, // 82: R
    {0x46, 0x49, 0x49, 0x49, 0x31, 0x00}, // 83: S
    {0x01, 0x01, 0x7F, 0x01, 0x01, 0x00}, // 84: T
    {0x3F, 0x40, 0x40, 0x40, 0x3F, 0x00}, // 85: U
    {0x1F, 0x20, 0x40, 0x20, 0x1F, 0x00}, // 86: V
    {0x3F, 0x40, 0x38, 0x40, 0x3F, 0x00}, // 87: W
    {0x63, 0x14, 0x08, 0x14, 0x63, 0x00}, // 88: X
    {0x07, 0x08, 0x70, 0x08, 0x07, 0x00}, // 89: Y
    {0x61, 0x51, 0x49, 0x45, 0x43, 0x00}  // 90: Z
};

// --- FUNÇÕES DE MANIPULAÇÃO DE TEXTO ---
void str_cpy(char* dst, const char* src) {
    while(*src) *dst++ = *src++;
    *dst = 0;
}

void str_cat(char* dst, const char* src) {
    while(*dst) dst++;
    while(*src) *dst++ = *src++;
    *dst = 0;
}

void itoa_custom(uint32_t val, char* buf) {
    if (val == 0) {
        buf[0] = '0'; buf[1] = '\0'; return;
    }
    char temp[10]; int i = 0;
    while(val > 0) { temp[i++] = (val % 10) + '0'; val /= 10; }
    int j = 0;
    while(i > 0) { buf[j++] = temp[--i]; }
    buf[j] = '\0';
}

// --- CALIBRAÇÃO NÃO-LINEAR DO SENSOR HW-038 ---
#define NUM_PONTOS_CALIBRACAO 5
const uint32_t CALIB_ADC[NUM_PONTOS_CALIBRACAO] = {   0,  600, 1300, 2100, 2800 }; 
const uint32_t CALIB_PCT[NUM_PONTOS_CALIBRACAO] = {   0,   25,   50,   75,  100 };

uint32_t adc_para_porcentagem(uint32_t valor_adc) {
    if (valor_adc <= CALIB_ADC[0]) return CALIB_PCT[0];
    if (valor_adc >= CALIB_ADC[NUM_PONTOS_CALIBRACAO - 1]) return CALIB_PCT[NUM_PONTOS_CALIBRACAO - 1];

    for (int i = 0; i < NUM_PONTOS_CALIBRACAO - 1; i++) {
        if (valor_adc >= CALIB_ADC[i] && valor_adc <= CALIB_ADC[i + 1]) {
            uint32_t adc_faixa = CALIB_ADC[i + 1] - CALIB_ADC[i];
            uint32_t pct_faixa = CALIB_PCT[i + 1] - CALIB_PCT[i];
            uint32_t adc_offset = valor_adc - CALIB_ADC[i];
            return CALIB_PCT[i] + (adc_offset * pct_faixa) / adc_faixa;
        }
    }
    return 0;
}

// --- FUNÇÕES DO DISPLAY OLED (Timeouts agora usam SysTick) ---
void I2C_ResetHardware(void) {
    I2C1_CR1 |= (1 << 15);
    I2C1_CR1 &= ~(1 << 15);
    I2C1_CR2 = 8; I2C1_CCR = 40; I2C1_TRISE = 9; I2C1_CR1 |= (1 << 0);
}

void I2C_WRITE_CMD(uint8_t cmd) {
    uint32_t t;
    I2C1_CR1 |= (1 << 8); // START
    t = ms_ticks; while(!(I2C1_SR1 & (1 << 0))) { if((ms_ticks - t) > 10) { I2C_ResetHardware(); return; } }
    
    I2C1_DR = (0x3C << 1); // ADDRESS
    t = ms_ticks; while(!(I2C1_SR1 & (1 << 1))) { if((ms_ticks - t) > 10) { I2C_ResetHardware(); return; } }
    (void)I2C1_SR2;
    
    t = ms_ticks; while(!(I2C1_SR1 & (1 << 7))) { if((ms_ticks - t) > 10) { I2C_ResetHardware(); return; } }
    I2C1_DR = 0x00; // CONTROL BYTE
    
    t = ms_ticks; while(!(I2C1_SR1 & (1 << 7))) { if((ms_ticks - t) > 10) { I2C_ResetHardware(); return; } }
    I2C1_DR = cmd; // CMD
    
    t = ms_ticks; while(!(I2C1_SR1 & (1 << 2))) { if((ms_ticks - t) > 10) { I2C_ResetHardware(); return; } }
    I2C1_CR1 |= (1 << 9); // STOP
}

void OLED_LimparLinha(uint8_t linha) {
    uint32_t t;
    I2C_WRITE_CMD(0xB0 + linha); I2C_WRITE_CMD(0x00); I2C_WRITE_CMD(0x10);

    I2C1_CR1 |= (1 << 8);
    t = ms_ticks; while(!(I2C1_SR1 & (1 << 0))) { if((ms_ticks - t) > 10) { I2C_ResetHardware(); return; } }
    I2C1_DR = (0x3C << 1);
    t = ms_ticks; while(!(I2C1_SR1 & (1 << 1))) { if((ms_ticks - t) > 10) { I2C_ResetHardware(); return; } }
    (void)I2C1_SR2;
    t = ms_ticks; while(!(I2C1_SR1 & (1 << 7))) { if((ms_ticks - t) > 10) { I2C_ResetHardware(); return; } }
    I2C1_DR = 0x40; // Modo Dados

    for(uint8_t col = 0; col < 128; col++) {
        t = ms_ticks; while(!(I2C1_SR1 & (1 << 7))) { if((ms_ticks - t) > 10) { I2C_ResetHardware(); return; } }
        I2C1_DR = 0x00;
    }
    t = ms_ticks; while(!(I2C1_SR1 & (1 << 2))) { if((ms_ticks - t) > 10) { I2C_ResetHardware(); return; } }
    I2C1_CR1 |= (1 << 9);
}

void OLED_PrintCentralizado(const char* texto, uint8_t linha) {
    uint32_t t;
    OLED_LimparLinha(linha);

    uint8_t len = 0;
    while(texto[len] != '\0') len++;

    uint8_t pixel_width = len * 6;
    uint8_t start_col = 0;
    if (pixel_width < 128) start_col = (128 - pixel_width) / 2;

    I2C_WRITE_CMD(0xB0 + linha);
    I2C_WRITE_CMD(start_col & 0x0F);
    I2C_WRITE_CMD(0x10 | (start_col >> 4));

    I2C1_CR1 |= (1 << 8); // START
    t = ms_ticks; while(!(I2C1_SR1 & (1 << 0))) { if((ms_ticks - t) > 10) { I2C_ResetHardware(); return; } }
    I2C1_DR = (0x3C << 1);
    t = ms_ticks; while(!(I2C1_SR1 & (1 << 1))) { if((ms_ticks - t) > 10) { I2C_ResetHardware(); return; } }
    (void)I2C1_SR2;
    t = ms_ticks; while(!(I2C1_SR1 & (1 << 7))) { if((ms_ticks - t) > 10) { I2C_ResetHardware(); return; } }
    I2C1_DR = 0x40; // Modo de Dados Contínuos

    for(uint8_t i = 0; i < len; i++) {
        char c = texto[i];
        if(c >= 32 && c <= 90) { 
            for(uint8_t j = 0; j < 6; j++) {
                t = ms_ticks; while(!(I2C1_SR1 & (1 << 7))) { if((ms_ticks - t) > 10) { I2C_ResetHardware(); return; } }
                I2C1_DR = FONT_ASCII[c - 32][j];
            }
        }
    }
    t = ms_ticks; while(!(I2C1_SR1 & (1 << 2))) { if((ms_ticks - t) > 10) { I2C_ResetHardware(); return; } }
    I2C1_CR1 |= (1 << 9); // STOP
}

// --- PROGRAMA PRINCIPAL ---
int main(void) {
    // 1. Clocks
    RCC_APB2ENR |= (1 << 2) | (1 << 3) | (1 << 9); // GPIOA, GPIOB, ADC1
    RCC_APB1ENR |= (1 << 21);                      // I2C1

    // 2. Setup do SysTick (Timebase = 1ms para clock HSI de 8MHz)
    SYSTICK_RVR = 8000 - 1; 
    SYSTICK_CVR = 0;
    SYSTICK_CSR = 0x07; // Enable, Habilita Interrupção, Source = Core Clock

    // 3. Hardware dos Pinos (PA0 = Sensor, PA2 = Buzzer, PA9 = Relé)
    GPIOA_CRL &= ~0x00000F0F; GPIOA_CRL |= 0x00000200; // PA0 Analog, PA2 Push-Pull Out
    GPIOA_CRH &= ~0x000000F0; GPIOA_CRH |= 0x00000060; // PA9 Open-Drain Out (Relé)
    GPIOB_CRL &= ~0xFF000000; GPIOB_CRL |= 0xEE000000; // PB6/PB7 I2C

    // Garante que a bomba e o buzzer comecem desligados
    RELAY_OFF();
    BUZZER_OFF();

    // 4. Inicializa I2C1 e Display OLED
    I2C_ResetHardware();
    WAIT_MS(250); // Substitui delay_ms() de software
    I2C_WRITE_CMD(0xAE); I2C_WRITE_CMD(0x20); I2C_WRITE_CMD(0x02);
    I2C_WRITE_CMD(0x8D); I2C_WRITE_CMD(0x14); I2C_WRITE_CMD(0xAF);
    for(uint8_t i=0; i<8; i++) OLED_LimparLinha(i);

    // 5. Inicializa ADC1
    ADC1_SQR3 = 0;
    ADC1_CR2 |= (1 << 20) | (7 << 17) | (1 << 0);
    WAIT_MS(5); // Tempo de estabilização
    ADC1_CR2 |= (1 << 2);
    while(ADC1_CR2 & (1 << 2)) {}

    // Variáveis do sistema
    uint8_t bomba_ligada = 0;
    uint8_t bomba_anterior = 0;
    uint32_t porcentagem = 0;
    uint32_t porcentagem_anterior = 0xFFFFFFFF;
    uint32_t tempo_ultima_leitura = 0;

    char linha1_texto[20];
    char linha2_texto[20];
    char num_str[5];

    // 6. Loop Principal
    while(1) {
        
        // --- TEMPORIZAÇÃO NÃO BLOQUEANTE DA VARREDURA ---
        if ((ms_ticks - tempo_ultima_leitura) >= 150) {
            tempo_ultima_leitura = ms_ticks;

            ADC1_CR2 |= (1 << 22); // Inicia leitura do sensor
            while(!(ADC1_SR & (1 << 1))) {}
            uint32_t valor_agua = ADC1_DR;

            // --- CALCULA PORCENTAGEM ---
            if (valor_agua < 50) { 
                porcentagem = 0;
            } else {
                porcentagem = adc_para_porcentagem(valor_agua);
            }

            // --- LÓGICA DE CONTROLE DA BOMBA ---
            if (porcentagem < 30) {
                bomba_ligada = 1;
            } else if (porcentagem > 80) {
                bomba_ligada = 0;
            }

            // --- APLICA ESTADO FÍSICO DA BOMBA ---
            if (bomba_ligada == 1) {
                RELAY_ON(); 
            } else {
                RELAY_OFF();
            }

            // --- DETECÇÃO DE TRANSIÇÕES (BUZZER) ---
            if (bomba_ligada == 1 && bomba_anterior == 0) {
                BUZZER_BEEPS_RAPIDOS();
            }

            if (porcentagem > 80 && porcentagem_anterior <= 80) {
                BUZZER_ALARME_LONGO();
            }

            // --- MONTA OS TEXTOS DO DISPLAY ---
            if (porcentagem == 0 && valor_agua < 50) {
                str_cpy(linha1_texto, "NIVEL BAIXO");
                str_cpy(linha2_texto, "---");
                if (bomba_ligada) str_cat(linha2_texto, " (ENCHENDO)");
            }
            else if (porcentagem < 30) {
                str_cpy(linha1_texto, "NIVEL BAIXO");
                itoa_custom(porcentagem, num_str);
                str_cpy(linha2_texto, num_str);
                str_cat(linha2_texto, "%");
                if (bomba_ligada) str_cat(linha2_texto, " (ENCHENDO)");
            }
            else if (porcentagem <= 60) {
                str_cpy(linha1_texto, "NIVEL MEDIO");
                itoa_custom(porcentagem, num_str);
                str_cpy(linha2_texto, num_str);
                str_cat(linha2_texto, "%");
                if (bomba_ligada) str_cat(linha2_texto, " (ENCHENDO)");
            }
            else if (porcentagem <= 80) {
                str_cpy(linha1_texto, "QUASE CHEIO");
                itoa_custom(porcentagem, num_str);
                str_cpy(linha2_texto, num_str);
                str_cat(linha2_texto, "%");
                if (bomba_ligada) str_cat(linha2_texto, " (ENCHENDO)");
            }
            else {
                str_cpy(linha1_texto, "NIVEL ALTO");
                itoa_custom(porcentagem, num_str);
                str_cpy(linha2_texto, num_str);
                str_cat(linha2_texto, "% - IDEAL");
            }

            // --- ATUALIZA TELA SOMENTE SE HOUVE MUDANÇA ---
            if (porcentagem != porcentagem_anterior || bomba_ligada != bomba_anterior) {
                OLED_PrintCentralizado(linha1_texto, 1); 
                OLED_PrintCentralizado(linha2_texto, 4); 
            }

            // Salva histórico
            bomba_anterior = bomba_ligada;
            porcentagem_anterior = porcentagem;
        }
    }
}