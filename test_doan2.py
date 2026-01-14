import cv2
import threading
from queue import Queue, Empty
import torch
import time

##
import RPi.GPIO as GPIO
##
out_1 = 17
out_2 = 27
out_3 = 22

GPIO.setmode(GPIO.BCM)

GPIO.setup(out_1, GPIO.OUT)
GPIO.setup(out_2, GPIO.OUT)
GPIO.setup(out_3, GPIO.OUT)
##
MODEL_PATH = "khoihinh.pt"
YOLOV5_REPO = "/home/dell/yolov5"

model = torch.hub.load(
    repo_or_dir=YOLOV5_REPO,
    model="custom",
    path=MODEL_PATH,
    source="local"
)

model.eval()
model.conf = 0.25
model.iou = 0.45

names = model.names

frame_queue = Queue(maxsize=3)

fps_counter = 0
start_time = time.time()

stop_event = threading.Event()

def capture_frames():
    cap = cv2.VideoCapture("/dev/video0", cv2.CAP_V4L2)
    cap.set(cv2.CAP_PROP_FRAME_WIDTH, 320)
    cap.set(cv2.CAP_PROP_FRAME_HEIGHT, 240)
    cap.set(cv2.CAP_PROP_FPS, 15)
    cap.set(cv2.CAP_PROP_BUFFERSIZE, 1)

    if not cap.isOpened():
        stop_event.set()
        return

    while not stop_event.is_set():
        ret, frame = cap.read()
        if not ret:
            time.sleep(0.01)
            continue

        if frame_queue.full():
            try:
                frame_queue.get_nowait()
            except Empty:
                pass

        frame_queue.put(frame)

    cap.release()

def run_inference():
    global fps_counter, start_time

    while not stop_event.is_set():
        try:
            frame = frame_queue.get(timeout=0.05)
        except Empty:
            continue

        im0 = frame.copy()

        with torch.no_grad():
            results = model(im0, size=416)
            det = results.xyxy[0]
           ## print(len(det))
            so_lop=len(model.names)
            print("so lop cua mo hinh : {} ".format(so_lop))


        if det is not None and len(det):
            det = det.cpu().numpy()
            for x1, y1, x2, y2, conf, cls in det:
                cls = int(cls)
                name = names[cls] if isinstance(names, list) else names[cls]
                label = f"{name} {conf:.2f}"

                cv2.rectangle(
                    im0,
                    (int(x1), int(y1)),
                    (int(x2), int(y2)),
                    (0, 255, 0),
                    2
                )
                cv2.putText(
                    im0,
                    label,
                    (int(x1), max(int(y1) - 5, 0)),
                    cv2.FONT_HERSHEY_SIMPLEX,
                    0.5,
                    (0, 255, 0),
                    2
                )
            class_id = int(results.xyxy[0][0][5].item())
            

            if class_id == 0:
                print("class_id:", class_id)
                GPIO.output(out_1, GPIO.HIGH)
                GPIO.output(out_2, GPIO.LOW)
                GPIO.output(out_3, GPIO.LOW)
            elif class_id == 1:
                print("class_id:", class_id)
                GPIO.output(out_1, GPIO.LOW)
                GPIO.output(out_2, GPIO.HIGH)
                GPIO.output(out_3, GPIO.LOW)
            elif class_id == 2:
                print("class_id:", class_id)
                GPIO.output(out_1, GPIO.LOW)
                GPIO.output(out_2, GPIO.LOW)
                GPIO.output(out_3, GPIO.HIGH)

            else:
                GPIO.output(out_1, GPIO.LOW)
                GPIO.output(out_2, GPIO.LOW)
                GPIO.output(out_3, GPIO.LOW)

        fps_counter += 1
        if fps_counter % 30 == 0:
            fps = 30 / (time.time() - start_time)
            print(f"FPS: {fps:.1f}")
            start_time = time.time()

        cv2.imshow("YOLOv5 Webcam", im0)
        if cv2.waitKey(1) & 0xFF == ord("q"):
            stop_event.set()
            break

    cv2.destroyAllWindows()

thread_capture = threading.Thread(target=capture_frames, daemon=True)
thread_inference = threading.Thread(target=run_inference, daemon=True)

thread_capture.start()
thread_inference.start()

thread_inference.join()
stop_event.set()
