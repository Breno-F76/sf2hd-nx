#!/usr/bin/env python3
"""Generates the official-style 1024x1024 master & 256x256 Nintendo Switch icon
(assets/sf2hd_icon_256.jpg) for Street Fighter II' Champion Edition HD."""
import math
import numpy as np
from PIL import Image, ImageDraw, ImageEnhance, ImageFilter, ImageFont

W, H = 1024, 1024


def clean_portrait(path, flip_x=False, target_w=540, erode=1):
    im = Image.open(path).convert("RGBA")
    if flip_x:
        im = im.transpose(Image.FLIP_LEFT_RIGHT)
    # Trim CPS1 jagged alpha fringe softly
    r, g, b, a = im.split()
    if erode > 0:
        a = a.filter(ImageFilter.MinFilter(3))
    a = a.filter(ImageFilter.GaussianBlur(1.2))
    # Tighten alpha contrast to remove white halo
    a_np = np.array(a, dtype=np.float32)
    a_np = np.clip((a_np - 25.0) * (255.0 / 210.0), 0.0, 255.0)
    im = Image.merge("RGBA", (r, g, b, Image.fromarray(a_np.astype(np.uint8))))
    scale = target_w / im.width
    im = im.resize((target_w, round(im.height * scale)), Image.LANCZOS)
    return im


def make_background():
    yy, xx = np.mgrid[0:H, 0:W].astype(np.float32)
    cx, cy = W * 0.5, H * 0.36
    dx = (xx - cx) / (W * 0.5)
    dy = (yy - cy) / (H * 0.5)
    dist = np.sqrt(dx * dx + dy * dy)
    ang = np.arctan2(dy, dx)

    # Dynamic anime/arcade speedburst rays from center
    rays = (
        0.5
        + 0.28 * np.sin(ang * 18.0 + 0.4)
        + 0.14 * np.sin(ang * 34.0 - 1.1)
        + 0.08 * np.cos(ang * 52.0 + 0.7)
    )
    rays = np.clip(rays, 0.0, 1.0) ** 2.2

    # Base deep arcade gradient: electric indigo/blue center -> rich dark crimson/navy edges
    # Warm fiery left (Ryu/Ken), psycho crimson top-center (Bison), deep cobalt bottom
    bg = np.zeros((H, W, 3), dtype=np.float32)
    # Core dark blue-black
    bg[..., 0] = 14.0 + 28.0 * np.exp(-dist * 1.4)
    bg[..., 1] = 22.0 + 48.0 * np.exp(-dist * 1.2)
    bg[..., 2] = 58.0 + 95.0 * np.exp(-dist * 1.1)

    # Psycho crimson glow behind Bison at top-center
    b_glow = np.exp(-(((xx - W * 0.5) / 360.0) ** 2 + ((yy - H * 0.20) / 260.0) ** 2))
    bg[..., 0] += b_glow * 155.0
    bg[..., 1] += b_glow * 24.0
    bg[..., 2] += b_glow * 72.0

    # Fiery orange-gold Hadouken/Shoryuken clash energy in center
    clash = np.exp(-(((xx - W * 0.5) / 280.0) ** 2 + ((yy - H * 0.52) / 210.0) ** 2))
    bg[..., 0] += clash * 185.0
    bg[..., 1] += clash * 105.0
    bg[..., 2] += clash * 25.0

    # Speedburst rays tint (golden-cyan)
    ray_mask = rays * np.clip(1.15 - dist * 0.55, 0.15, 1.0)
    bg[..., 0] += ray_mask * 95.0
    bg[..., 1] += ray_mask * 65.0
    bg[..., 2] += ray_mask * 55.0

    # Subtle blue electric flash on left, warm red on right
    left_glow = np.exp(-(((xx - W * 0.12) / 320.0) ** 2 + ((yy - H * 0.45) / 360.0) ** 2))
    bg[..., 0] += left_glow * 25.0
    bg[..., 1] += left_glow * 75.0
    bg[..., 2] += left_glow * 150.0

    right_glow = np.exp(-(((xx - W * 0.88) / 320.0) ** 2 + ((yy - H * 0.45) / 360.0) ** 2))
    bg[..., 0] += right_glow * 155.0
    bg[..., 1] += right_glow * 48.0
    bg[..., 2] += right_glow * 22.0

    # Vignette at bottom for high logo contrast
    bot_dark = np.clip((yy - H * 0.56) / (H * 0.44), 0.0, 1.0) ** 1.4
    bg *= (1.0 - 0.55 * bot_dark[..., None])

    return Image.fromarray(np.clip(bg, 0, 255).astype(np.uint8), "RGB").convert("RGBA")


def add_glow_and_shadow(layer_rgba, glow_color=(255, 180, 30), glow_radius=18, shadow_offset=(0, 10), shadow_radius=14, shadow_alpha=215):
    w, h = layer_rgba.size
    alpha = layer_rgba.split()[3]
    out = Image.new("RGBA", (w, h), (0, 0, 0, 0))

    # Drop shadow
    sh = Image.new("RGBA", (w, h), (0, 0, 0, 0))
    sh_fill = Image.new("RGBA", (w, h), (0, 0, 0, shadow_alpha))
    sh.paste(sh_fill, shadow_offset, alpha)
    sh = sh.filter(ImageFilter.GaussianBlur(shadow_radius))
    out = Image.alpha_composite(out, sh)

    # Outer glow
    if glow_radius > 0:
        gl = Image.new("RGBA", (w, h), (0, 0, 0, 0))
        gl_fill = Image.new("RGBA", (w, h), (*glow_color, 195))
        gl.paste(gl_fill, (0, 0), alpha)
        gl = gl.filter(ImageFilter.GaussianBlur(glow_radius))
        out = Image.alpha_composite(out, gl)

    out = Image.alpha_composite(out, layer_rgba)
    return out


def main():
    canvas = make_background()

    # 1. M. Bison looming centered at top behind Ryu & Ken
    bison = clean_portrait("assets/intro_inspect/clean/vs-bison.png", flip_x=False, target_w=540, erode=1)
    bison = ImageEnhance.Contrast(bison).enhance(1.12)
    bison = ImageEnhance.Color(bison).enhance(1.10)
    # Softly fade only the very bottom 12% of Bison's shoulders into the aura
    b_arr = np.array(bison, dtype=np.float32)
    bh = b_arr.shape[0]
    fade_b = np.clip((bh - np.arange(bh, dtype=np.float32)) / (bh * 0.14), 0.0, 1.0)[:, None]
    b_arr[:, :, 3] *= fade_b
    bison = Image.fromarray(b_arr.astype(np.uint8), "RGBA")

    bison_layer = Image.new("RGBA", (W, H), (0, 0, 0, 0))
    bison_layer.paste(bison, ((W - bison.width) // 2, 34), bison)
    bison_layer = add_glow_and_shadow(bison_layer, glow_color=(220, 35, 95), glow_radius=26, shadow_offset=(0, 8), shadow_radius=16, shadow_alpha=180)
    canvas = Image.alpha_composite(canvas, bison_layer)

    # 2. Ryu (left, facing right) & Ken (right, mirrored facing left) clashing in front!
    ryu = clean_portrait("assets/intro_inspect/clean/vs-ryu.png", flip_x=False, target_w=540, erode=1)
    ryu = ImageEnhance.Contrast(ryu).enhance(1.08)
    ryu = ImageEnhance.Color(ryu).enhance(1.08)
    # Soft fade on Ryu's bottom & far-right edge so there's zero hard vertical seam in center
    r_arr = np.array(ryu, dtype=np.float32)
    rh, rw = r_arr.shape[:2]
    fade_r = np.clip((rh - np.arange(rh, dtype=np.float32)) / (rh * 0.24), 0.0, 1.0)[:, None]
    fade_rx = np.clip((rw - np.arange(rw, dtype=np.float32)) / (rw * 0.10), 0.0, 1.0)[None, :]
    r_arr[:, :, 3] *= fade_r * fade_rx
    ryu = Image.fromarray(r_arr.astype(np.uint8), "RGBA")

    ken = clean_portrait("assets/intro_inspect/clean/vs-ken.png", flip_x=True, target_w=540, erode=1)
    ken = ImageEnhance.Contrast(ken).enhance(1.08)
    ken = ImageEnhance.Color(ken).enhance(1.08)
    k_arr = np.array(ken, dtype=np.float32)
    kh, kw = k_arr.shape[:2]
    fade_k = np.clip((kh - np.arange(kh, dtype=np.float32)) / (kh * 0.24), 0.0, 1.0)[:, None]
    fade_kx = np.clip(np.arange(kw, dtype=np.float32) / (kw * 0.10), 0.0, 1.0)[None, :]
    k_arr[:, :, 3] *= fade_k * fade_kx
    ken = Image.fromarray(k_arr.astype(np.uint8), "RGBA")

    fighters = Image.new("RGBA", (W, H), (0, 0, 0, 0))
    fighters.paste(ryu, (-64, 240), ryu)
    fighters.paste(ken, (W - ken.width + 64, 240), ken)
    fighters = add_glow_and_shadow(fighters, glow_color=(255, 140, 20), glow_radius=14, shadow_offset=(0, 10), shadow_radius=16, shadow_alpha=190)
    canvas = Image.alpha_composite(canvas, fighters)

    # 3. Subtle dark gradient band behind bottom logo so text pops crisply even at 256x256
    band = np.zeros((H, W, 4), dtype=np.float32)
    yy = np.arange(H, dtype=np.float32)[:, None]
    band_a = np.clip((yy - 565.0) / 210.0, 0.0, 1.0) ** 1.3 * 190.0
    band[:, :, 0] = 6.0
    band[:, :, 1] = 10.0
    band[:, :, 2] = 28.0
    band[:, :, 3] = band_a
    canvas = Image.alpha_composite(canvas, Image.fromarray(band.astype(np.uint8), "RGBA"))

    # 4. Crisp Street Fighter II' HD Logo
    sf2 = Image.open("assets/intro_inspect/clean/logo-sf2.png").convert("RGBA")
    bbox = sf2.getbbox()
    sf2 = sf2.crop(bbox)
    logo_w = 910
    logo_h = round(sf2.height * (logo_w / sf2.width))
    sf2 = sf2.resize((logo_w, logo_h), Image.LANCZOS)
    sf2 = ImageEnhance.Color(sf2).enhance(1.12)
    sf2 = ImageEnhance.Contrast(sf2).enhance(1.08)

    logo_layer = Image.new("RGBA", (W, H), (0, 0, 0, 0))
    lx = (W - logo_w) // 2
    ly = 568
    logo_layer.paste(sf2, (lx, ly), sf2)
    # Thick dark outline + fiery orange-gold glow for maximum legibility at 256x256
    alpha_l = logo_layer.split()[3]
    outline = Image.new("RGBA", (W, H), (0, 0, 0, 0))
    outline_a = alpha_l.filter(ImageFilter.MaxFilter(11))
    outline.paste(Image.new("RGBA", (W, H), (8, 12, 32, 245)), (0, 0), outline_a)
    logo_comp = Image.alpha_composite(outline, logo_layer)
    logo_comp = add_glow_and_shadow(logo_comp, glow_color=(255, 165, 20), glow_radius=18, shadow_offset=(0, 10), shadow_radius=14, shadow_alpha=235)
    canvas = Image.alpha_composite(canvas, logo_comp)

    # 5. "CHAMPION EDITION" golden banner right below logo
    ce = Image.open("assets/intro_inspect/clean/logo-ce.png").convert("RGBA")
    ce = ce.crop(ce.getbbox())
    ce_w = 790
    ce_h = round(ce.height * (ce_w / ce.width))
    ce = ce.resize((ce_w, ce_h), Image.LANCZOS)
    ce = ImageEnhance.Contrast(ce).enhance(1.15)
    ce_layer = Image.new("RGBA", (W, H), (0, 0, 0, 0))
    cx_ce = (W - ce_w) // 2
    cy_ce = ly + logo_h + 14
    ce_layer.paste(ce, (cx_ce, cy_ce), ce)
    ce_out = Image.new("RGBA", (W, H), (0, 0, 0, 0))
    ce_out.paste(Image.new("RGBA", (W, H), (20, 8, 2, 250)), (0, 0), ce_layer.split()[3].filter(ImageFilter.MaxFilter(9)))
    ce_comp = Image.alpha_composite(ce_out, ce_layer)
    ce_comp = add_glow_and_shadow(ce_comp, glow_color=(255, 150, 15), glow_radius=10, shadow_offset=(0, 6), shadow_radius=8, shadow_alpha=230)
    canvas = Image.alpha_composite(canvas, ce_comp)

    # 6. Sleek metallic "HD" badge at top-right corner
    badge = Image.new("RGBA", (W, H), (0, 0, 0, 0))
    bd = ImageDraw.Draw(badge)
    bx0, by0, bx1, by1 = 838, 34, 988, 114
    bd.rounded_rectangle([bx0, by0, bx1, by1], radius=18, fill=(18, 24, 48, 230), outline=(255, 205, 65, 255), width=6)
    try:
        font = ImageFont.truetype("C:/Windows/Fonts/impact.ttf", 58)
    except Exception:
        font = ImageFont.load_default()
    bd.text(((bx0 + bx1) // 2, (by0 + by1) // 2 - 2), "HD", fill=(255, 224, 90, 255), font=font, anchor="mm", stroke_width=3, stroke_fill=(40, 12, 4, 255))
    badge = add_glow_and_shadow(badge, glow_color=(255, 190, 40), glow_radius=10, shadow_offset=(0, 6), shadow_radius=8, shadow_alpha=210)
    canvas = Image.alpha_composite(canvas, badge)

    # 7. Crisp inner arcade gold/blue bevel frame
    frame = Image.new("RGBA", (W, H), (0, 0, 0, 0))
    fd = ImageDraw.Draw(frame)
    fd.rectangle([0, 0, W - 1, H - 1], outline=(255, 196, 64, 230), width=14)
    fd.rectangle([14, 14, W - 15, H - 15], outline=(20, 34, 82, 200), width=6)
    canvas = Image.alpha_composite(canvas, frame)

    # Save 1024x1024 master + crisp 256x256 Switch JPEG
    rgb = canvas.convert("RGB")
    rgb.save("assets/sf2hd_icon_1024.png")
    icon_256 = rgb.resize((256, 256), Image.LANCZOS)
    icon_256 = ImageEnhance.Sharpness(icon_256).enhance(1.12)
    icon_256.save("assets/sf2hd_icon_256.jpg", "JPEG", quality=96, subsampling=0)
    print("Saved assets/sf2hd_icon_1024.png and assets/sf2hd_icon_256.jpg")


if __name__ == "__main__":
    main()
