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
5. **Confirmação de Consumo:** O sistema publica na Adafruit IO: `Remedio Tomado! Caixa Aberta.`, atualizando o Dashboard do médico ou responsável.
6. **Triagem por Inteligência Artificial:** Ao retirar o medicamento, o paciente o exibe para a câmera do sistema. O script Python detecta o frasco/caixa por cor, valida o objeto e exibe na tela a confirmação "Caixa de Remedio", simulando a verificação de segurança contra erros de medicação.

---

## 📂 Estrutura do Repositório

* 📁 `Challenge-Sprint1`
    * 📄 `sketch.ino`: Código-fonte em C++ do ESP32 para controle do circuito e conexão MQTT.
    * 📄 `visao.py`: Script em Python para a detecção da caixa de remédios via visão computacional.
    * 📄 `README.md`: Documentação completa do projeto.

---

## 👥 Integrantes do Grupo (Turma 2TDSR)
*Vitória Rodrigues Martins - RM: 565160

*Augusto Bonomo Júnior - RM: 565155

*Thomas Fontes - RM: 562254

*Gabriel Maciel - RM: RM562795

*Matheus Pereira Molina - RM: RM563399

---

## 🔗 Links do Projeto
* **Simulador do Circuito (Wokwi):** [Cole aqui o link do seu projeto do Wokwi se quiser compartilhar]
* **Vídeo de Demonstração (YouTube):** [Cole aqui o link do seu vídeo do YouTube depois de gravar]