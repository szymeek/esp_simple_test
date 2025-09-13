import time
import sys
import serial  # pip install pyserial

def find_port(preferred=None):
    if preferred:
        return preferred
    for n in range(3, 40):
        yield f"COM{n}"

def main():
    preferred = None
    if len(sys.argv) > 1:
        preferred = sys.argv[1]

    ser = None
    for port in ([preferred] if preferred else list(find_port())):
        if port is None:
            continue
        try:
            ser = serial.Serial(port, 115200, timeout=1)
            print(f"Connected to {port}")
            break
        except Exception:
            continue

    if not ser:
        print("Could not open a COM port. Pass it as arg, e.g. python trigger.py COM12")
        return

    # Give CDC a moment to settle
    time.sleep(0.5)

    # 5-second delay before triggering the ESP to type
    print("Waiting 5 seconds before sending GO...")
    time.sleep(2)

    ser.write(b"GO\n")
    ser.flush()
    print("Sent GO")
    time.sleep(0.2)
    ser.close()

if __name__ == "__main__":
    main()
