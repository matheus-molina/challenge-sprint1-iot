# Caixa de Remédios Inteligente & ClyvoCare AI 💊🐾

Repositório oficial para a disciplina **Disruptive Architectures: IoT, IoB & Generative AI** no Challenge FIAP 2026 (Parceria CLYVO VET).

---

## 🚀 Sprint 2: ClyvoCare AI — Inteligência Artificial Generativa e Preditiva

### 1. Problema de Negócio (Jornada Clyvo Vet)
Dentro do ecossistema de cuidado contínuo da **CLYVO VET**, um dos maiores desafios clínicos no acompanhamento domiciliar do pet é a baixa taxa de adesão aos tratamentos prescritos (atrasos recorrentes de administração, esquecimentos e interrupção prematura de antibióticos). Esse quadro gera reincidência de infecções, resistência bacteriana e sobrecarga nos atendimentos emergenciais.

O **ClyvoCare AI** integra a telemetria em tempo real da caixa inteligente aos dados cadastrais e prontuários da clínica veterinária, transformando logs brutos de sensores em inteligência médica proativa e humanizada.

### 2. Abordagem de IA Escolhida e Justificativa Técnica
* **Tecnologia:** Inteligência Artificial Generativa baseada em LLM (*Large Language Model* via Google Gemini API) orquestrada com *In-Context Learning* e *Guardrails* veterinários.
* **Justificativa:** Modelos classificadores tradicionais apenas rotulam dados como "conforme" ou "inconforme". A IA Generativa contextualizada é capaz de correlacionar múltiplas fontes (posologia do prontuário + histórico temporal de aberturas da Smart Box) e gerar saídas orientadas a dois públicos distintos:
  1. **Comunicação empática com o tutor:** Orientações sem alarmismo, explicando o impacto do atraso e sugerindo adaptações à rotina da casa.
  2. **Relatório técnico para a equipe clínica:** Score percentual de adesão, detecção de padrões de risco e sugestão de conduta preventiva proativa antes da próxima consulta.
* **Guardrails Veterinários:** O prompt de sistema possui restrições estritas de segurança para garantir que a IA jamais altere dosagens ou crie prescrições médicas de forma autônoma.

### 3. Estrutura e Fluxo dos Dados
Os dados são unificados em um payload JSON estruturado contendo três camadas essenciais:
* **Entidade Pet & Tutor:** Identificador, raça, porte, idade e contato do responsável.
* **Histórico Clínico Clyvo:** Veterinário responsável, diagnóstico, fármaco prescrito, posologia e duração do ciclo.
* **Telemetria IoT:** ID do dispositivo, horários previstos e carimbos de data/hora do consumo real registrado pelo sensor.

#### Diagrama da Arquitetura
![Arquitetura da Solução](arquitetura_solucao.png)

#### Fluxo Operacional:
1. O dispositivo IoT registra a abertura física da caixa e envia o evento de consumo via MQTT/HTTP.
2. A API do Backend da Clyvo consolida os horários reais com a posologia do prontuário gravado no Banco de Dados.
3. O módulo **ClyvoCare AI Engine** formata o payload JSON e injeta as diretrizes de contexto para a API do Gemini.
4. Os resultados são distribuídos: o tutor recebe um lembrete no App Mobile e o veterinário recebe um alerta preventivo no Painel Clínico da Clyvo.

### 4. Como Executar o Módulo de IA (Python)
1. Instale as dependências necessárias no terminal:
   ```bash
   pip install google-genai