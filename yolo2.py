import cv2
from ultralytics import YOLO
import requests
import time

# === Configurações do ESP32 ===
ESP32_IP = "192.168.4.1"  # <-- Altere para o IP real do seu ESP32
ON_URL = f"http://{ESP32_IP}/led_control?status=on"
OFF_URL = f"http://{ESP32_IP}/led_control?status=off"
TEMPERATURE_URL = f"http://{ESP32_IP}/get_temperature"  # Novo endpoint para obter a temperatura

# Função para testar a conectividade com o ESP32
def test_esp32_connectivity():
    try:
        response = requests.get(f"http://{ESP32_IP}/", timeout=2)
        print(f"[INFO] {time.strftime('%Y-%m-%d %H:%M:%S')} - Conexão com ESP32 bem-sucedida: Status {response.status_code}")
        return True
    except requests.RequestException as e:
        print(f"[ERRO] {time.strftime('%Y-%m-%d %H:%M:%S')} - Falha ao conectar ao ESP32 ({ESP32_IP}): {e}")
        return False

# === YOLO ===
model = YOLO("yolov8n.pt")

# === Inicialização da câmera ===
camera_index = 0
cap = cv2.VideoCapture(camera_index)
if not cap.isOpened():
    print("Erro ao acessar a câmera DroidCam.")
    exit()

# === Estado anterior do LED para evitar requisições duplicadas ===
led_status = None
last_request_time = 0

# Função para obter a temperatura e umidade via API
def get_temperature():
    try:
        response = requests.get(TEMPERATURE_URL, timeout=2)
        if response.status_code == 200:
            data = response.json()
            temperature = data.get("temperatura", "N/A")
            humidity = data.get("umidade", "N/A")
            return temperature, humidity
        else:
            print(f"[ERRO] {time.strftime('%Y-%m-%d %H:%M:%S')} - Erro ao obter dados de temperatura: {response.status_code}")
            return None, None
    except requests.RequestException as e:
        print(f"[ERRO] {time.strftime('%Y-%m-%d %H:%M:%S')} - Falha ao acessar o endpoint de temperatura: {e}")
        return None, None

while cap.isOpened():
    ret, frame = cap.read()
    if not ret:
        print("Erro ao capturar o frame.")
        break

    # === Obter temperatura e umidade do ESP32 ===
    temperature, humidity = get_temperature()

    if temperature is not None and humidity is not None:
        temp_text = f"Temp: {temperature} C"
        humidity_text = f"Umidade: {humidity} %"
    else:
        temp_text = "Erro ao ler temp."
        humidity_text = "Erro ao ler umidade."

    # === Detecção de pessoas com YOLO ===
    results = model(frame)[0]
    person_detected = False

    for result in results.boxes.data.cpu().numpy():
        x1, y1, x2, y2, conf, cls = result
        if int(cls) == 0:  # classe "person"
            person_detected = True
            x1, y1, x2, y2 = int(x1), int(y1), int(x2), int(y2)
            cv2.rectangle(frame, (x1, y1), (x2, y2), (0, 255, 0), 2)
            cv2.putText(frame, f"Person {conf:.2f}", (x1, y1 - 10),
                        cv2.FONT_HERSHEY_SIMPLEX, 0.5, (0, 255, 0), 2)

    # === Exibir a temperatura e umidade na imagem ===
    cv2.putText(frame, temp_text, (10, 30), cv2.FONT_HERSHEY_SIMPLEX, 1, (255, 0, 0), 2)
    cv2.putText(frame, humidity_text, (10, 70), cv2.FONT_HERSHEY_SIMPLEX, 1, (255, 0, 0), 2)

    # === Lógica para controlar o LED ===
    current_time = time.time()
    if person_detected and led_status != "on" and current_time - last_request_time > 1:
        try:
            print(f"[INFO] {time.strftime('%Y-%m-%d %H:%M:%S')} - Enviando requisição: {ON_URL}")
            response = requests.get(ON_URL, timeout=1)
            print(f"[INFO] Resposta do ESP32: Status {response.status_code}")
            print("[INFO] Pessoa detectada: LED ON")
            led_status = "on"
            last_request_time = current_time
        except requests.RequestException as e:
            print(f"[ERRO] {time.strftime('%Y-%m-%d %H:%M:%S')} - Falha ao enviar requisição para ESP32 (ON): {e}")
    
    # Se não houver pessoas e a temperatura for maior que 20°C, acionar LED
    elif not person_detected and temperature > 20.0 and led_status != "on" and current_time - last_request_time > 1:
        try:
            print(f"[INFO] {time.strftime('%Y-%m-%d %H:%M:%S')} - Enviando requisição: {ON_URL}")
            response = requests.get(ON_URL, timeout=1)
            print(f"[INFO] Resposta do ESP32: Status {response.status_code}")
            print("[INFO] Temperatura acima de 20°C: LED ON")
            led_status = "on"
            last_request_time = current_time
        except requests.RequestException as e:
            print(f"[ERRO] {time.strftime('%Y-%m-%d %H:%M:%S')} - Falha ao enviar requisição para ESP32 (ON): {e}")
    
    # Se não houver pessoas e a temperatura for abaixo de 20°C, desligar LED
    elif (not person_detected or temperature <= 20.0) and led_status != "off" and current_time - last_request_time > 1:
        try:
            print(f"[INFO] {time.strftime('%Y-%m-%d %H:%M:%S')} - Enviando requisição: {OFF_URL}")
            response = requests.get(OFF_URL, timeout=1)
            print(f"[INFO] Resposta do ESP32: Status {response.status_code}")
            print("[INFO] Nenhuma pessoa ou temperatura abaixo de 20°C: LED OFF")
            led_status = "off"
            last_request_time = current_time
        except requests.RequestException as e:
            print(f"[ERRO] {time.strftime('%Y-%m-%d %H:%M:%S')} - Falha ao enviar requisição para ESP32 (OFF): {e}")

    # === Exibir janela ===
    cv2.imshow("YOLO Person Detection with Temperature", frame)
    if cv2.waitKey(1) & 0xFF == ord("q"):
        break

cap.release()
cv2.destroyAllWindows()
