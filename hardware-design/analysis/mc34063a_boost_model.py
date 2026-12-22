"""MC34063A boost behavioural model - FLEET DEVICE Rev 1.2D (validation support, not a vendor SPICE model).

Cycle-by-cycle time-step model of the MC34063A oscillator (CT ramp, Ichg/Idischg), SR latch,
feedback comparator and current limit, driving L3 (Sumida CDRH104RNP-101NC, typical L(I) curve
digitised from the datasheet), Rsc bank, D8 (SS14), C6 + ESR and the Omron G2R-1 12 VDC coil.
Values and assumptions: see MC34063A_BOOST_VALIDATION.md. Run: python mc34063a_boost_model.py
"""
import math
import numpy as np

I_PTS = np.array([0.0, 0.3, 0.6, 0.9, 1.05, 1.2, 1.35, 1.5, 1.65, 1.8, 2.2])
L20_PTS = np.array([99, 98.5, 97, 94, 92, 88, 84, 76, 67, 58, 40])     # uH at 20 C (typical curve)
L105_PTS = np.array([103, 102, 100, 95, 92, 82, 76, 63, 54, 36, 20])   # uH at 105 C (typical curve)


def inductance(curve, k):
    pts = L20_PTS if curve == 20 else L105_PTS
    return lambda i: k * 1e-6 * np.interp(abs(i), I_PTS, pts)


NOMINAL = dict(Vbat=3.7, CT=470e-12, Ichg=35e-6, Idis=220e-6, Lcurve=20, Lk=1.0, Rsc=0.25, DCR=0.225,
               Vth=1.25, ESR=0.3, Rcoil=275.0, Vipk=0.30, tdelay=0.3e-6,
               vsat0=0.15, rsat=0.30, vf0=0.30, rf=0.20)


def simulate(p, t_end=0.030, relay_on_at=0.010, dt=40e-9):
    dV = 0.892                       # CT swing derived from onsemi fosc / Ichg / Idischg
    vhi, vlo = 1.0 + dV, 1.0
    lf = inductance(p["Lcurve"], p["Lk"])
    kfb = 1100.0 / 11100.0           # R7 + R20 over R6 + R7 + R20
    c_out, l_coil = 220e-6, 0.98
    vct, charging, latch, lim_timer = vlo, True, False, -1.0
    il, vcap, icoil = 0.0, p["Vbat"] - 0.4, 0.0
    n = int(t_end / dt)
    n_relay = int(relay_on_at / dt)
    n_window = int((t_end - 0.008) / dt)
    s = dict(n=0, il=0.0, il2=0.0, ipk=0.0, iload=0.0)
    startup_peak = 0.0
    for k in range(n):
        vout = vcap
        comparator_low = vout * kfb < p["Vth"]
        over_limit = il * p["Rsc"] >= p["Vipk"]
        if charging:
            vct += p["Ichg"] / p["CT"] * dt
            if comparator_low and not latch:
                latch = True
            if latch and over_limit:
                if lim_timer < 0:
                    lim_timer = p["tdelay"]
                lim_timer -= dt
                if lim_timer <= 0:
                    vct = vhi
            if vct >= vhi:
                charging, latch, lim_timer = False, False, -1.0
        else:
            if not over_limit:
                vct -= (p["Idis"] - p["Ichg"]) / p["CT"] * dt
            if vct <= vlo:
                charging = True
        on = charging and latch
        if on:
            vl = p["Vbat"] - il * (p["Rsc"] + p["DCR"]) - (p["vsat0"] + p["rsat"] * il)
            i_diode = 0.0
        else:
            vl = (p["Vbat"] - il * (p["Rsc"] + p["DCR"]) - (vout + p["vf0"] + p["rf"] * il)) if il > 0 else 0.0
            i_diode = max(il, 0.0)
        il = max(il + vl / lf(il) * dt, 0.0) if not on else il + vl / lf(il) * dt
        if k >= n_relay:
            icoil += (vout - icoil * p["Rcoil"]) / l_coil * dt
        iload = icoil + vout / 11100.0
        vcap += (i_diode - iload) / c_out * dt
        if k < n_relay:
            startup_peak = max(startup_peak, il)
        if k >= n_window:
            s["n"] += 1
            s["il"] += il
            s["il2"] += il * il
            s["ipk"] = max(s["ipk"], il)
            s["iload"] += iload
    return dict(vout=vcap, iin_avg=s["il"] / s["n"], il_rms=math.sqrt(s["il2"] / s["n"]),
                il_peak_steady=s["ipk"], il_peak_startup=startup_peak, iload=s["iload"] / s["n"])


if __name__ == "__main__":
    for vbat in (3.0, 3.7, 4.2):
        print(vbat, simulate(dict(NOMINAL, Vbat=vbat)))
