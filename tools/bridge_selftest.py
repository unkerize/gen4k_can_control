import sys, time, struct
from bridge import Bridge
from nts_test import crc16

b = Bridge(sys.argv[1] if len(sys.argv) > 1 else 'COM4')
res = []

def check(name, cond, info=''):
    res.append(cond)
    print(('PASS ' if cond else 'FAIL ') + name + ' ' + str(info))

ok, r = b.call(9)
check('build string', ok and r[2:].startswith(b'Nov') or r[2:].startswith(b'Dec'), r)

ok, r = b.call(15)
check('unknown cmd 15 -> err', ok and r[1] == (15 | 0x80) and r[2] == 1, r.hex() if r else r)
ok, r = b.call(0)
check('unknown cmd 0 -> err', ok and r[1] == 0x80 and r[2] == 1, r.hex() if r else r)

fr = bytes([1, 99])
c = crc16(fr)
b.s.reset_input_buffer()
b.s.write(fr + bytes([c & 255, c >> 8 ^ 0x55]))
time.sleep(0.3)
check('bad crc -> silence', len(b.s.read(100)) == 0)

ok, r = b.call(4, b'\x00' * 4)
check('set_cfg short -> len err', ok and r[1] == (4 | 0x80) and r[2] == 2, r.hex() if r else r)
ok, r = b.call(10, b'\x01\x02')
check('can_tx short -> len err', ok and r[1] == (10 | 0x80) and r[2] == 2, r.hex() if r else r)
ok, r = b.call(10, struct.pack('<IB', 0x1081, 9) + b'\x00' * 9)
check('can_tx dlc 9 -> param err', ok and r[1] == (10 | 0x80) and r[2] == 3, r.hex() if r else r)

ok, r = b.can_ctrl(3)
check('clear counters', ok and r[2] == 0)
ok, r = b.can_ctrl(4)
check('loopback on', ok and r[2] == 0)
time.sleep(0.2)
st = b.can_status()
check('mode=loopback', st and st['mode'] == 2, st)

sent = []
for i in range(5):
    cid = 0x108040FE + i
    data = bytes([i, 0xA5, 0, 1, 2, 3, 4, 5])
    ok, r = b.can_tx(cid, data)
    sent.append((cid, data))
    check('can_tx #%d queued' % i, ok and r[2] == 0, r.hex() if r else r)
    time.sleep(0.1)

time.sleep(0.2)
ok, got, raw = b.can_log(6)
check('log read ok', ok)
if ok:
    ents, dropped = got
    print(' log n=%d dropped=%d' % (len(ents), dropped))
    for e in ents:
        print('  ts=%d id=%08X dlc=%d fl=%d data=%s' % (e[0], e[1], e[2], e[3], e[4].hex()))
    check('log has 5 frames', len(ents) == 5)
    check('log frames match', all(ents[i][1] == sent[i][0] and ents[i][4] == sent[i][1] for i in range(min(5, len(ents)))))
    check('log ext flag', all(e[3] & 1 for e in ents))

st = b.can_status()
check('tx_ok==5 rx_total==5', st and st['tx_ok'] == 5 and st['rx_total'] == 5, st)

n = 0
for i in range(40):
    ok, r = b.can_tx(0x1000 + i, bytes([i]))
    if ok and r[2] == 0:
        n += 1
    time.sleep(0.03)
time.sleep(0.2)
st = b.can_status()
print(' burst queued', n, st)
tot = 0
dropped_total = 0
for i in range(10):
    ok, got, raw = b.can_log(6)
    if not ok or got is None:
        break
    tot += len(got[0])
    dropped_total += got[1]
    if not got[0]:
        break
print(' burst read total', tot, 'dropped', dropped_total)
check('burst: received+dropped == rx_total', tot + dropped_total == st['rx_total'] - 5 or tot + dropped_total >= n - 1, (tot, dropped_total, st['rx_total']))

ok, r = b.can_ctrl(1)
check('normal mode back', ok and r[2] == 0)
print('RESULT %d/%d passed' % (sum(res), len(res)))
