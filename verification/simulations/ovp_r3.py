"""Q2 OVP turn-off when V_in steps 15 V -> 24 V while running (hot over-voltage).
Comparator U1A modelled as an ideal open-collector switch with ~1 us delay at the OVP_SENSE threshold (16.0 V).
AO4435 approximated (VDMOS). D1 SMBJ15CA: Vbr ~16.7 V, Vc 24.4 V @ 24.6 A -> Rs ~0.31 ohm."""
import sys, os, math
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ngs

def netlist(r3, vstep=24, rsrc=0.2):
    return f"""ovp
.model PAO4435 VDMOS pchan Vto=-1.8 Kp=30 Rd=5m Rs=3m Rg=3 Cgdmax=0.9n Cgdmin=0.12n a=0.5 Cgs=1.8n Cjo=0.5n Is=1e-11 Rb=6m
.model DZ12 D(Is=1n Rs=5 Bv=12 Ibv=1m)
.model DTVS D(Is=1e-12 Rs=0.31 Bv=16.7 Ibv=1m N=1.5)
.model SWC SW(Ron=50 Roff=1e9 Vt=0 Vh=0.01)
Vs src 0 PWL(0 15 1m 15 1.001m {vstep})
Rsrc src s1 {rsrc}
Lsrc s1 vrev 1u
* Q1 assumed fully on: lumped into source; vrev = V_IN_REV_PROTECTED
C1 vrev 0 0.2u
Mq2 vprot g2 vrev vrev PAO4435
D3 g2 vrev DZ12
R2 g2 ocout 2.2k
R3 vrev ocout {r3}
* comparator: sinks ocout to GND while OVP_SENSE < 1.2475 V (threshold 16.0 V with 120k/10.25k)
Edet det 0 VALUE={{ V(vrev)*10.25/130.25 - 1.2475 }}
Rdl det detd 1k
Cdl detd 0 1n
Sc ocout 0 0 detd SWC
* V_PROTECTED loads: C2, internal supply ~0.1 A, load 1 A @ 15 V, D1
C2 vprot c2x 10u
Rc2 c2x 0 0.01
Rload vprot 0 15
Isup vprot 0 0.1
D1 0 vprot DTVS
.tran 0.2u 4m 0 0.5u
"""

for r3 in ('100k', '10k'):
    ngs.run(netlist(r3))
    t = ngs.vec('time'); vp = ngs.vec('v(vprot)'); vr = ngs.vec('v(vrev)'); i1 = ngs.vec('d1#branch') if False else None
    # TVS current = (vprot - Bv) region: recompute from D1 via branch not available for diode; estimate from vprot
    ts = 1.001e-3
    k_off = next((k for k in range(len(t)) if t[k] > ts and vp[k] < 1.0), None)
    vmax = max(vp)
    # time V_PROTECTED stays above 16.7 V (D1 conducting)
    above = sum(t[k] - t[k-1] for k in range(1, len(t)) if vp[k] > 16.7)
    # energy in D1: integrate (V-16.7)/0.31 * V over time when above
    e = sum((t[k]-t[k-1]) * max(0, vp[k]-16.7)/0.31 * vp[k] for k in range(1, len(t)))
    print(f'R3={r3:>4}: V_PROTECTED peak {vmax:.1f} V, D1 conducting {above*1e6:.0f} us, D1 energy ~{e*1e3:.1f} mJ, '
          f'V_PROTECTED <1 V after {((t[k_off]-ts)*1e6 if k_off else float("nan")):.0f} us')
