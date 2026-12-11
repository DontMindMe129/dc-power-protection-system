"""Q6 base-emitter reverse stress check.
current : schematic as is (no D14, R47 68R). Adds an explicit E->B breakdown diode (VEBO ~6 V, real silicon ~7-9 V)
          so the sim shows what happens when Q6's reverse B-E junction breaks down.
fix     : schematic rev 1.0. D14 (1N4148) back across Q6 B-E (anode E, cathode B) + Schottky D21 in series Q6E -> R47 (47 R) -> gate,
          blocking the gate -> Q6E -> D14 -> Q5 fast discharge path, so turn-on stays on R25 220k + C19.
"""
import sys, os, math
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ngs, inrush as inr

EXTRA_MODELS = """
.model DEBBD D(Is=1e-30 Rs=20 Bv=7 Ibv=10u N=1)
.model DSS14 D(Is=5e-6 Rs=0.08 N=1.2 Cjo=100p Bv=40)
"""
def netlist(variant, vin, cload, rload, pulse_line, tstop, tmax):
    s = inr.netlist(vin, 0.2, 1e-6, cload, 0.1, rload, 'proposed', tstop, tmax)
    s = s.replace('R47 q6e gc 220', 'R47 q6e gc 68')
    s = s.replace('Vctl ctl 0 PULSE(0 3.3 100u 100n 100n 1 2)', pulse_line)
    s = s.replace('.options', EXTRA_MODELS + '.options')
    # explicit reverse B-E breakdown of Q6 (cathode at emitter): conducts when Ve - Vb > ~7 V
    s = s.replace('Qq6 cs drv q6e Q2N3904', 'Qq6 cs drv q6e Q2N3904\nDbeq6 drv q6e DEBBD')
    if variant == 'fix':
        s = s.replace('R47 q6e gc 68', 'D21 q6e q6d DSS14\nR47 q6d gc 47\nD14 q6e drv D1N4148')  # R47 = 47 R as in schematic rev 1.0
    return s

def turn_on(variant, vin, cload):
    ngs.run(netlist(variant, vin, cload, vin / 1.0, 'Vctl ctl 0 PULSE(0 3.3 100u 100n 100n 1 2)', '20m', '2u'))
    t = ngs.vec('time'); i = ngs.vec('vsense#branch'); veb = [e - b for e, b in zip(ngs.vec('v(q6e)'), ngs.vec('v(drv)'))]
    ibd = None
    return max(i), max(veb)

def turn_off(variant, vin):
    to = 20e-3
    pl = ('Vctl ctl 0 3.3\nSq7 b5 0 sh 0 SW1\nVsh sh 0 PULSE(0 3.3 ' + f'{to} 20n 20n 1 2)\n'
          '.model SW1 SW(Ron=0.05 Roff=1e9 Vt=1.5 Vh=0.1)')
    ngs.run(netlist(variant, vin, 0, vin / 2.5, pl, '20.3m', '0.02u'))
    t = ngs.vec('time'); i = ngs.vec('vsense#branch'); gc = ngs.vec('v(gc)'); cs = ngs.vec('v(cs)')
    k0 = max(k for k in range(len(t)) if t[k] < to)
    k1 = next(k for k in range(k0, len(t)) if i[k] < 0.1 * i[k0])
    k2 = min(range(len(t)), key=lambda k: abs(t[k] - (to + 100e-6)))
    return (t[k1] - to) * 1e6, gc[k2] - cs[k2], i[-1]

if __name__ == '__main__':
    for variant in ('current', 'fix'):
        print(f'== {variant}')
        for vin in (5, 12, 15):
            for c in (100e-6, 220e-6):
                ipk, veb = turn_on(variant, vin, c)
                print(f'   turn-on Vin={vin:2d} V C={c*1e6:3.0f} uF: Ipk={ipk:5.2f} A, max(Ve-Vb) of Q6 = {veb:5.2f} V')
            toff, vgs_off, i_end = turn_off(variant, vin)
            print(f'   turn-off Vin={vin:2d} V: {toff:5.1f} us to <10% I, Vgs 100 us after = {vgs_off:+.2f} V, I_end={i_end*1e3:.2f} mA')
