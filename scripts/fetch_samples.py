#!/usr/bin/env python3
"""
Downloads curated CC0-1.0 Latin/Salsa percussion WAV samples from:
- Versilian Community Sample Library (sgossner/VCSL)
- Virtuosity Drums (sfzinstruments/virtuosity_drums)
Both repositories are licensed under CC0-1.0 (Public Domain).
"""

import os
import sys
import urllib.parse
import urllib.request
import wave
from concurrent.futures import ThreadPoolExecutor, as_completed

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT_DIR = os.path.join(ROOT, "assets", "samples")

VCSL_BASE = "https://raw.githubusercontent.com/sgossner/VCSL/master/"
VD_BASE = "https://raw.githubusercontent.com/sfzinstruments/virtuosity_drums/master/"

SAMPLES = [
    # --- QUINTO (VCSL Conga set) ---
    ("quinto_open_v1_rr1.wav", VCSL_BASE + "Membranophones/Struck Membranophones/Conga/Quinto_HitN_v1_rr1_Sum.wav"),
    ("quinto_open_v1_rr2.wav", VCSL_BASE + "Membranophones/Struck Membranophones/Conga/Quinto_HitN_v1_rr2_Sum.wav"),
    ("quinto_open_v2_rr1.wav", VCSL_BASE + "Membranophones/Struck Membranophones/Conga/Quinto_HitN_v2_rr1_Sum.wav"),
    ("quinto_open_v2_rr2.wav", VCSL_BASE + "Membranophones/Struck Membranophones/Conga/Quinto_HitN_v2_rr2_Sum.wav"),
    ("quinto_open_v3_rr1.wav", VCSL_BASE + "Membranophones/Struck Membranophones/Conga/Quinto_HitN_v3_rr1_Sum.wav"),
    ("quinto_open_v3_rr2.wav", VCSL_BASE + "Membranophones/Struck Membranophones/Conga/Quinto_HitN_v3_rr2_Sum.wav"),

    ("quinto_slap_v1_rr1.wav", VCSL_BASE + "Membranophones/Struck Membranophones/Conga/Quinto_HitFM1_v1_rr1_Sum.wav"),
    ("quinto_slap_v1_rr2.wav", VCSL_BASE + "Membranophones/Struck Membranophones/Conga/Quinto_HitFM1_v1_rr2_Sum.wav"),
    ("quinto_slap_v2_rr1.wav", VCSL_BASE + "Membranophones/Struck Membranophones/Conga/Quinto_HitFM1_v2_rr1_Sum.wav"),
    ("quinto_slap_v2_rr2.wav", VCSL_BASE + "Membranophones/Struck Membranophones/Conga/Quinto_HitFM1_v2_rr2_Sum.wav"),

    # --- CONGA (VCSL Conga set) ---
    ("conga_open_v1_rr1.wav", VCSL_BASE + "Membranophones/Struck Membranophones/Conga/Conga_HitN_v1_rr1_Sum.wav"),
    ("conga_open_v1_rr2.wav", VCSL_BASE + "Membranophones/Struck Membranophones/Conga/Conga_HitN_v1_rr2_Sum.wav"),
    ("conga_open_v2_rr1.wav", VCSL_BASE + "Membranophones/Struck Membranophones/Conga/Conga_HitN_v2_rr1_Sum.wav"),
    ("conga_open_v2_rr2.wav", VCSL_BASE + "Membranophones/Struck Membranophones/Conga/Conga_HitN_v2_rr2_Sum.wav"),
    ("conga_open_v3_rr1.wav", VCSL_BASE + "Membranophones/Struck Membranophones/Conga/Conga_HitN_v3_rr1_Sum.wav"),
    ("conga_open_v3_rr2.wav", VCSL_BASE + "Membranophones/Struck Membranophones/Conga/Conga_HitN_v3_rr2_Sum.wav"),

    ("conga_mute_v1_rr1.wav", VCSL_BASE + "Membranophones/Struck Membranophones/Conga/Conga_HitFM_v1_rr1_Sum.wav"),
    ("conga_mute_v1_rr2.wav", VCSL_BASE + "Membranophones/Struck Membranophones/Conga/Conga_HitFM_v1_rr2_Sum.wav"),
    ("conga_mute_v2_rr1.wav", VCSL_BASE + "Membranophones/Struck Membranophones/Conga/Conga_HitFM_v2_rr1_Sum.wav"),
    ("conga_mute_v2_rr2.wav", VCSL_BASE + "Membranophones/Struck Membranophones/Conga/Conga_HitFM_v2_rr2_Sum.wav"),

    # --- TUMBA (VCSL Conga set) ---
    ("tumba_open_v1_rr1.wav", VCSL_BASE + "Membranophones/Struck Membranophones/Conga/Tumba_HitN_v1_rr1_Sum.wav"),
    ("tumba_open_v1_rr2.wav", VCSL_BASE + "Membranophones/Struck Membranophones/Conga/Tumba_HitN_v1_rr2_Sum.wav"),
    ("tumba_open_v2_rr1.wav", VCSL_BASE + "Membranophones/Struck Membranophones/Conga/Tumba_HitN_v2_rr1_Sum.wav"),
    ("tumba_open_v2_rr2.wav", VCSL_BASE + "Membranophones/Struck Membranophones/Conga/Tumba_HitN_v2_rr2_Sum.wav"),
    ("tumba_open_v3_rr1.wav", VCSL_BASE + "Membranophones/Struck Membranophones/Conga/Tumba_HitN_v3_rr1_Sum.wav"),
    ("tumba_open_v3_rr2.wav", VCSL_BASE + "Membranophones/Struck Membranophones/Conga/Tumba_HitN_v3_rr2_Sum.wav"),

    ("tumba_mute_v1_rr1.wav", VCSL_BASE + "Membranophones/Struck Membranophones/Conga/Tumba_HitFM_v2_rr1_Sum.wav"),
    ("tumba_mute_v1_rr2.wav", VCSL_BASE + "Membranophones/Struck Membranophones/Conga/Tumba_HitFM_v2_rr2_Sum.wav"),
    ("tumba_mute_v2_rr1.wav", VCSL_BASE + "Membranophones/Struck Membranophones/Conga/Tumba_HitFM_v3_rr1_Sum.wav"),
    ("tumba_mute_v2_rr2.wav", VCSL_BASE + "Membranophones/Struck Membranophones/Conga/Tumba_HitFM_v3_rr2_Sum.wav"),

    # --- TIMBAL MACHO 13" (Virtuosity Drums) ---
    ("timb13_v1_rr1.wav", VD_BASE + "Samples/perc/oh/timbales/timb13_vl1_rr1.wav"),
    ("timb13_v1_rr2.wav", VD_BASE + "Samples/perc/oh/timbales/timb13_vl1_rr2.wav"),
    ("timb13_v2_rr1.wav", VD_BASE + "Samples/perc/oh/timbales/timb13_vl2_rr1.wav"),
    ("timb13_v2_rr2.wav", VD_BASE + "Samples/perc/oh/timbales/timb13_vl2_rr2.wav"),
    ("timb13_v3_rr1.wav", VD_BASE + "Samples/perc/oh/timbales/timb13_vl3_rr1.wav"),
    ("timb13_v3_rr2.wav", VD_BASE + "Samples/perc/oh/timbales/timb13_vl3_rr2.wav"),
    ("timb13_v4_rr1.wav", VD_BASE + "Samples/perc/oh/timbales/timb13_vl4_rr1.wav"),
    ("timb13_v4_rr2.wav", VD_BASE + "Samples/perc/oh/timbales/timb13_vl4_rr2.wav"),
    ("timb13_v5_rr1.wav", VD_BASE + "Samples/perc/oh/timbales/timb13_vl5_rr1.wav"),
    ("timb13_v5_rr2.wav", VD_BASE + "Samples/perc/oh/timbales/timb13_vl5_rr2.wav"),

    # --- TIMBAL HEMBRA 14" (Virtuosity Drums) ---
    ("timb14_v1_rr1.wav", VD_BASE + "Samples/perc/oh/timbales/timb14_vl1_rr1.wav"),
    ("timb14_v1_rr2.wav", VD_BASE + "Samples/perc/oh/timbales/timb14_vl1_rr2.wav"),
    ("timb14_v2_rr1.wav", VD_BASE + "Samples/perc/oh/timbales/timb14_vl2_rr1.wav"),
    ("timb14_v2_rr2.wav", VD_BASE + "Samples/perc/oh/timbales/timb14_vl2_rr2.wav"),
    ("timb14_v3_rr1.wav", VD_BASE + "Samples/perc/oh/timbales/timb14_vl3_rr1.wav"),
    ("timb14_v3_rr2.wav", VD_BASE + "Samples/perc/oh/timbales/timb14_vl3_rr2.wav"),
    ("timb14_v4_rr1.wav", VD_BASE + "Samples/perc/oh/timbales/timb14_vl4_rr1.wav"),
    ("timb14_v4_rr2.wav", VD_BASE + "Samples/perc/oh/timbales/timb14_vl4_rr2.wav"),

    # --- TIMBAL RIMSHOT & CASCARA (VCSL Rim & Stick + Virtuosity Woodblock) ---
    ("timb_rim_v1_rr1.wav", VCSL_BASE + "Membranophones/Struck Membranophones/Tom 1/TomH_rimS_v2_rr1_Mid.wav"),
    ("timb_rim_v1_rr2.wav", VCSL_BASE + "Membranophones/Struck Membranophones/Tom 1/TomH_rimS_v2_rr2_Mid.wav"),
    ("timb_rim_v2_rr1.wav", VCSL_BASE + "Membranophones/Struck Membranophones/Tom 1/TomH_rimS_v4_rr1_Mid.wav"),
    ("timb_rim_v2_rr2.wav", VCSL_BASE + "Membranophones/Struck Membranophones/Tom 1/TomH_rimS_v4_rr2_Mid.wav"),

    ("cascara_v1_rr1.wav", VCSL_BASE + "Membranophones/Struck Membranophones/Snare Drum, Modern 3/Snare4_stick_v3_rr1_Mid.wav"),
    ("cascara_v1_rr2.wav", VCSL_BASE + "Membranophones/Struck Membranophones/Snare Drum, Modern 3/Snare4_stick_v3_rr2_Mid.wav"),
    ("cascara_v2_rr1.wav", VCSL_BASE + "Membranophones/Struck Membranophones/Snare Drum, Modern 3/Snare4_Xstick_v2_rr1_Mid.wav"),
    ("cascara_v2_rr2.wav", VCSL_BASE + "Membranophones/Struck Membranophones/Snare Drum, Modern 3/Snare4_Xstick_v2_rr2_Mid.wav"),

    # --- CAMPANAS / COWBELLS ---
    ("campana_timbal_v1_rr1.wav", VD_BASE + "Samples/perc/close/cowbell/Cowbell1_Normal_v1_rr1_Close.wav"),
    ("campana_timbal_v1_rr2.wav", VD_BASE + "Samples/perc/close/cowbell/Cowbell1_Normal_v1_rr2_Close.wav"),
    ("campana_timbal_v2_rr1.wav", VD_BASE + "Samples/perc/close/cowbell/Cowbell1_Normal_v2_rr1_Close.wav"),
    ("campana_timbal_v2_rr2.wav", VD_BASE + "Samples/perc/close/cowbell/Cowbell1_Normal_v2_rr2_Close.wav"),
    ("campana_timbal_v3_rr1.wav", VD_BASE + "Samples/perc/close/cowbell/Cowbell1_Normal_v3_rr1_Close.wav"),
    ("campana_timbal_v3_rr2.wav", VD_BASE + "Samples/perc/close/cowbell/Cowbell1_Normal_v3_rr2_Close.wav"),

    ("campana_bongo_v1_rr1.wav", VCSL_BASE + "Idiophones/Struck Idiophones/Cowbells/Cowbell2_Muted_v2_rr1_Mid.wav"),
    ("campana_bongo_v2_rr1.wav", VCSL_BASE + "Idiophones/Struck Idiophones/Cowbells/Cowbell2_Normal_v2_rr1_Mid.wav"),
    ("campana_bongo_v3_rr1.wav", VCSL_BASE + "Idiophones/Struck Idiophones/Cowbells/Cowbell2_Normal_v3_rr1_Mid.wav"),

    # --- BONGOS (Virtuosity Drums) ---
    ("bongo_hi_v1_rr1.wav", VD_BASE + "Samples/perc/close/bongoh/BongoH_Hit1_v1_rr1_Close.wav"),
    ("bongo_hi_v1_rr2.wav", VD_BASE + "Samples/perc/close/bongoh/BongoH_Hit1_v1_rr2_Close.wav"),
    ("bongo_hi_v2_rr1.wav", VD_BASE + "Samples/perc/close/bongoh/BongoH_Hit1_v2_rr1_Close.wav"),
    ("bongo_hi_v2_rr2.wav", VD_BASE + "Samples/perc/close/bongoh/BongoH_Hit1_v2_rr2_Close.wav"),
    ("bongo_hi_v3_rr1.wav", VD_BASE + "Samples/perc/close/bongoh/BongoH_Hit1_v3_rr1_Close.wav"),
    ("bongo_hi_v3_rr2.wav", VD_BASE + "Samples/perc/close/bongoh/BongoH_Hit1_v3_rr2_Close.wav"),

    ("bongo_lo_v1_rr1.wav", VD_BASE + "Samples/perc/close/bongol/BongoL_Hit1_v1_rr1_Close.wav"),
    ("bongo_lo_v1_rr2.wav", VD_BASE + "Samples/perc/close/bongol/BongoL_Hit1_v1_rr2_Close.wav"),
    ("bongo_lo_v2_rr1.wav", VD_BASE + "Samples/perc/close/bongol/BongoL_Hit1_v2_rr1_Close.wav"),
    ("bongo_lo_v2_rr2.wav", VD_BASE + "Samples/perc/close/bongol/BongoL_Hit1_v2_rr2_Close.wav"),
    ("bongo_lo_v3_rr1.wav", VD_BASE + "Samples/perc/close/bongol/BongoL_Hit1_v3_rr1_Close.wav"),
    ("bongo_lo_v3_rr2.wav", VD_BASE + "Samples/perc/close/bongol/BongoL_Hit1_v3_rr2_Close.wav"),

    # --- CLAVE, GUIRO, SHAKER, JAM BLOCK ---
    ("clave_v1_rr1.wav", VD_BASE + "Samples/perc/close/claves/Claves1_Hit_v1_rr1_Close.wav"),
    ("clave_v1_rr2.wav", VD_BASE + "Samples/perc/close/claves/Claves1_Hit_v1_rr2_Close.wav"),
    ("clave_v2_rr1.wav", VD_BASE + "Samples/perc/close/claves/Claves1_Hit_v2_rr1_Close.wav"),
    ("clave_v2_rr2.wav", VD_BASE + "Samples/perc/close/claves/Claves1_Hit_v2_rr2_Close.wav"),
    ("clave_v3_rr1.wav", VD_BASE + "Samples/perc/close/claves/Claves1_Hit_v3_rr1_Close.wav"),
    ("clave_v3_rr2.wav", VD_BASE + "Samples/perc/close/claves/Claves1_Hit_v3_rr2_Close.wav"),

    ("guiro_fast_rr1.wav", VD_BASE + "Samples/perc/close/guiro/Guiro_Fast_rr1_Close.wav"),
    ("guiro_fast_rr2.wav", VD_BASE + "Samples/perc/close/guiro/Guiro_Fast_rr2_Close.wav"),
    ("guiro_med_rr1.wav", VD_BASE + "Samples/perc/close/guiro/Guiro_Med_rr1_Close.wav"),
    ("guiro_med_rr2.wav", VD_BASE + "Samples/perc/close/guiro/Guiro_Med_rr2_Close.wav"),

    ("shaker_down_rr1.wav", VD_BASE + "Samples/perc/close/shaker/LShaker_Shake1D_rr1_Close.wav"),
    ("shaker_up_rr1.wav", VD_BASE + "Samples/perc/close/shaker/LShaker_Shake1U_rr1_Close.wav"),

    ("jamblock_hi_rr1.wav", VD_BASE + "Samples/perc/oh/woodblock/woodblock_hi_vl4_rr1.wav"),
    ("jamblock_hi_rr2.wav", VD_BASE + "Samples/perc/oh/woodblock/woodblock_hi_vl6_rr1.wav"),
    ("jamblock_lo_rr1.wav", VD_BASE + "Samples/perc/oh/woodblock/woodblock_lo_vl4_rr1.wav"),
    ("jamblock_lo_rr2.wav", VD_BASE + "Samples/perc/oh/woodblock/woodblock_lo_vl6_rr1.wav"),

    # --- EXTRA CONGAS (Virtuosity Drums close mic for Solo Congas preset) ---
    ("conga17_hm_v1_rr1.wav", VD_BASE + "Samples/perc/close/conga/Conga_17_HitHM1_1_70_rr1_Close.wav"),
    ("conga17_hm_v1_rr2.wav", VD_BASE + "Samples/perc/close/conga/Conga_17_HitHM1_1_70_rr2_Close.wav"),
    ("conga17_hm_v2_rr1.wav", VD_BASE + "Samples/perc/close/conga/Conga_17_HitHM1_71_127_rr1_Close.wav"),
    ("conga17_hm_v2_rr2.wav", VD_BASE + "Samples/perc/close/conga/Conga_17_HitHM1_71_127_rr2_Close.wav"),

    ("conga22_open_v1_rr1.wav", VD_BASE + "Samples/perc/close/conga/Conga_22_HitN_1_50_rr1_Close.wav"),
    ("conga22_open_v2_rr1.wav", VD_BASE + "Samples/perc/close/conga/Conga_22_HitN_51_100_rr1_Close.wav"),
    ("conga22_open_v3_rr1.wav", VD_BASE + "Samples/perc/close/conga/Conga_22_HitN_101_127_rr1_Close.wav"),

    ("tumba24_open_v1_rr1.wav", VD_BASE + "Samples/perc/close/tumba/Tumba_24_HitN_1_40_rr1_Close.wav"),
    ("tumba24_open_v2_rr1.wav", VD_BASE + "Samples/perc/close/tumba/Tumba_24_HitN_71_100_rr1_Close.wav"),
    ("tumba24_open_v3_rr1.wav", VD_BASE + "Samples/perc/close/tumba/Tumba_24_HitN_101_127_rr1_Close.wav"),

    # --- EXTRA BONGOS (VCSL Muted & Roll for Solo Bongo preset) ---
    ("bongo_hi_mute_v1_rr1.wav", VCSL_BASE + "Membranophones/Struck Membranophones/Bongos/BongoH_HitMuted1_v1_rr1_Mid.wav"),
    ("bongo_hi_mute_v2_rr1.wav", VCSL_BASE + "Membranophones/Struck Membranophones/Bongos/BongoH_HitMuted1_v2_rr1_Mid.wav"),
    ("bongo_hi_mute_v3_rr1.wav", VCSL_BASE + "Membranophones/Struck Membranophones/Bongos/BongoH_HitMuted1_v3_rr1_Mid.wav"),
    ("bongo_hi_roll_rr1.wav", VCSL_BASE + "Membranophones/Struck Membranophones/Bongos/BongoH_Roll_v2_rr1_Mid.wav"),
    ("bongo_hi_roll_rr2.wav", VCSL_BASE + "Membranophones/Struck Membranophones/Bongos/BongoH_Roll_v3_rr1_Mid.wav"),

    ("bongo_lo_mute_v1_rr1.wav", VCSL_BASE + "Membranophones/Struck Membranophones/Bongos/BongoL_HitMuted2_v1_rr1_Mid.wav"),
    ("bongo_lo_mute_v2_rr1.wav", VCSL_BASE + "Membranophones/Struck Membranophones/Bongos/BongoL_HitMuted2_v2_rr1_Mid.wav"),
    ("bongo_lo_mute_v3_rr1.wav", VCSL_BASE + "Membranophones/Struck Membranophones/Bongos/BongoL_HitMuted2_v3_rr1_Mid.wav"),
    ("bongo_lo_roll_rr1.wav", VCSL_BASE + "Membranophones/Struck Membranophones/Bongos/BongoL_Roll_v2_rr1_Mid.wav"),
    ("bongo_lo_roll_rr2.wav", VCSL_BASE + "Membranophones/Struck Membranophones/Bongos/BongoL_Roll_v3_rr1_Mid.wav"),

    # --- EXTRA CAMPANA MUTED (VCSL) ---
    ("campana_timbal_mute_v1.wav", VCSL_BASE + "Idiophones/Struck Idiophones/Cowbells/Cowbell1_Muted_v2_rr1_Mid.wav"),
    ("campana_timbal_mute_v2.wav", VCSL_BASE + "Idiophones/Struck Idiophones/Cowbells/Cowbell1_Muted_v3_rr1_Mid.wav"),
]


def download_one(filename: str, url: str) -> tuple[str, int]:
    dest = os.path.join(OUT_DIR, filename)
    if os.path.exists(dest) and os.path.getsize(dest) > 44:
        return filename, os.path.getsize(dest)

    # Encode spaces safely in path
    parsed = urllib.parse.urlsplit(url)
    safe_path = urllib.parse.quote(parsed.path)
    safe_url = urllib.parse.urlunsplit((parsed.scheme, parsed.netloc, safe_path, parsed.query, parsed.fragment))

    req = urllib.request.Request(safe_url, headers={"User-Agent": "DonKeySalsaPerc/1.0"})
    with urllib.request.urlopen(req, timeout=30) as resp:
        data = resp.read()
    with open(dest, "wb") as f:
        f.write(data)
    # Verify RIFF/WAVE header
    if data[:4] != b"RIFF" or data[8:12] != b"WAVE":
        raise ValueError(f"Invalid WAV header in {filename}")
    return filename, len(data)


def main() -> int:
    os.makedirs(OUT_DIR, exist_ok=True)
    total_bytes = 0
    errors = []
    with ThreadPoolExecutor(max_workers=8) as pool:
        futs = {pool.submit(download_one, fn, url): fn for fn, url in SAMPLES}
        for fut in as_completed(futs):
            fn = futs[fut]
            try:
                name, size = fut.result()
                total_bytes += size
            except Exception as exc:
                errors.append((fn, str(exc)))

    if errors:
        for fn, err in errors:
            print(f"ERROR {fn}: {err}", file=sys.stderr)
        return 1

    print(f"Downloaded {len(SAMPLES)} CC0 samples ({total_bytes / (1024 * 1024):.2f} MB) into {OUT_DIR}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
