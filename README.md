# Monitor DHT22 com LCD I2C 20x4 e Exercícios de PWM / `millis()` no ESP32

Repositório de estudos em **C++ / Arduino** para **ESP32** focado em leitura de sensor **DHT22**, exibição em display **LCD I2C 20x4**, controle gradual de **LEDs via PWM** e temporização não bloqueante com `millis()`.

---

## Conteúdo do Código

1. **Monitor DHT22 + LCD 20x4 (Etapas e Desafio):**
   - Lê temperatura em Celsius, temperatura em Fahrenheit e umidade relativa do ar no pino `GPIO 4` (`pinDHT 4`).
   - Exibe as leituras no **LCD I2C 20x4** (endereço `0x27`) e no **Monitor Serial** (`115200` baud).
   - Pratica as etapas de atualização periódica (`3000 ms`) e atualização condicional quando há alteração nos valores.
2. **Controle Gradual de LEDs com `millis()` e PWM:**
   - Alterna e ajusta a intensidade de LEDs de forma gradual usando `analogWrite()` sem `delay()`, incluindo variações comentadas para 3 LEDs em sequência e integração com leituras do DHT.

---

## Hardware e Pinagem

| Componente | Pino / Endereço no Código | Observação |
| :--- | :--- | :--- |
| **ESP32** | — | Placa microcontroladora principal |
| **Sensor DHT22** | `GPIO 4` (`pinDHT 4`) | Compartilhado com `pinLed5` no trecho de exemplo de LEDs |
| **LCD I2C 20x4** | Endereço `0x27` | Conectado ao barramento I2C padrão (`SDA` / `SCL`) |
| **LEDs de Teste / PWM** | `GPIO 2`, `4`, `5`, `18`, `25`, `32`, `33` | Usar resistores limitadores de corrente em série com cada LED |

---

## Bibliotecas Utilizadas

- `<Arduino.h>`
- `<DHT.h>`
- `<LiquidCrystal_I2C.h>`

---

## Como Usar

1. Abra o arquivo no **Arduino IDE** ou **PlatformIO** com suporte a **ESP32**.
2. Instale as bibliotecas `DHT sensor library` e `LiquidCrystal_I2C`.
3. Revise o conflito de pinos antes de energizar o circuito: no código atual, `GPIO 4` é usado tanto para `pinDHT` quanto para `pinLed5`.
4. Faça o upload para o ESP32 e abra o **Monitor Serial** em `115200` baud para acompanhar as leituras e os valores de intensidade.

---

## Pontos de Atenção no Código Atual

- **Conflito no `GPIO 4`:** `pinDHT` e `pinLed5` estão definidos no mesmo pino (`4`), e `analogWrite(pinLed5, OUTPUT)` passa `OUTPUT` como valor de duty cycle no `setup()`.
- **Mesmo `tempoAnterior` nos dois blocos:** o bloco do LED e o bloco do DHT compartilham `tempoAnterior` e `intervalo` (`1000 ms`), o que faz o LED resetar o temporizador antes do intervalo de `3000 ms` do sensor.
- **Atualização de `tempC_anterior` e `umidade_anterior`:** no `loop()`, essas variáveis são atualizadas fora do `if` de intervalo, então os valores anteriores passam a acompanhar cada leitura mesmo quando o LCD não é atualizado.
