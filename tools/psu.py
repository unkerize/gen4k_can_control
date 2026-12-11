import sys, time, struct
sys.path.insert(0, '.')
from bridge import Bridge

PERIODIC = (0x1001117E, 0x108111FE, 0x100011FE, 0x108081FE)

SCALE = {
    0x0E: ('hours', 1.0),
    0x70: ('pin_w', 1024.0),
    0x71: ('f_hz', 1024.0),
    0x72: ('iin_a', 1024.0),
    0x73: ('pout_w', 1024.0),
    0x74: ('eff', 1024.0),
    0x75: ('uout_v', 1024.0),
    0x76: ('ilim_raw', 1.0),
    0x78: ('uin_v', 1024.0),
    0x7F: ('tout_c', 1024.0),
    0x80: ('tin_c', 1024.0),
    0x81: ('r81', 1024.0),
    0x82: ('iout_a', 1024.0),
    0x83: ('status', 1.0),
}


class Psu(Bridge):
    def drain(self, secs):
        out = []
        t0 = time.time()
        while time.time() - t0 < secs:
            ok, got, raw = self.can_log(6)
            if ok and got:
                out += got[0]
            time.sleep(0.01)
        return out

    def flush(self):
        for _ in range(20):
            ok, got, raw = self.can_log(6)
            if not ok or not got or not got[0]:
                break

    def telemetry(self, secs=1.0):
        self.flush()
        self.can_tx(0x108040FE, bytes(8))
        fr = self.drain(secs)
        d = {}
        for e in fr:
            if e[1] in (0x1081407F, 0x1081407E) and len(e[4]) == 8:
                code = e[4][1]
                v = struct.unpack('>I', e[4][4:8])[0]
                name, k = SCALE.get(code, ('r%02X' % code, 1.0))
                d[name] = v / k if k != 1.0 else v
        return d, fr

    def write_reg(self, reg, value, secs=0.6):
        self.flush()
        data = bytes([1, reg, 0, 0]) + struct.pack('>I', value)
        ok, r = self.can_tx(0x108180FE, data)
        fr = self.drain(secs)
        ack = [e for e in fr if e[1] == 0x1081807E]
        return ok and r[2] == 0, ack, fr


if __name__ == '__main__':
    p = Psu('COM4')
    p.can_ctrl(1)
    p.can_ctrl(3)
    d, _ = p.telemetry()
    print(d)
