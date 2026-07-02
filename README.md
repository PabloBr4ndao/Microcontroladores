# 💧 Gestão Inteligente de Reservatórios com STM32 Bluepill

Este repositório contém o firmware e a documentação do projeto final da disciplina de **Microcontroladores** da Universidade Federal do Ceará (UFC) - Campus Quixadá (Julho de 2026).

O projeto consiste em um sistema embarcado autônomo projetado para monitorar o nível de água em reservatórios em tempo real e atuar preventivamente para evitar transbordamentos e desperdícios.

---

## ✨ Funcionalidades

* **Monitoramento Contínuo:** Leitura analógica (ADC) do nível de água através do sensor HW-038.
* **Drenagem Automatizada:** Acionamento seguro de uma mini-bomba submersa 5V utilizando um módulo relé com isolamento de potência.
* **Alertas de Segurança:** Emissão de aviso sonoro intermitente via Buzzer Piezoelétrico quando o nível crítico é atingido.
* **Interface Visual (IHM):** Exibição do status do sistema e leituras de patamar em um Display OLED de 0.96'' via protocolo I2C.
* **Processamento de Sinais:** Implementação em software de **Filtros de Média Móvel** e **Histerese** para contornar ruídos de leitura e evitar o efeito *bouncing* (repique) no relé causado por gotículas e marolas da água.

---

## 🛠️ Hardware Utilizado

| Componente | Função no Sistema |
| :--- | :--- |
| **STM32 Bluepill (F103C8T6)** | Unidade central de processamento (Cortex-M3). |
| **Sensor HW-038** | Detecção física e leitura analógica do nível da água. |
| **Display OLED 0.96"** | Interface homem-máquina (IHM) para exibição de dados. |
| **Buzzer (2 pinos)** | Alarme sonoro de segurança. |
| **Módulo Relé (1 Canal)** | Isolamento galvânico e chaveamento da bomba. |
| **Mini-Bomba Submersa 5V** | Atuador hidráulico para escoamento. |
| **Fonte Ajustável HW-131** | Alimentação regulada e dedicada ao circuito de potência. |

---

## 🔌 Mapeamento de Pinos (Pinout)

**Atenção:** É obrigatório conectar o GND da STM32 ao GND da fonte externa HW-131 para estabelecer um Terra comum no circuito.

| Componente | Pino STM32 Bluepill | Tipo de Sinal / Periférico |
| :--- | :---: | :--- |
| **Sensor HW-038 (Sinal)** | `PA0` | Analógico (ADC1_IN0) |
| **Display OLED (SCL)** | `PB6` | Digital (I2C1_SCL) |
| **Display OLED (SDA)** | `PB7` | Digital (I2C1_SDA) |
| **Buzzer (+)** | `PA2` | Saída Digital (GPIO) |
| **Módulo Relé (IN)** | `PA9` | Saída Digital (GPIO) |

*O circuito de potência da bomba foi isolado da placa controladora. O fio positivo da bomba é chaveado pelo borne NO (Normalmente Aberto) do relé, que recebe 5V diretamente da fonte externa HW-131.*

---

## 🚀 Como Executar

1. Clone este repositório para a sua máquina local:
   ```bash
   git clone [https://github.com/PabloBr4ndao/Microcontroladores.git](https://github.com/PabloBr4ndao/Microcontroladores.git)