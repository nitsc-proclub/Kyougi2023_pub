import socket
import os
import json
testmode = input("debug?(y/n): ") == "y"

os.makedirs('Act',exist_ok=True)

HOST_NAME = input("IPアドレスを入力: ")
PORT = int(input("ポート番号を入力: "))

sock = socket.socket(socket.AF_INET,socket.SOCK_STREAM)

sock.bind((HOST_NAME,PORT))

sock.listen(1)

print(f"listen {HOST_NAME}:{PORT}")

while True:
    print("start accept")
    client,address = sock.accept()

    print("connected {}".format(address))

    while True:
        try:
            with open(r"receive\matchinfo.json", "r", encoding="utf-8") as field:
                fieldjson = json.load(field)
        except PermissionError:
            continue
        else:
            break     


    fieldjson.pop('logs')
    client.send(bytes(json.dumps(fieldjson), 'utf-8'))

    try:
        data = client.recv(4096)
    except ConnectionResetError:
        continue

    print(f"receive {len(data)}bytes data")

    try:
        actjson = json.loads(data.decode())
    except json.decoder.JSONDecodeError:
        continue

    path = rf"Act\{actjson['model']}_{actjson['turn']}.json"

    with open(path,mode='w') as f:
        f.write(data.decode())

    print(f"save as {path}")
    client.close()
