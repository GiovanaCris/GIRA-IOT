import cv2
from ultralytics import YOLO
import requests
import time

# === Configurações do ESP32 ===
ESP32_IP = "192.168.4.1"  # <-- Altere para o IP real do seu ESP32
ON_URL = f"http://{ESP32_IP}/led_control?status=on"
OFF_URL = f"http://{ESP32_IP}/led_control?status=off"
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

while cap.isOpened():
    ret, frame = cap.read()
    if not ret:
        print("Erro ao capturar o frame.")
        break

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

    # === Enviar requisição ao ESP32 apenas se houver mudança no status ===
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
    elif not person_detected and led_status != "off" and current_time - last_request_time > 1:
        try:
            print(f"[INFO] {time.strftime('%Y-%m-%d %H:%M:%S')} - Enviando requisição: {OFF_URL}")
            response = requests.get(OFF_URL, timeout=1)
            print(f"[INFO] Resposta do ESP32: Status {response.status_code}")
            print("[INFO] Nenhuma pessoa: LED OFF")
            led_status = "off"
            last_request_time = current_time
        except requests.RequestException as e:
            print(f"[ERRO] {time.strftime('%Y-%m-%d %H:%M:%S')} - Falha ao enviar requisição para ESP32 (OFF): {e}")

    # === Exibir janela ===
    cv2.imshow("YOLO Person Detection with DroidCam", frame)
    if cv2.waitKey(1) & 0xFF == ord("q"):
        break

cap.release()
cv2.destroyAllWindows()