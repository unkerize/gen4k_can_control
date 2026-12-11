import sys, time
sys.path.insert(0, '.')
from psu import Psu

U = float(sys.argv[1]) if len(sys.argv) > 1 else 50.0
IRAW = int(sys.argv[2]) if len(sys.argv) > 2 else 68
QUIET = float(sys.argv[3]) if len(sys.argv) > 3 else 95

import os
p = Psu(os.environ.get('PSU_PORT', 'COM7'))
p.can_ctrl(1)
p.can_ctrl(3)

def tel(tag):
    d, fr = p.telemetry()
    print('%-22s uout=%.3f ilim_raw=%s iout=%s r81=%s pout=%s status=%s' % (
        tag, d.get('uout_v', -1), d.get('ilim_raw'), d.get('iout_a'), d.get('r81'), d.get('pout_w'), d.get('status')), flush=True)
    return d

tel('before')
ok, ack, fr = p.write_reg(0x01, int(U * 1024))
print('write 0x01 U=%.2f queued=%s ack=%s' % (U, ok, [(hex(e[1]), e[4].hex()) for e in ack]), flush=True)
ok, ack, fr = p.write_reg(0x04, IRAW)
print('write 0x04 raw=%d queued=%s ack=%s' % (IRAW, ok, [(hex(e[1]), e[4].hex()) for e in ack]), flush=True)
tel('after write (online)')
print('quiet %d s ...' % QUIET, flush=True)
t0 = time.time()
while time.time() - t0 < QUIET:
    p.flush()
    time.sleep(1.0)
for i in range(3):
    tel('after quiet #%d' % i)
    time.sleep(2.0)
