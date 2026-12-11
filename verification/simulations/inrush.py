"""Turn-on inrush of the load switch (Q3/Q4 back-to-back, Q5/Q6 driver) into an RC load.
Values follow the live schematic. Source/wiring/load are assumptions, swept.
"""
import sys, os, math, json
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ngs

MODELS = """
* AOD4185 approximation (datasheet-level): Rds ~10 mOhm @-10V, ~17 mOhm @-4.5V, Vth ~-2 V, Ciss ~2.6 nF, Crss ~0.2 nF
.model PAOD4185 VDMOS pchan Vto=-2.0 Kp=40 Rd=4m Rs=2m Rg=3 Cgdmax=1.2n Cgdmin=0.15n a=0.5 Cgs=2.4n Cjo=0.8n Is=1e-11 Rb=5m lambda=0.01
.model Q2N3904 NPN(Is=6.734f Xti=3 Eg=1.11 Vaf=74.03 Bf=416.4 Ne=1.259 Ise=6.734f Ikf=66.78m Xtb=1.5 Br=.7371 Nc=2 Isc=0 Ikr=0 Rc=1 Cjc=3.638p Mjc=.3085 Vjc=.75 Fc=.5 Cje=4.493p Mje=.2593 Vje=.75 Tr=239.5n Tf=301.2p Itf=.4 Vtf=4 Xtf=2 Rb=10)
.model D1N4148 D(Is=2.52n Rs=0.568 N=1.752 Cjo=4p M=0.4 tt=20n)
.model DZ15 D(Is=1n Rs=5 Bv=15 Ibv=1m Cjo=50p)
"""

def netlist(vin, rsrc, lsrc, cload, esr, rload, variant, tstop, tmax):
    if variant == 'current':
        drive = """
R25 gc drv 1k
D14 q6e drv D1N4148
R24 cs gc 100k
"""
    else:  # proposed slew control
        drive = """
R25 gc drv 220k
R24 cs gc 2.2Meg
Cm gc cmx 10n
Rm cmx vload 1k
"""
    cl = f"Cl vload clx {cload}\nResr clx 0 {esr}\n" if cload > 0 else ""
    return f"""inrush
{MODELS}
Vs src 0 {vin}
Rsrc src s1 {rsrc}
Lsrc s1 vin {lsrc}
* fuse + Q1 + Q2 lumped
Rpath vin vprot 0.06
C2 vprot c2x 10u
R_c2 c2x 0 0.01
Vsense vprot shn 0
R14 shn swin 0.01
Mq3 swin g3 cs cs PAOD4185
Mq4 vload g4 cs cs PAOD4185
R22 gc g3 100
R23 gc g4 100
D5 gc cs DZ15
R26 cs drv 1k
Qq6 cs drv q6e Q2N3904
R47 q6e gc 220
{drive}
Qq5 drv b5 0 Q2N3904
R27 ctl b5 1k
R28 b5 0 10k
Vctl ctl 0 PULSE(0 3.3 100u 100n 100n 1 2)
Rl vload 0 {rload}
{cl}
.options method=gear reltol=1e-3
.tran 0.1u {tstop} 0 {tmax}
"""

def analyse(variant, vin, rsrc, cload):
    esr = 0.01 if cload < 10e-6 else 0.1
    rload = vin / 1.0  # 1 A steady load
    tstop, tmax = ('1.5m', '0.2u') if variant == 'current' else ('20m', '2u')
    ngs.run(netlist(vin, rsrc, 1e-6, cload, esr, rload, variant, tstop, tmax))
    t = ngs.vec('time'); i = ngs.vec('vsense#branch'); vl = ngs.vec('v(vload)')
    # INA180A3 ~150 kHz single pole + 2 V/us slew (1 V/A at its output) -> comparator at 2.253 A
    tau = 1 / (2 * math.pi * 150e3)
    y = 0.0; ypk = 0.0; over = 0.0; first_trip = None
    for k in range(1, len(t)):
        dt = t[k] - t[k-1]
        tgt = y + (i[k] - y) * (1 - math.exp(-dt / tau))
        tgt = min(tgt, y + 2e6 * dt)  # slew limit 2 A/us equivalent
        y = tgt; ypk = max(ypk, y)
        if y > 2.253:
            over += dt
            if first_trip is None: first_trip = t[k] - 100e-6
    k10 = next((k for k in range(len(t)) if t[k] > 100e-6 and vl[k] > 0.9 * vin * 0.98), None)
    rise = (t[k10] - 100e-6) if k10 else None
    return dict(variant=variant, vin=vin, rsrc=rsrc, c_uF=round(cload * 1e6, 1), ipk=round(max(i), 2),
                ina_pk=round(ypk, 2), t_over_us=round(over * 1e6, 1),
                trip=over > 1e-6, rise_us=round(rise * 1e6, 1) if rise else None)

if __name__ == '__main__':
    variant = sys.argv[1]
    caps = [0, 1e-6, 4.7e-6, 10e-6, 22e-6, 47e-6, 100e-6, 220e-6, 470e-6]
    out = []
    for vin in (5, 12, 15):
        for rsrc in (0.05, 0.2, 0.5):
            for c in caps:
                r = analyse(variant, vin, rsrc, c); out.append(r)
                print(json.dumps(r), flush=True)
    json.dump(out, open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'results', f'inrush_{variant}.json'), 'w'), indent=1)
