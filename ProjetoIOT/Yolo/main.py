# from ultralytics import YOLO
# import matplotlib.pyplot as plt

# # Carrega o modelo YOLOv8 (nano)
# model = YOLO("yolov8n.pt")

# # Faz a detecção numa imagem
# results = model("bus.jpg")

# # Filtra apenas detecções da classe "person" (classe 0 no COCO)
# people = [box for box in results[0].boxes if int(box.cls[0]) == 0]

# # Atualiza o objeto Results para conter apenas pessoas
# results[0].boxes = people

# # Mostra resumo dos objetos (pessoas) detectados
# print(f"Pessoas detectadas: {len(people)}")

# # Salva imagem com apenas pessoas detectadas
# results[0].save()

# # Exibe imagem anotada com apenas pessoas
# annotated_img = results[0].plot()
# plt.imshow(annotated_img)
# plt.axis('off')
# plt.show()

import requests
from ultralytics import YOLO
import cv2

# Baixa o vídeo
url = "https://filesamples.com/samples/video/mp4/sample_640x360.mp4"
video_path = "video.mp4"

print("Baixando vídeo...")
response = requests.get(url)
with open(video_path, "wb") as f:
    f.write(response.content)
print("Vídeo baixado!")

# Carrega modelo
model = YOLO("yolov8n.pt")

# Abre vídeo
cap = cv2.VideoCapture(video_path)
if not cap.isOpened():
    print("Erro ao abrir vídeo")
    exit()

save_output = True
output_path = "output.avi"
fourcc = cv2.VideoWriter_fourcc(*'XVID')
fps = cap.get(cv2.CAP_PROP_FPS)
width = int(cap.get(cv2.CAP_PROP_FRAME_WIDTH))
height = int(cap.get(cv2.CAP_PROP_FRAME_HEIGHT))

if save_output:
    out = cv2.VideoWriter(output_path, fourcc, fps, (width, height))

while cap.isOpened():
    ret, frame = cap.read()
    if not ret:
        break

    results = model(frame, verbose=False)

    # Filtra pessoas (classe 0)
    people_boxes = [box for box in results[0].boxes if int(box.cls[0]) == 0]
    results[0].boxes = people_boxes

    annotated_frame = results[0].plot()
    annotated_frame_bgr = cv2.cvtColor(annotated_frame, cv2.COLOR_RGB2BGR)

    cv2.imshow("Detecção de Pessoas", annotated_frame_bgr)
    if save_output:
        out.write(annotated_frame_bgr)

    if cv2.waitKey(1) & 0xFF == 27:  # Esc para sair
        break

cap.release()
if save_output:
    out.release()
cv2.destroyAllWindows()
