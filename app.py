from flask import Flask, render_template, Response, jsonify
import cv2
from ultralytics import YOLO
import threading
import time

app = Flask(__name__)

IP_WEBCAM_URL = "http://10.204.25.208:8080/video"

# === Load YOLOv8 Pretrained Model ===
model = YOLO("yolov8n.pt")  # small & fast model for 80+ common classes

# === Global States ===
streaming_on = True
detect_objects = False
last_detected_objects = []

# Thread lock for safe variable access
lock = threading.Lock()


def generate_frames():
    """Main generator for video streaming."""
    global last_detected_objects

    cap = cv2.VideoCapture(IP_WEBCAM_URL, cv2.CAP_FFMPEG)  # FFMPEG = faster decoding
    cap.set(cv2.CAP_PROP_BUFFERSIZE, 2)  # reduce latency buffer

    if not cap.isOpened():
        print("❌ Could not open IP camera stream.")
        return

    frame_count = 0

    while True:
        if not streaming_on:
            time.sleep(0.1)
            continue

        success, frame = cap.read()
        if not success:
            break

        # Optional: downscale frame for better performance
        frame = cv2.resize(frame, (640, 480))

        # Run detection every 3rd frame (for smoother FPS)
        frame_count += 1
        if detect_objects and frame_count % 3 == 0:
            results = model(frame, stream=True, verbose=False)
            current_objects = []

            for r in results:
                for box in r.boxes:
                    cls = int(box.cls[0])
                    label = model.names[cls]
                    current_objects.append(label)

                    x1, y1, x2, y2 = map(int, box.xyxy[0])
                    cv2.rectangle(frame, (x1, y1), (x2, y2), (0, 255, 0), 2)
                    cv2.putText(frame, label, (x1, y1 - 8),
                                cv2.FONT_HERSHEY_SIMPLEX, 0.6, (0, 255, 0), 2)

            with lock:
                last_detected_objects = list(set(current_objects))

        # Encode frame to JPEG
        _, buffer = cv2.imencode('.jpg', frame)
        frame = buffer.tobytes()

        # Yield frame to browser
        yield (b'--frame\r\n'
               b'Content-Type: image/jpeg\r\n\r\n' + frame + b'\r\n')

    cap.release()


# === Flask Routes ===
@app.route('/')
def index():
    return render_template('index.html')


@app.route('/video')
def video():
    return Response(generate_frames(),
                    mimetype='multipart/x-mixed-replace; boundary=frame')


@app.route('/toggle_stream', methods=['POST'])
def toggle_stream():
    global streaming_on
    streaming_on = not streaming_on
    print(f"📺 Streaming {'ON' if streaming_on else 'OFF'}")
    return jsonify(status='on' if streaming_on else 'off')


@app.route('/toggle_detection', methods=['POST'])
def toggle_detection():
    global detect_objects
    detect_objects = not detect_objects
    print(f"Detection {'ON' if detect_objects else 'OFF'}")
    return jsonify(status='on' if detect_objects else 'off')


@app.route('/get_objects')
def get_objects():
    with lock:
        return jsonify(objects=last_detected_objects)


if __name__ == '__main__':
    print("🚀 Flask server running → http://127.0.0.1:5000 or LAN:5000")
    app.run(host='0.0.0.0', port=5000, threaded=True)
