#!/usr/bin/env python3
"""Rigorous (distributed-parameter) long transmission line calculator.

Solves V_s = A V_r + B I_r and I_s = C V_r + D I_r with hyperbolic functions,
then shows what a shunt capacitor at the load does to the power factor.

Example:  python3 long_line.py --km 300 --kv 220 --mw 100 --pf 0.8 --target 0.95
"""
import argparse
import cmath
import math


def abcd(z, y, length):
    """z, y = series impedance / shunt admittance per km; length in km."""
    gamma_l = cmath.sqrt(z * y) * length
    zc = cmath.sqrt(z / y)
    a = cmath.cosh(gamma_l)
    return a, zc * cmath.sinh(gamma_l), cmath.sinh(gamma_l) / zc, a


def solve(kv, mw, pf, z, y, length):
    """Receiving end is the reference. Returns a dict with sending-end results."""
    vr = kv * 1e3 / math.sqrt(3)
    ir = cmath.rect(mw * 1e6 / (math.sqrt(3) * kv * 1e3 * pf), -math.acos(pf))
    a, b, c, d = abcd(z, y, length)
    vs, i_s = a * vr + b * ir, c * vr + d * ir
    ps = 3 * (vs * i_s.conjugate()).real / 1e6
    return {"vs_kv": abs(vs) * math.sqrt(3) / 1e3, "is_a": abs(i_s), "ir_a": abs(ir),
            "ps_mw": ps, "efficiency": 100 * mw / ps,
            "regulation": 100 * (abs(vs) / abs(a) - vr) / vr}


def capacitor_mvar(mw, pf, target):
    return mw * (math.tan(math.acos(pf)) - math.tan(math.acos(target)))


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("--km", type=float, default=300)
    p.add_argument("--kv", type=float, default=220, help="receiving-end line voltage")
    p.add_argument("--mw", type=float, default=100)
    p.add_argument("--pf", type=float, default=0.8, help="lagging load power factor")
    p.add_argument("--target", type=float, default=0.95)
    p.add_argument("--r", type=float, default=0.08, help="ohm/km")
    p.add_argument("--x", type=float, default=0.40, help="ohm/km")
    p.add_argument("--b", type=float, default=2.8e-6, help="siemens/km")
    p.add_argument("--hz", type=float, default=50)
    a = p.parse_args()
    z, y = complex(a.r, a.x), complex(0, a.b)
    before, after = (solve(a.kv, a.mw, pf, z, y, a.km) for pf in (a.pf, a.target))
    q = capacitor_mvar(a.mw, a.pf, a.target)
    print(f"{'':24}{'pf ' + str(a.pf):>12}{'pf ' + str(a.target):>12}")
    for key, name in (("ir_a", "Receiving current, A"), ("is_a", "Sending current, A"),
                      ("vs_kv", "Sending voltage, kV"), ("efficiency", "Efficiency, %"),
                      ("regulation", "Voltage regulation, %")):
        print(f"{name:24}{before[key]:12.2f}{after[key]:12.2f}")
    c_uf = q * 1e6 / (2 * math.pi * a.hz * (a.kv * 1e3) ** 2) * 1e6
    print(f"\nShunt capacitor bank: {q:.1f} MVAr = {c_uf:.2f} uF per phase (star)")


if __name__ == "__main__":
    main()
