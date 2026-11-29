import cv2


def main(camera_index: int = 0):
    # Uses OpenCV's built-in Haar Cascade model (no manual XML download needed)
    cascade_path = cv2.data.haarcascades + "haarcascade_frontalface_default.xml"
    face_cascade = cv2.CascadeClassifier(cascade_path)

    cap = cv2.VideoCapture(camera_index)
    if not cap.isOpened():
        raise RuntimeError(f"Could not open camera index {camera_index}")

    selected_target_index = None
    print("Press 1-9 to lock onto a detected target, 0 to clear, or 'q' to quit.")

    while True:
        ret, frame = cap.read()
        if not ret:
            break

        gray = cv2.cvtColor(frame, cv2.COLOR_BGR2GRAY)
        targets = face_cascade.detectMultiScale(gray, scaleFactor=1.1, minNeighbors=5)

        for i, (x, y, w, h) in enumerate(targets):
            if selected_target_index is not None and i == selected_target_index:
                center = (x + w // 2, y + h // 2)
                radius = int(max(w, h) * 0.6)
                cv2.circle(frame, center, radius, (0, 0, 255), 2)
                cv2.putText(
                    frame,
                    f"LOCKED #{i + 1}",
                    (x, y - 10),
                    cv2.FONT_HERSHEY_SIMPLEX,
                    0.6,
                    (0, 0, 255),
                    2,
                )
            else:
                cv2.rectangle(frame, (x, y), (x + w, y + h), (0, 255, 0), 2)
                cv2.putText(
                    frame,
                    f"Target {i + 1}",
                    (x, y - 10),
                    cv2.FONT_HERSHEY_SIMPLEX,
                    0.5,
                    (0, 255, 0),
                    2,
                )

        cv2.putText(
            frame,
            f"{len(targets)} target(s) detected",
            (10, 30),
            cv2.FONT_HERSHEY_SIMPLEX,
            0.8,
            (0, 255, 0),
            2,
        )

        cv2.imshow("Target Detection & Tracking", frame)
        key = cv2.waitKey(1) & 0xFF

        if key == ord("q"):
            break
        elif ord("1") <= key <= ord("9"):
            selected_target_index = key - ord("1")
        elif key == ord("0"):
            selected_target_index = None

    cap.release()
    cv2.destroyAllWindows()


if __name__ == "__main__":
    main(camera_index=0)