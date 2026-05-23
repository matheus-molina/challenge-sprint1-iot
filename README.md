# Caixa de Remédios Inteligente - Sprint 1 💊

## 📋 Descrição do Projeto
Este projeto foi desenvolvido como uma Prova de Conceito (PoC) para o Challenge da FIAP. A solução aborda a falta de adesão a tratamentos médicos por esquecimento, criando uma **Caixa de Remédios Inteligente**. 

O sistema une **Internet das Coisas (IoT)** para alertar o paciente e registrar o consumo na nuvem, e **Visão Computacional** para fazer a triagem visual do medicamento, garantindo que o paciente não tome o remédio errado.

---

## 🛠️ Arquitetura e Tecnologias Utilizadas

### 1. Internet das Coisas (IoT)
* **Microcontrolador:** ESP32 (Simulado no Wokwi)
* **Protocolo de Comunicação:** MQTT
* **Plataforma de Nuvem (Dashboard):** Adafruit IO
* **Componentes Físicos:** Sensor de Luz LDR, Buzzer piezoelétrico e LED indicador.

### 2. Visão Computacional
* **Linguagem:** Python 3
* **Bibliotecas:** OpenCV (`cv2`) e NumPy
* **Algoritmo:** Processamento de imagem em espaço de cor HSV para detecção e rastreamento de objetos por cor em tempo real via Webcam.

---

## ⚙️ Como Funciona a Solução?

1. **Monitoramento de Tempo:** O ESP32 monitora o tempo decorrido. Ao atingir o intervalo configurado (horário do remédio), ele ativa os alarmes.
2. **Alerta Físico:** O LED começa a piscar e o Buzzer toca continuamente para chamar a atenção do paciente.
3. **Notificação em Nuvem (MQTT):** No mesmo instante em que o alarme dispara, o ESP32 publica uma mensagem no tópico da Adafruit IO: `Alarme Ativo - Tomar Remedio!`.
4. **Desativação por Sensor (LDR):** Quando o paciente abre a caixa, a luz ambiente incide sobre o sensor LDR. O código detecta a queda no valor analógico (entrada de luz) e desliga os alarmes imediatamente.
5. **Confirmação de Consumo:** O sistema publica na Adafruit IO: `Remedio Tomado! Caixa Aberta.`, atualizando o Dashboard em tempo real.
6. **Triagem por Inteligência Artificial:** Ao retirar o medicamento, o paciente o exibe para a câmera do sistema. O script Python detecta o frasco/caixa por cor, valida o objeto e exibe na tela a confirmação "Caixa de Remedio", simulando a verificação de segurança contra erros de medicação.

---

## 🚀 Como Executar e Testar o Projeto

### Passo 1: Configurar a Nuvem (Adafruit IO)
1. Crie uma conta gratuita em [io.adafruit.com](https://io.adafruit.com/).
2. Crie um Feed com o nome exato de: `status-caixa`.
3. Clique na chave amarela (**My Key**) no topo superior direito e copie o seu **Username** e **Active Key**.

### Passo 2: Configurar o Hardware (Wokwi)
1. Cole o código do arquivo `sketch.ino` no simulador Wokwi.
2. Certifique-se de adicionar a biblioteca `PubSubClient` no **Library Manager** do menu lateral do Wokwi.
3. No topo do código, substitua as variáveis `MQTT_USER` e `MQTT_KEY` com as suas credenciais obtidas no passo anterior.
4. Clique em **Play** para iniciar a simulação.

### Passo 3: Executar a Visão Computacional (Python)
1. Certifique-se de ter o Python instalado em sua máquina.
2. No terminal do seu projeto, instale as dependências necessárias executando:
   ```bash
   pip install opencv-python numpy 