import socket
import random

HOST = "10.11.68.22"
PORT = 5000

def generate_task():
    a = random.randint(1, 20)
    b = random.randint(1, 20)
    op = random.choice(["+", "-", "*", "/"])
    return a, b, op

def compute(a, b, op):
    if op == "+": return a + b
    if op == "-": return a - b
    if op == "*": return a * b
    if op == "/": return a / b  # float division
    return None

with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as s:
    s.bind((HOST, PORT))
    s.listen(1)
    print(f"Server listening on {HOST}:{PORT}")

    conn, addr = s.accept()
    with conn:
        print(f"Client connected: {addr}")

        # Sinh 1 bài toán
        a, b, op = generate_task()
        task = f"TASK:{a}{op}{b}\n"
        conn.sendall(task.encode())

        # Nhận kết quả client gửi
        data = conn.recv(1024).decode().strip()
        print("Client send:", data)

        # So sánh kết quả
        try:
            if data.startswith("ANS:"):
                client_ans = float(data.split(":")[1])
                correct = compute(a, b, op)
                if abs(client_ans - correct) < 1e-6:  # so sánh float
                    conn.sendall(b"OK\n")
                else:
                    conn.sendall(b"FAIL\n")
        except Exception as e:
            conn.sendall(b"ERROR\n")
