import socket, subprocess, time, os
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor

root = Path(__file__).resolve().parents[1]
def binary(name):
    return root / (name+'.exe' if os.name=='nt' else 'bin/'+name)

def connect():
    return socket.create_connection(('127.0.0.1',5000),timeout=3)

def ask(s, data):
    s.sendall(data+b'\n')
    result = b''
    while not result.endswith(b'\n'):
        part = s.recv(128)
        assert part, 'Unexpected disconnect'
        result += part
    return result[:-1]

def burst(i):
    with connect() as s:
        for _ in range(10):
            assert ask(s,b'PING')==b'PONG'
        assert ask(s,b'QUIT')==b'BYE'

server = subprocess.Popen([binary('tracker')],stdout=subprocess.PIPE,text=True)
try:
    assert 'Listening' in server.stdout.readline(), 'Stop any running tracker first'
    with connect() as a:
        a.sendall(b'PI')
        with connect() as b:
            assert ask(b,b'HELLO')==b'WELCOME'
            a.sendall(b'NG\nSTATUS\nABC\r\n')
            with a.makefile('rb') as lines:
                assert [lines.readline() for _ in range(3)]==[b'PONG\n',b'TRACKER ACTIVE\n',b'UNKNOWN COMMAND\n']
            assert ask(b,b'COUNT')==b'2'
            print('PASS split, combined, concurrent and COUNT')
        with ThreadPoolExecutor(8) as pool:
            list(pool.map(burst, range(24)))
        with connect() as c:
            c.sendall(b'x'*4097)
            assert c.recv(1)==b''
        for _ in range(100):
            if ask(a,b'COUNT')==b'1': break
            time.sleep(.02)
        else: raise AssertionError('Worker count did not recover')
        assert ask(a,b'QUIT')==b'BYE'
        assert a.recv(1)==b''
        print('PASS 240 PINGs, oversized line, disconnect cleanup and QUIT')
    output=subprocess.check_output([binary('client')],input='PING\nSTATUS\nQUIT\n',text=True,timeout=4)
    assert output.splitlines()==['Tracker response: PONG','Tracker response: TRACKER ACTIVE','Tracker response: BYE']
    assert subprocess.check_output([binary('client'),'HELLO'],text=True,timeout=4).strip()=='Tracker response: WELCOME'
    print('PASS interactive and single-command client')
    print('All Day 2 tests passed')
finally:
    server.terminate()
    server.wait(timeout=5)
