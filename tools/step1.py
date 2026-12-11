import sys, time
sys.path.insert(0, '.')
from psu import Psu

p = Psu('COM4')
p.can_ctrl(1)
p.can_ctrl(3)

def tel(tag):
    d, fr = p.telemetry()
    print('%-28s uout=%.3f ilim_raw=%s iout=%s pout=%s status=%s' % (
        tag, d.get('uout_v', -1), d.get('ilim_raw'), d.get('iout_a'), d.get('pout_w'), d.get('status')))
    return d

d0 = tel('baseline')

print('--- STEP 1: current limit online (reg 0x03) = 200 (10 A if k=20)')
ok, ack, fr = p.write_reg(0x03, 200)
print(' queued', ok, 'ack', [(hex(e[1]), e[4].hex()) for e in ack])
d1 = tel('after I limit')

print('--- STEP 2: voltage online (reg 0x00) = 52.0 V')
ok, ack, fr = p.write_reg(0x00, int(52.0 * 1024))
print(' queued', ok, 'ack', [(hex(e[1]), e[4].hex()) for e in ack])
time.sleep(1.0)
d2 = tel('after U set 52.0')
time.sleep(2.0)
d2b = tel('2s later')
print(p.can_status())
