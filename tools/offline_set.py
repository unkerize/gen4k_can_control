import sys, time, os
sys.path.insert(0, '.')
from psu import Psu

p = Psu(os.environ.get('PSU_PORT', 'COM7'))
p.can_ctrl(1)
args = sys.argv[1:]
N = 3
while args:
    a = args.pop(0)
    if a.startswith('n='):
        N = int(a[2:])
        continue
    reg, val = a.split('=')
    reg = int(reg, 16)
    val = int(round(float(val) * 1024)) if '.' in val else int(val)
    ok, ack, fr = p.write_reg(reg, val)
    print('write %02X=%d queued=%s ack=%s' % (reg, val, ok, [(hex(e[1]), e[4].hex()) for e in ack]), flush=True)
for i in range(N):
    d, fr = p.telemetry()
    print('#%d uout=%.3f ilim_raw=%s iout=%s r81=%s pout=%s status=%s' % (
        i, d.get('uout_v', -1), d.get('ilim_raw'), d.get('iout_a'), d.get('r81'), d.get('pout_w'), d.get('status')), flush=True)
    time.sleep(1.5)
