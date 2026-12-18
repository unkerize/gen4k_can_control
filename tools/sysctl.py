import sys, struct, time, serial

PORT = 'COM4'


def crc16(b):
    c = 0xFFFF
    for x in b:
        c ^= x
        for _ in range(8):
            c = (c >> 1) ^ 0xA001 if c & 1 else c >> 1
    return c


def xfer(s, cmd, data=b'\0\0', rxlen=None, tmo=0.3):
    f = bytes([1, cmd]) + data
    c = crc16(f)
    f += bytes([c & 0xFF, c >> 8])
    s.reset_input_buffer()
    s.write(f)
    t0 = time.time()
    buf = b''
    while time.time() - t0 < tmo:
        buf += s.read(256)
        if rxlen and len(buf) >= rxlen + 4:
            break
    if len(buf) < 4 or crc16(buf[:-2]) != (buf[-2] | buf[-1] << 8):
        return None
    return buf[2:-2]


def mon(s):
    d = xfer(s, 2, rxlen=96)
    if d is None or len(d) != 96:
        print('monitor: no answer', None if d is None else len(d))
        return
    t = struct.unpack('<11f2I', d[:52])
    sv, si, iset, pset = struct.unpack('<4f', d[52:68])
    link, mode, fails, ready, gen, ofl, seq, rx, adj, reg, out, res, adjv = struct.unpack('<6BHI4Bf', d[68:88])
    rpm, fset, ftgt, fmin, ffail, fok, _ = struct.unpack('<H6B', d[88:96])
    modes = ['WAIT', 'WORK', 'FAIL', 'MENU', 'PSU']
    if mode == 4:
        print('PSU output %s' % ('on' if out else 'off'))
    print('mode %s link %d gen %d fails 0x%02X | Vin %.1f F %.2f Pin %.0f | Vout %.2f Iout %.2f Pout %.0f '
          'Ilim %.1f | Tin %.0f Tout %.0f | status 0x%08X | set %.1fV %.1fA | Iset %.1f Pset %.0f' %
          (modes[mode] if mode < len(modes) else mode, link, gen, fails, t[0], t[1], t[3], t[4], t[5], t[6], t[7],
           t[8], t[9], t[11], sv, si, iset, pset))
    print('fan: set %d%% tgt %d%% min %d%% rpm %d fail %d ok %d' % (fset, ftgt, fmin, rpm, ffail, fok))


def raw(s, cid, hexdata, wait=0.7):
    b = bytes(int(x, 16) for x in hexdata.split())
    assert len(b) == 8
    if xfer(s, 11, struct.pack('<I', cid) + b, rxlen=2) is None:
        print('cmd11: no answer')
        return
    time.sleep(wait)
    d = xfer(s, 12, rxlen=52)
    if d is None:
        print('cmd12: no answer')
        return
    n = d[0]
    print('TX %08X: %s' % (cid, ' '.join('%02X' % x for x in b)))
    if n == 0:
        print('  no answer from PS')
    for i in range(n):
        rid = struct.unpack('<I', d[4 + i * 12:8 + i * 12])[0]
        r = d[8 + i * 12:16 + i * 12]
        line = '  RX %08X: %s' % (rid, ' '.join('%02X' % x for x in r))
        if r[1] == 0x87:
            line += '  min %.0f%% target %.0f%% rpm %d' % ((r[2] << 8 | r[3]) / 256, (r[4] << 8 | r[5]) / 256,
                                                         r[6] << 8 | r[7])
        print(line)


PRESET = {
    'max':   (0x108180FE, '01 34 00 01 00 00 00 00'),
    'auto':  (0x108180FE, '01 34 00 00 00 00 00 00'),
    'd100':  (0x108180FE, '01 14 64 00 00 00 00 00'),
    'dauto': (0x108180FE, '01 14 00 00 00 00 00 00'),
    'read':  (0x108182FE, '01 87 00 00 00 00 00 00'),
}

if __name__ == '__main__':
    a = sys.argv[1:]
    if a and a[0].upper().startswith('COM'):
        PORT = a.pop(0)
    s = serial.Serial(PORT, 115200, timeout=0.02)
    if not a or a[0] == 'mon':
        mon(s)
    elif a[0] in PRESET:
        raw(s, *PRESET[a[0]])
    elif a[0] == 'raw':
        raw(s, int(a[1], 16), ' '.join(a[2:]))
    elif a[0] == 'get':
        raw(s, 0x108182FE, '01 %s 00 00 00 00 00 00' % a[1])
    elif a[0] == 'duty':
        raw(s, 0x108180FE, '01 14 %02X 00 00 00 00 00' % int(a[1]))
    s.close()
