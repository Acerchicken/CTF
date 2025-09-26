import socket

HOST = "0.0.0.0"
PORT = 5000

with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as s:
    s.connect((HOST, PORT))
    task = s.recv(1024).decode().strip()
    print("Server send:", task)

    # Parse
    if task.startswith("TASK:"):
        expr = task.split(":")[1]  # ví dụ "5+3"
        result = eval(expr)  # cẩn thận, chỉ dùng demo
        msg = f"ANS:{result}\n"
        s.sendall(msg.encode())

        response = s.recv(1024).decode().strip()
        print("Server phản hồi:", response)
