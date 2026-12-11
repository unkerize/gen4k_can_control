import struct, time, sys
from nts_test import Nts

LOG_FMT = '<IIBB8s'
LOG_SZ = struct.calcsize(LOG_FMT)
ST_FMT = '<IIIIIIIHBB'
ST_SZ = struct.calcsize(ST_FMT)


class Bridge(Nts):
    def can_tx(self, can_id, data=b''):
        ok, r = self.call(10, struct.pack('<IB', can_id, len(data)) + bytes(data))
        return ok, r

    def can_log(self, max_cnt=6):
        ok, r = self.call(11, bytes([max_cnt]), wait=0.15)
        if not ok:
            return ok, None, r
        n, dropped = r[2], r[3]
        ents = []
        for i in range(n):
            ts, cid, dlc, fl, d = struct.unpack_from(LOG_FMT, r, 4 + i * LOG_SZ)
            ents.append((ts, cid, dlc, fl, d[:dlc]))
        return ok, (ents, dropped), r

    def can_status(self):
        ok, r = self.call(12)
        if not ok:
            return None
        v = struct.unpack_from(ST_FMT, r, 2)
        keys = ['tx_ok', 'tx_fail', 'rx_total', 'log_dropped', 'psr', 'ecr', 'rxf1s',
                'log_count', 'tx_active', 'mode']
        d = dict(zip(keys, v))
        d['tec'] = d['ecr'] & 0xff
        d['rec'] = (d['ecr'] >> 8) & 0x7f
        d['bus_off'] = bool(d['psr'] & 0x80)
        return d

    def can_ctrl(self, action):
        return self.call(13, bytes([action]))


if __name__ == '__main__':
    b = Bridge(sys.argv[1] if len(sys.argv) > 1 else 'COM4')
    print(b.can_status())
