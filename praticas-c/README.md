# ESP32 Smart Environment Monitor

Protótipo desenvolvido para a atividade avaliativa da disciplina, utilizando um **ESP32** como servidor web para monitoramento e controle de dispositivos conectados.

## 📋 Sobre o Projeto

O projeto consiste em um sistema embarcado capaz de controlar atuadores e monitorar a temperatura do ambiente através de uma interface baseada em requisições HTTP.

Quando a temperatura ultrapassa um limite pré-definido, o sistema entra automaticamente em modo de alerta, acionando LEDs e buzzer para indicar uma condição crítica.

O objetivo é demonstrar a integração entre sensores, atuadores e comunicação em rede utilizando Internet das Coisas (IoT).

---

## 🎯 Problema

Em diversos ambientes é importante monitorar a temperatura para evitar superaquecimento de equipamentos ou alertar usuários sobre condições inadequadas.

Este protótipo demonstra uma solução simples e de baixo custo capaz de realizar esse monitoramento em tempo real.

---

## 💡 Solução

O ESP32 atua como um servidor web conectado à rede Wi-Fi, permitindo controlar os dispositivos através de requisições HTTP.

Além do controle manual, o sistema possui um modo automático que monitora continuamente a temperatura utilizando um sensor DHT22.

Quando a temperatura ultrapassa **25°C**, o sistema:

- ativa um alarme sonoro;
- faz os LEDs piscarem em vermelho;
- interrompe qualquer animação em execução.

Quando a temperatura retorna ao valor normal, o alarme é desligado automaticamente.

---

## ⚙️ Funcionalidades

- Controle de servo motor
- Controle manual dos LEDs RGB
- Modo arco-íris
- Desligamento dos LEDs
- Acionamento do buzzer
- Leitura de temperatura utilizando DHT22
- Alarme automático baseado na temperatura
- API REST para comunicação com clientes

---

## 🛠 Tecnologias Utilizadas

- ESP32
- Arduino Framework
- ESP32Servo
- FastLED
- ArduinoJson
- DHT Sensor Library
- WiFi
- WebServer

---

## 🔌 Componentes Utilizados

- ESP32
- Sensor DHT22
- Servo Motor SG90
- Fita LED WS2812B (8 LEDs)
- Buzzer
- Protoboard
- Jumpers

---

## 🌐 Endpoints da API

### Status do sistema

```
GET /
```

Resposta:

```json
{
  "ip": "192.168.0.15",
  "wifi": "MinhaRede",
  "rainbow": false,
  "alarme": false,
  "temperatura": 23.8
}
```

---

### Mover Servo

```
POST /servo
```

Body

```json
{
  "angle": 90
}
```

---

### Alterar Cor dos LEDs

```
POST /led
```

Body

```json
{
  "r": 255,
  "g": 0,
  "b": 0
}
```

---

### Ativar modo arco-íris

```
POST /rainbow
```

---

### Desligar LEDs

```
POST /led/off
```

---

### Acionar buzzer

```
POST /buzzer
```

---

## 🚨 Funcionamento do Alarme

A temperatura é lida a cada **2 segundos**.

Se:

```
Temperatura >= 25°C
```

o sistema:

- desativa o modo arco-íris;
- pisca todos os LEDs em vermelho;
- liga e desliga o buzzer automaticamente.

Quando a temperatura fica abaixo do limite, o alarme é encerrado.

---

## 📂 Estrutura do Projeto

```
.
├── src/
│   └── main.ino
├── README.md
```

---

## ▶️ Como Executar

1. Instale as bibliotecas:

- FastLED
- ESP32Servo
- ArduinoJson
- DHT Sensor Library

2. Configure sua rede Wi-Fi:

```cpp
const char* ssid = "SEU_WIFI";
const char* password = "SUA_SENHA";
```

3. Compile o código utilizando a Arduino IDE ou PlatformIO.

4. Faça o upload para o ESP32.

5. Abra o Monitor Serial para descobrir o endereço IP do dispositivo.

6. Utilize ferramentas como:

- Postman
- Insomnia
- curl
- Aplicação Web
- Aplicação Mobile

para consumir a API.

---

## 🔮 Trabalhos Futuros

- Interface Web embarcada no ESP32
- Dashboard em tempo real
- Histórico das temperaturas
- Controle por aplicativo mobile
- Integração com MQTT
- Notificações via Telegram
- Integração com Firebase
- Controle por assistentes virtuais

---

## 👨‍💻 Autores

Projeto desenvolvido para a atividade avaliativa da disciplina de Sistemas Embarcados/IoT.

---

## 📄 Licença

Projeto desenvolvido exclusivamente para fins acadêmicos.
