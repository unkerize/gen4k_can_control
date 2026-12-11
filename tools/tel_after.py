import sys, time, os
sys.path.insert(0, '.')
from psu import Psu

QUIET = float(sys.argv[1]) if len(sys.argv) > 1 else 0
N = int(sys.argv[2]) if len(sys.argv) > 2 else 3
time.sleep(QUIET)
p = Psu(os.environ.get('PSU_PORT', 'COM7'))
p.can_ctrl(1)
for i in range(N):
    d, fr = p.telemetry()
    print('#%d uout=%.3f ilim_raw=%s iout=%s r81=%s pout=%s status=%s' % (
        i, d.get('uout_v', -1), d.get('ilim_raw'), d.get('iout_a'), d.get('r81'), d.get('pout_w'), d.get('status')), flush=True)
    time.sleep(2.0)
