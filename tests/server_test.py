import socket
import subprocess
import time

PORT = 4242


def connect(name):
    client = socket.create_connection(("127.0.0.1", PORT), 5)
    lines = client.makefile("r", newline="\n")
    assert lines.readline() == "WELCOME\n"
    client.sendall(f"{name}\n".encode())
    return client, lines


def ask(player, command):
    player[0].sendall(f"{command}\n".encode())
    return player[1].readline().strip()


def test_player():
    player = connect("red")
    assert player[1].readline().strip().isdigit()
    assert player[1].readline().strip() == "10 12"
    assert ask(player, "Forward") == "ok"
    assert ask(player, "Look").startswith("[")
    assert "food" in ask(player, "Inventory")
    assert ask(player, "Unknown") == "ko"
    player[0].sendall(b"For")
    time.sleep(0.2)
    player[0].sendall(b"ward\n")
    assert player[1].readline().strip() == "ok"


def test_gui():
    gui = connect("GRAPHIC")
    assert gui[1].readline().strip() == "msz 10 12"


def test_wrong_team():
    assert connect("nope")[1].readline().strip() == "ko"


server = subprocess.Popen(["./zappy_server", "-p", str(PORT), "-x", "10", "-y", "12", "-n", "red", "blue", "-c", "2", "-f", "100"], stdout=subprocess.DEVNULL)
try:
    time.sleep(1)
    test_player()
    test_gui()
    test_wrong_team()
    assert server.poll() is None
    print("Everything is ok")
finally:
    server.kill()
