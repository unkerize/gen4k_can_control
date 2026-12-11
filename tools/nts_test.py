import sys, time, struct
import serial

def crc16(b):
    c = 0xFFFF
    for x in b:
        c ^= x
        for _ in range(8):
            c = (c >> 1) ^ 0xA001 if c & 1 else c >> 1
    return c

class Nts:
    def __init__(self, port='COM4', baud=115200, addr=1):
        self.s = serial.Serial(port, baud, timeout=0.3)
        self.addr = addr

    def call(self, cmd, data=b'', wait=0.3):
        fr = bytes([self.addr, cmd]) + data
        c = crc16(fr)
        fr += bytes([c & 255, c >> 8])
        self.s.reset_input_buffer()
        self.s.write(fr)
        r = b''
        t0 = time.time()
        last = None
        while time.time() - t0 < max(wait, 0.5):
            chunk = self.s.read(self.s.in_waiting or 1)
            if chunk:
                r += chunk
                last = time.time()
            elif last is not None and time.time() - last > 0.02:
                break
        if len(r) < 4:
            return None, r
        ok = crc16(r) == 0
        return ok, r[:-2]


if __name__ == '__main__':
    n = Nts(sys.argv[1] if len(sys.argv) > 1 else 'COM4')
    ok, r = n.call(1, bytes([0x12, 0x34]))
    print('cm1 echo  ok=%s resp=%s' % (ok, r.hex() if r else r))
    ok, r = n.call(2)
    print('cm2 monitor ok=%s len=%s' % (ok, len(r) if r else r))
    if r:
        print(r.hex())
    ok, r = n.call(3)
    print('cm3 cfg ok=%s len=%s' % (ok, len(r) if r else r))
    if r:
        print(r.hex())
    ok, r = n.call(9)
    print('cm9 ok=%s resp=%s' % (ok, r))
