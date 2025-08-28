# import cv2
# from ultralytics import YOLO

# # === Carregar modelo YOLO ===
# model = YOLO("yolov8n.pt")

# # === Inicialização da câmera (DirectShow para Windows) ===
# camera_index = 0
# cap = cv2.VideoCapture(camera_index, cv2.CAP_DSHOW)
# cap.set(cv2.CAP_PROP_FRAME_WIDTH, 640)
# cap.set(cv2.CAP_PROP_FRAME_HEIGHT, 480)

# if not cap.isOpened():
#     print("Erro ao acessar a câmera.")
#     exit()

# # === Loop principal ===
# while True:
#     ret, frame = cap.read()
#     if not ret:
#         print("Erro ao capturar o frame.")
#         break

#     # === Inferência YOLO ===
#     results = model(frame)[0]
    
#     for result in results.boxes.data.cpu().numpy():
#         x1, y1, x2, y2, conf, cls = result
#         if int(cls) == 0:  # Classe "person"
#             x1, y1, x2, y2 = int(x1), int(y1), int(x2), int(y2)
#             cv2.rectangle(frame, (x1, y1), (x2, y2), (0, 255, 0), 2)
#             cv2.putText(frame, f"Person {conf:.2f}", (x1, y1 - 10),
#                         cv2.FONT_HERSHEY_SIMPLEX, 0.5, (0, 255, 0), 2)

#     # === Mostrar janela ===
#     cv2.imshow("YOLO Person Detection", frame)

#     # Sai do loop ao pressionar 'q'
#     if cv2.waitKey(1) & 0xFF == ord("q"):
#         break

# # === Finalizar ===
# cap.release()
# cv2.destroyAllWindows()




# import cv2
# from ultralytics import YOLO
# import face_recognition
# import os

# # === Carregar modelo YOLO ===
# model = YOLO("yolov8n.pt")

# # === Carregar rostos conhecidos ===
# known_face_encodings = []
# known_face_names = []

# for file_name in os.listdir("known_faces"):
#     img_path = f"known_faces/{file_name}"
#     image = face_recognition.load_image_file(img_path)
#     encoding = face_recognition.face_encodings(image)[0]
#     known_face_encodings.append(encoding)
#     known_face_names.append(file_name.split(".")[0])  # pega o nome do arquivo

# # === Inicializar câmera ===
# cap = cv2.VideoCapture(0, cv2.CAP_DSHOW)
# cap.set(cv2.CAP_PROP_FRAME_WIDTH, 640)
# cap.set(cv2.CAP_PROP_FRAME_HEIGHT, 480)

# while True:
#     ret, frame = cap.read()
#     if not ret:
#         break

#     # === Detectar pessoas com YOLO ===
#     results = model(frame)[0]

#     for result in results.boxes.data.cpu().numpy():
#         x1, y1, x2, y2, conf, cls = result
#         if int(cls) == 0:  # classe "person"
#             # Extrair rosto da pessoa detectada
#             face = frame[int(y1):int(y2), int(x1):int(x2)]
#             face_rgb = cv2.cvtColor(face, cv2.COLOR_BGR2RGB)

#             # Reconhecimento facial
#             face_locations = [(0, face.shape[1], face.shape[0], 0)]  # bounding box dentro do recorte
#             face_encodings = face_recognition.face_encodings(face_rgb, face_locations)

#             name = "Desconhecido"
#             for encoding in face_encodings:
#                 matches = face_recognition.compare_faces(known_face_encodings, encoding)
#                 if True in matches:
#                     first_match_index = matches.index(True)
#                     name = known_face_names[first_match_index]

#             # Desenhar retângulo e nome
#             x1, y1, x2, y2 = int(x1), int(y1), int(x2), int(y2)
#             cv2.rectangle(frame, (x1, y1), (x2, y2), (0, 255, 0), 2)
#             cv2.putText(frame, name, (x1, y1 - 10),
#                         cv2.FONT_HERSHEY_SIMPLEX, 0.5, (0, 255, 0), 2)

#     cv2.imshow("YOLO + Reconhecimento Facial", frame)

#     if cv2.waitKey(1) & 0xFF == ord("q"):
#         break

# cap.release()
# cv2.destroyAllWindows()



import cv2
from ultralytics import YOLO
from deepface import DeepFace

# === Configurações ===
known_faces = {
    "Pessoa1": "known_faces/pessoa1.jpg",
    "Pessoa2": "known_faces/pessoa2.jpg"
}

# === Carregar modelo YOLO ===
model = YOLO("yolov8n.pt")

# === Inicialização da câmera (DirectShow para Windows) ===
camera_index = 0
cap = cv2.VideoCapture(camera_index, cv2.CAP_DSHOW)
cap.set(cv2.CAP_PROP_FRAME_WIDTH, 640)
cap.set(cv2.CAP_PROP_FRAME_HEIGHT, 480)

if not cap.isOpened():
    print("Erro ao acessar a câmera.")
    exit()

# === Loop principal ===
while True:
    ret, frame = cap.read()
    if not ret:
        print("Erro ao capturar o frame.")
        break

    # === Inferência YOLO ===
    results = model(frame)[0]

    for result in results.boxes.data.cpu().numpy():
        x1, y1, x2, y2, conf, cls = result
        if int(cls) == 0:  # Classe "person"
            x1, y1, x2, y2 = int(x1), int(y1), int(x2), int(y2)

            # Extrair região do rosto detectado (aproximadamente)
            person_img = frame[y1:y2, x1:x2]

            # Reconhecimento facial com DeepFace
            name = "Desconhecido"
            for known_name, img_path in known_faces.items():
                try:
                    result_df = DeepFace.verify(img_path, person_img, enforce_detection=False)
                    if result_df["verified"]:
                        name = known_name
                        break
                except:
                    pass  # Se não encontrar rosto, ignora

            # Desenhar retângulo e nome
            cv2.rectangle(frame, (x1, y1), (x2, y2), (0, 255, 0), 2)
            cv2.putText(frame, f"{name} {conf:.2f}", (x1, y1 - 10),
                        cv2.FONT_HERSHEY_SIMPLEX, 0.5, (0, 255, 0), 2)

    # === Mostrar janela ===
    cv2.imshow("YOLO + DeepFace", frame)

    # Sai do loop ao pressionar 'q'
    if cv2.waitKey(1) & 0xFF == ord("q"):
        break

# === Finalizar ===
cap.release()
cv2.destroyAllWindows()