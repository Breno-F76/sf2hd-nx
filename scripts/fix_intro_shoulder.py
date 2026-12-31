#!/usr/bin/env python3
"""Seamlessly completes the clipped right shoulder/sleeve/arm of the blonde fighter
in h24-opening-title-v7 (p27-00.png, p27-01.png, p27-02.png) for 16:9 Widescreen."""
import os
import numpy as np
from PIL import Image, ImageFilter

os.makedirs("assets/overrides/h24-opening-title-v7", exist_ok=True)
os.makedirs("assets/intro_inspect/preview", exist_ok=True)


def smoothstep(e0, e1, x):
    diff = e1 - e0
    if isinstance(diff, np.ndarray):
        denom = np.where(np.abs(diff) < 1e-6, 1e-6, diff)
    else:
        denom = 1e-6 if abs(diff) < 1e-6 else diff
    t = np.clip((x - e0) / denom, 0.0, 1.0)
    return t * t * (3.0 - 2.0 * t)


def sample_rgb(img, sx, sy):
    x0 = np.floor(sx).astype(np.int32)
    y0 = np.floor(sy).astype(np.int32)
    x1 = np.clip(x0 + 1, 0, img.shape[1] - 1)
    y1 = np.clip(y0 + 1, 0, img.shape[0] - 1)
    x0 = np.clip(x0, 0, img.shape[1] - 1)
    y0 = np.clip(y0, 0, img.shape[0] - 1)
    fx = (sx - x0)[..., None]
    fy = (sy - y0)[..., None]
    c00 = img[y0, x0, :3]
    c10 = img[y0, x1, :3]
    c01 = img[y1, x0, :3]
    c11 = img[y1, x1, :3]
    return (c00 * (1.0 - fx) + c10 * fx) * (1.0 - fy) + (c01 * (1.0 - fx) + c11 * fx) * fy


def fix_p27_00():
    im = Image.open("assets/intro_inspect/clean/p27-00.png").convert("RGBA")
    src = np.array(im, dtype=np.float32)
    H, W = src.shape[:2]  # 384, 512
    NW = 592
    out = np.zeros((H, NW, 4), dtype=np.float32)
    out[:, :W] = src

    # Exact top contour at x=496..511:
    # (496, 169) -> (502, 175) -> (508, 183) -> (511, 187.5)
    # Tangent at (511, 187.5): dy/dx ≈ 1.45 -> dx/dy ≈ 0.69
    def sleeve_right_x(y):
        if y < 180.0:
            # Smoothly connect from (505, 179.5) to (511, 187.5)
            return 505.0 + (y - 179.5) * 0.75
        if y <= 286.0:
            # Starts at (511, 187.5) with dx/dy ≈ 0.70, gracefully arching down to (556, 286)
            t = max(0.0, (y - 187.5) / (286.0 - 187.5))
            # C1 continuous curve: x(0)=511, x'(0)=45*1.55/98.5 ≈ 0.71, x(1)=556, x'(1)=0
            return 511.0 + 45.0 * (1.0 - (1.0 - t) ** 1.65)
        else:
            # Cuff lip tucks in smoothly by 5px between y=286..296
            u = (y - 286.0) / 10.0
            return 556.0 - 5.0 * float(smoothstep(0.0, 1.0, u))

    # Cuff hem curve y_cuff(x): matches original at x=504 (277), x=511 (278), curves smoothly to (554, 293)
    def cuff_y_at(x):
        dx = max(0.0, x - 504.0)
        return 277.0 + 0.14 * dx + 0.0036 * dx * dx

    # Muscular upper arm silhouette behind sleeve cuff starting at y=268 (NO gap/notch under cuff!)
    def arm_right_x(y):
        if y < 268.0:
            return 511.0
        # At y=268..288: smoothly meets under cuff around x=546
        # At y=288..383: smooth rounded deltoid/tricep curve peaking at x=564 around y=344, tapering to x=560 at y=383
        t = (y - 268.0) / (383.0 - 268.0)
        # Smooth anatomical silhouette
        return 534.0 + 30.0 * np.sin(np.clip(t * 0.96 + 0.08, 0.0, 1.0) * np.pi * 0.68)

    yy, xx = np.mgrid[0:H, 0:NW].astype(np.float32)
    x_slv = np.array([sleeve_right_x(y) for y in range(H)], dtype=np.float32)[:, None]
    x_arm = np.array([arm_right_x(y) for y in range(H)], dtype=np.float32)[:, None]
    y_cuf = np.array([cuff_y_at(x) for x in range(NW)], dtype=np.float32)[None, :]

    # Sleeve alpha mask (for x >= 507)
    in_sleeve_x = 1.0 - smoothstep(x_slv - 1.4, x_slv + 0.4, xx)
    in_sleeve_y_bot = 1.0 - smoothstep(y_cuf - 1.5, y_cuf + 1.5, yy)
    in_sleeve_y_top = smoothstep(184.5, 187.5, yy)
    sleeve_alpha = in_sleeve_x * in_sleeve_y_bot * in_sleeve_y_top

    # Arm alpha mask (starts well above cuff hem so there is ZERO transparent notch!)
    in_arm_x = 1.0 - smoothstep(x_arm - 1.4, x_arm + 0.4, xx)
    in_arm_y_top = smoothstep(y_cuf - 10.0, y_cuf - 4.0, yy)
    arm_alpha = in_arm_x * in_arm_y_top

    # --- Sleeve texture synthesis ---
    ext = np.clip(xx - 509.0, 0.0, 120.0)
    dy_follow = y_cuf - cuff_y_at(509.0)
    # Gently follow curved fabric weave downward along the shoulder slope
    src_x_slv = np.clip(509.0 - ext * 0.65, 435.0, 509.0)
    src_y_slv = np.clip(yy - dy_follow * 0.90, 188.0, 274.0)
    slv_rgb = sample_rgb(src, src_x_slv, src_y_slv)

    # Smooth low-frequency color anchor from column x=508..510 so seam luminance is 100% identical
    dist_to_slv_edge = np.clip((x_slv - xx) / 44.0, 0.0, 1.0)
    cyl_shade_slv = 0.77 + 0.23 * (dist_to_slv_edge ** 0.52)
    slv_rgb[..., 0] *= (cyl_shade_slv * 0.96 + 0.04)
    slv_rgb[..., 1] *= (cyl_shade_slv * 0.98 + 0.02)
    slv_rgb[..., 2] *= (cyl_shade_slv * 1.015)
    # Top-outer sunlit highlight on shoulder curve
    rim_slv = smoothstep(250.0, 192.0, yy) * smoothstep(12.0, 2.0, x_slv - xx) * 14.0
    slv_rgb += rim_slv[..., None]
    # Stitched cuff hem ridge & soft fold
    dist_cuf = y_cuf - yy
    hem_hi = np.exp(-((dist_cuf - 7.0) / 3.5) ** 2) * 11.0
    hem_lo = np.exp(-((dist_cuf - 1.2) / 2.2) ** 2) * 26.0
    slv_rgb = np.clip(slv_rgb + hem_hi[..., None] - hem_lo[..., None], 0.0, 255.0)

    # --- Muscular arm skin synthesis (avoid mirror pinch!) ---
    # Blend two offset samples so skin grain continues naturally without a symmetric "butterfly" crease at x=511:
    # Base flow shifts gradually down-left along the deltoid curvature
    # 1) Smooth base tone extrapolated from a blurred column strip (x=496..510) -> zero symmetric crease!
    arm_strip = src[278:384, 494:511, :3]
    arm_smooth_im = Image.fromarray(np.clip(arm_strip, 0, 255).astype(np.uint8)).filter(ImageFilter.GaussianBlur(radius=4.5))
    arm_base_col = np.array(arm_smooth_im, dtype=np.float32)[:, -3:, :].mean(axis=1)  # (106, 3)

    # Sample base color along curved y following cuff & muscle contour
    y_rel = np.clip((yy - dy_follow * 0.72) - 278.0, 0.0, 105.0)
    y0i = np.floor(y_rel).astype(np.int32)
    y1i = np.clip(y0i + 1, 0, 105)
    fy = (y_rel - y0i)[..., None]
    arm_base = arm_base_col[y0i] * (1.0 - fy) + arm_base_col[y1i] * fy

    # High-frequency organic skin texture (pores, subtle sheen) extracted from interior arm (x=445..505)
    # tiled smoothly with a gentle diagonal warp so it never mirrors into a vertical pinch!
    src_blurred = np.array(im.convert("RGB").filter(ImageFilter.GaussianBlur(radius=5.0)), dtype=np.float32)
    hf_detail = src[:, :, :3] - src_blurred  # zero-mean high-freq skin detail!
    src_x_hf = 450.0 + np.mod(ext * 0.85, 52.0)
    # Fade HF smoothly near modulo wrap using a second phase-shifted sample
    src_x_hf2 = 450.0 + np.mod(ext * 0.85 + 26.0, 52.0)
    w_hf = 0.5 - 0.5 * np.cos(2.0 * np.pi * np.mod(ext * 0.85, 52.0) / 52.0)
    src_y_hf = np.clip(yy - dy_follow * 0.55, 290.0, 380.0)
    # Sample HF
    def sample_arr3(a, sx, sy):
        x0 = np.clip(np.floor(sx).astype(np.int32), 0, a.shape[1] - 1)
        y0 = np.clip(np.floor(sy).astype(np.int32), 0, a.shape[0] - 1)
        x1 = np.clip(x0 + 1, 0, a.shape[1] - 1)
        y1 = np.clip(y0 + 1, 0, a.shape[0] - 1)
        fx = (sx - x0)[..., None]
        fy2 = (sy - y0)[..., None]
        return (a[y0, x0] * (1 - fx) + a[y0, x1] * fx) * (1 - fy2) + (a[y1, x0] * (1 - fx) + a[y1, x1] * fx) * fy2

    hf = sample_arr3(hf_detail, src_x_hf, src_y_hf) * w_hf[..., None] + sample_arr3(hf_detail, src_x_hf2, src_y_hf) * (1.0 - w_hf[..., None])

    # Exact edge-matched sample near x=509 fading cleanly into arm_base + hf over 18px
    w_base = smoothstep(508.0, 526.0, xx)[..., None]
    near_sample = sample_rgb(src, np.clip(509.0 - ext * 0.35, 480.0, 509.0), np.clip(yy - dy_follow * 0.65, 282.0, 382.0))
    arm_rgb = near_sample * (1.0 - w_base) + (arm_base + hf * 0.85) * w_base

    # 3D cylindrical muscle shading on outer deltoid/tricep
    under_cuf = yy - y_cuf
    cuf_ao = 1.0 - 0.54 * np.exp(-np.clip(under_cuf, 0.0, 40.0) / 8.0) * smoothstep(-3.0, 2.0, under_cuf)
    dist_to_arm_edge = np.clip((x_arm - xx) / 52.0, 0.0, 1.0)
    # Apply shading progressively as we move past x=509 so x=509 itself stays 100% seamless!
    shade_t = smoothstep(507.0, 535.0, xx)
    # Smooth warm specular highlight along upper-outer deltoid curve
    deltoid_hi = np.exp(-((yy - 322.0) / 26.0) ** 2) * np.exp(-((x_arm - xx - 22.0) / 14.0) ** 2) * 16.0 * shade_t
    # Shadow roll-off toward right contour
    r_fac = 1.0 - shade_t * (1.0 - (0.64 + 0.36 * (dist_to_arm_edge ** 0.55)))
    g_fac = 1.0 - shade_t * (1.0 - (0.55 + 0.45 * (dist_to_arm_edge ** 0.60)))
    b_fac = 1.0 - shade_t * (1.0 - (0.48 + 0.52 * (dist_to_arm_edge ** 0.66)))
    ao_eff = 1.0 - shade_t * (1.0 - cuf_ao)

    arm_rgb[..., 0] = arm_rgb[..., 0] * ao_eff * r_fac + deltoid_hi
    arm_rgb[..., 1] = arm_rgb[..., 1] * ao_eff * g_fac + deltoid_hi * 0.80
    arm_rgb[..., 2] = arm_rgb[..., 2] * ao_eff * b_fac + deltoid_hi * 0.62

    # Subtle sky-bounce rim light on outer right edge
    arm_rim = smoothstep(7.0, 1.5, x_arm - xx) * smoothstep(285.0, 320.0, yy) * shade_t
    arm_rgb[..., 0] += arm_rim * 11.0
    arm_rgb[..., 1] += arm_rim * 14.0
    arm_rgb[..., 2] += arm_rim * 19.0
    arm_rgb = np.clip(arm_rgb, 0.0, 255.0)

    # Composite sleeve OVER arm
    comp_a = np.clip(sleeve_alpha + arm_alpha * (1.0 - sleeve_alpha), 0.0, 1.0)
    comp_rgb = np.where(
        comp_a[..., None] > 1e-4,
        (slv_rgb * sleeve_alpha[..., None] + arm_rgb * arm_alpha[..., None] * (1.0 - sleeve_alpha[..., None]))
        / np.maximum(comp_a[..., None], 1e-4),
        0.0,
    )

    # Smooth feather into original across x = 505..511 (only where original is opaque for x < 511.5)
    w_ext = smoothstep(505.0, 511.0, xx)
    mask_x = xx >= 505.0
    orig_rgb = out[:, :, :3]
    orig_a = out[:, :, 3] / 255.0
    new_rgb = orig_rgb * (1.0 - w_ext[..., None]) + comp_rgb * w_ext[..., None]
    # Keep original alpha strictly for x <= 510; for x >= 511 use comp_a (with smooth transition at 510..511)
    new_a = np.where(xx < 510.5, orig_a, comp_a)

    out[mask_x, :3] = np.clip(new_rgb[mask_x], 0.0, 255.0)
    out[mask_x, 3] = np.clip(new_a[mask_x] * 255.0, 0.0, 255.0)

    res = Image.fromarray(out.astype(np.uint8), "RGBA")
    res.save("assets/overrides/h24-opening-title-v7/p27-00.png")
    res.save("assets/intro_inspect/preview/p27-00_fixed_isolated.png")
    print("Saved p27-00.png:", res.size)

    # In-game composite preview
    bg = Image.open("captures_test5/2026123005120500-CB7BAB704ABB44157835D81424700503.jpg").convert("RGBA")
    sw, sh = round(res.width * 1280 / 1536), round(res.height * 720 / 896)
    res_s = res.resize((sw, sh), Image.LANCZOS)
    prev = bg.copy()
    prev.alpha_composite(res_s, (694, 720 - sh))
    prev.crop((640, 360, 1280, 720)).save("assets/intro_inspect/preview/p27-00_ingame_preview.png")


def fix_sleeve_tip(src_path, out_path, extra_w, y_top, y_bot, bulge_x, cuff_tilt):
    """Smoothly rounds off a minor clipped t-shirt sleeve edge on p27-01 / p27-02."""
    im = Image.open(src_path).convert("RGBA")
    src = np.array(im, dtype=np.float32)
    H, W = src.shape[:2]
    NW = W + extra_w
    out = np.zeros((H, NW, 4), dtype=np.float32)
    out[:, :W] = src

    yy, xx = np.mgrid[0:H, 0:NW].astype(np.float32)
    t = np.clip((yy - y_top) / max(1.0, (y_bot - y_top)), 0.0, 1.0)
    x_edge = (W - 1.0) + bulge_x * np.sin(t * np.pi * 0.78) * (1.0 - 0.15 * t)
    in_x = 1.0 - smoothstep(x_edge - 1.3, x_edge + 0.5, xx)
    in_y = smoothstep(y_top - 1.0, y_top + 1.0, yy) * (1.0 - smoothstep(y_bot - 0.5, y_bot + 1.5, yy))
    alpha = in_x * in_y

    ext = np.clip(xx - (W - 2.0), 0.0, float(extra_w))
    sx = np.clip((W - 2.0) - ext * 0.85, float(W - 40), float(W - 2))
    sy = np.clip(yy - ext * cuff_tilt, float(y_top), float(min(H - 1, y_bot)))
    rgb = sample_rgb(src, sx, sy)
    dist = np.clip((x_edge - xx) / max(8.0, float(bulge_x)), 0.0, 1.0)
    shade = 0.78 + 0.22 * (dist ** 0.55)
    rgb[..., 0] *= shade * 0.96 + 0.04
    rgb[..., 1] *= shade * 0.98 + 0.02
    rgb[..., 2] *= shade * 1.02

    w_ext = smoothstep(W - 5.0, W - 1.0, xx)
    mask = xx >= (W - 5.0)
    new_rgb = out[:, :, :3] * (1.0 - w_ext[..., None]) + rgb * w_ext[..., None]
    new_a = np.where(xx < W - 0.5, out[:, :, 3] / 255.0, alpha)
    out[mask, :3] = np.clip(new_rgb[mask], 0.0, 255.0)
    out[mask, 3] = np.clip(new_a[mask] * 255.0, 0.0, 255.0)
    res = Image.fromarray(out.astype(np.uint8), "RGBA")
    res.save(out_path)
    print(f"Saved {out_path}: {res.size}")


if __name__ == "__main__":
    fix_p27_00()
    fix_sleeve_tip(
        "assets/intro_inspect/clean/p27-01.png",
        "assets/overrides/h24-opening-title-v7/p27-01.png",
        extra_w=32, y_top=345, y_bot=383, bulge_x=14.0, cuff_tilt=0.15,
    )
    fix_sleeve_tip(
        "assets/intro_inspect/clean/p27-02.png",
        "assets/overrides/h24-opening-title-v7/p27-02.png",
        extra_w=48, y_top=288, y_bot=383, bulge_x=24.0, cuff_tilt=0.22,
    )
