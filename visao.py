import cv2
import numpy as np

# Inicializa a webcam (0 é geralmente a câmera padrão do notebook)
cap = cv2.VideoCapture(0)

print("Pressione a tecla 'q' no teclado para fechar a janela da câmera.")

while True:
    # Captura frame por frame da câmera
    ret, frame = cap.read()
    if not ret:
        print("Erro ao acessar a webcam.")
        break

    # Converte a imagem de BGR (padrão do OpenCV) para HSV (melhor para detectar cores)
    hsv = cv2.cvtColor(frame, cv2.COLOR_BGR2HSV)

    # Define o intervalo da cor VERMELHA que o script vai procurar
    # (Se sua caixa for de outra cor, avisar que a gente muda esses números!)
    lower_red1 = np.array([0, 120, 70])
    upper_red1 = np.array([10, 255, 255])
    lower_red2 = np.array([170, 120, 70])
    upper_red2 = np.array([180, 255, 255])

    # Cria as máscaras para isolar a cor vermelha
    mask1 = cv2.inRange(hsv, lower_red1, upper_red1)
    mask2 = cv2.inRange(hsv, lower_red2, upper_red2)
    mask = mask1 + mask2

    # Aplica um desfoque leve para reduzir ruídos na imagem
    mask = cv2.medianBlur(mask, 5)

    # Encontra os contornos do objeto vermelho
    contours, _ = cv2.findContours(mask, cv2.RETR_TREE, cv2.CHAIN_APPROX_SIMPLE)

    for contour in contours:
        # Ignora contornos muito pequenos (ruídos de fundo)
        if cv2.contourArea(contour) > 1000:
            # Pega as coordenadas do retângulo que envolve o objeto
            x, y, w, h = cv2.boundingRect(contour)
            
            # Desenha um retângulo VERDE ao redor do objeto vermelho detectado
            cv2.rectangle(frame, (x, y), (x + w, y + h), (0, 255, 0), 3)
            
            # Escreve o texto em cima do retângulo
            cv2.putText(frame, "Caixa de Remedio", (x, y - 10), 
                        cv2.FONT_HERSHEY_SIMPLEX, 0.6, (0, 255, 0), 2)

    # Mostra a janela com o resultado final do rastreamento
    cv2.imshow("Detecção da Caixa de Remédios - Visão Computacional", frame)

    # Para fechar a janela, basta apertar a tecla 'q' no teclado
    if cv2.waitKey(1) & 0xFF == ord('q'):
        break

# Libera a câmera e fecha as janelas abertas
cap.release()
cv2.destroyAllWindows()