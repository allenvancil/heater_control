from flask import Flask, request
import serial
import time

app = Flask(__name__)

SERIAL_PORT = "COM5"      # <-- change if needed
BAUD = 115200

ser = None

def open_serial():
    global ser
    if ser and ser.is_open:
        return ser
    ser = serial.Serial(SERIAL_PORT, BAUD, timeout=1, write_timeout=1)
    time.sleep(2)  # allow Arduino Due to reset after port open
    return ser

@app.route("/")
def home():
    return "OK. Use /set?d=0..100"

@app.route("/set")
def set_power():
    try:
        d = int(request.args.get("d", "0"))
        d = max(0, min(100, d))

        s = open_serial()
        msg = f"{d}\n".encode("ascii")
        s.write(msg)
        s.flush()

        return f"sent {d} to {SERIAL_PORT}\n"
    except Exception as e:
        return f"ERROR: {type(e).__name__}: {e}\n", 500
