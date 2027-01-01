#!/usr/bin/env python3
"""Transpile SF2HD v1.0.5 HLSL (SM 3.0) lighting & particle shaders to OpenGL 3.3 Core GLSL
and compile-validate every generated shader against local OpenGL before emitting generated/sf2hd_glsl_shaders.h."""
import ctypes
from ctypes import wintypes
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SF2HD = ROOT / "sf2hd_v1.0.7" / "SF2HD" / "sf2hd"
OUT_H = ROOT / "generated" / "sf2hd_glsl_shaders.h"

SHADERS = [
    ("fighters", SF2HD / "h170-ken-mar-luz-v2-filo" / "luz.hlsl", [
        ("main_ps",     1),
        ("axis_ps",     1),
        ("mirror_ps",   2),
        ("rblur_ps",    2),
        ("sol_src_ps",  1),
        ("sol_rays_ps", 1),
        ("sol_vis_ps",  1),
    ]),
    ("guile", SF2HD / "h171-guile-luz-v9-filo" / "luz.hlsl", [
        ("main_ps",   1),
        ("sunvis_ps", 1),
        ("glint_ps",  1),
        ("glq_ps",    1),
        ("glqh_ps",   1),
        ("glqv_ps",   1),
    ]),
    ("bison", SF2HD / "h178-bison-luz-v15-uf" / "luz.hlsl", [
        ("compose_ps",  3),
        ("axis_ps",     1),
        ("cascadah_ps", 3),
        ("cascadav_ps", 3),
        ("main_ps",     1),
    ]),
    ("fx", SF2HD / "h206-emisivos-v13" / "particulas.hlsl", [
        ("fx_ps",   1),
        ("fxb_ps",  1),
        ("comp_ps", 1),
    ]),
]

GLSL_HELPERS = r"""
float saturate(float x) { return clamp(x, 0.0, 1.0); }
vec2  saturate(vec2  x) { return clamp(x, 0.0, 1.0); }
vec3  saturate(vec3  x) { return clamp(x, 0.0, 1.0); }
vec4  saturate(vec4  x) { return clamp(x, 0.0, 1.0); }
float fmod(float x, float y) { return x - y * trunc(x / y); }
vec2  fmod(vec2  x, vec2  y) { return x - y * trunc(x / y); }
float h_dot(vec2 a, vec2 b) { return dot(a, b); }
float h_dot(vec3 a, vec3 b) { return dot(a, b); }
float h_dot(vec4 a, vec4 b) { return dot(a, b); }
float h_dot(vec2 a, float b) { return dot(a, vec2(b)); }
float h_dot(vec3 a, float b) { return dot(a, vec3(b)); }
float h_dot(vec4 a, float b) { return dot(a, vec4(b)); }
float h_step(float e, float x) { return step(e, x); }
vec2  h_step(vec2  e, vec2  x) { return step(e, x); }
vec3  h_step(vec3  e, vec3  x) { return step(e, x); }
vec4  h_step(vec4  e, vec4  x) { return step(e, x); }
vec4  h_step(vec4  e, float x) { return step(e, vec4(x)); }
vec3  h_step(vec3  e, float x) { return step(e, vec3(x)); }
vec2  h_step(vec2  e, float x) { return step(e, vec2(x)); }
float h_clamp(float x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, float b) { return clamp(x, a, b); }
vec3  h_clamp(vec3  x, float a, float b) { return clamp(x, a, b); }
vec4  h_clamp(vec4  x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, vec2  a, vec2  b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, vec2  b) { return clamp(x, vec2(a), b); }
vec2  h_clamp(vec2  x, vec2  a, float b) { return clamp(x, a, vec2(b)); }
vec3  h_clamp(vec3  x, float a, vec3  b) { return clamp(x, vec3(a), b); }
float h_mix(float a, float b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, vec2  t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, float t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, vec3  t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, float t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, vec4  t) { return mix(a, b, t); }
vec3  h_mix(float a, vec3  b, float t) { return mix(vec3(a), b, t); }
vec3  h_mix(vec3  a, float b, float t) { return mix(a, vec3(b), t); }
vec2  h_mix(float a, vec2  b, float t) { return mix(vec2(a), b, t); }
vec2  h_mix(vec2  a, float b, float t) { return mix(a, vec2(b), t); }
float h_pow(float a, float b) { return pow(a, b); }
vec2  h_pow(vec2  a, vec2  b) { return pow(a, b); }
vec3  h_pow(vec3  a, vec3  b) { return pow(a, b); }
vec3  h_pow(vec3  a, float b) { return pow(a, vec3(b)); }
vec4  h_pow(vec4  a, float b) { return pow(a, vec4(b)); }
"""


def strip_comments(code: str) -> str:
    code = re.sub(r"//[^\n]*", "", code)
    code = re.sub(r"/\*.*?\*/", "", code, flags=re.S)
    return code


def split_args(s: str) -> list[str]:
    args, cur, depth = [], [], 0
    for ch in s:
        if ch in "([{":
            depth += 1
            cur.append(ch)
        elif ch in ")]}":
            depth -= 1
            cur.append(ch)
        elif ch == "," and depth == 0:
            args.append("".join(cur).strip())
            cur = []
        else:
            cur.append(ch)
    if cur:
        args.append("".join(cur).strip())
    return args


def replace_call(code: str, fn_name: str, replacer) -> str:
    pat = re.compile(r"\b" + fn_name + r"\s*\(")
    out = []
    pos = 0
    while True:
        m = pat.search(code, pos)
        if not m:
            out.append(code[pos:])
            break
        out.append(code[pos:m.start()])
        i = m.end()
        depth = 1
        while i < len(code) and depth > 0:
            if code[i] == "(":
                depth += 1
            elif code[i] == ")":
                depth -= 1
            i += 1
        inner = code[m.end():i - 1]
        args = split_args(inner)
        out.append(replacer(args))
        pos = i
    return "".join(out)


def convert_tex2dlod(args: list[str]) -> str:
    samp, coord = args[0], args[1]
    c = coord.strip()
    m = re.match(r"^(?:float4|vec4)\s*\((.*)\)$", c, flags=re.S)
    if m:
        parts = split_args(m.group(1))
        if len(parts) == 3:
            return f"textureLod({samp}, ({parts[0]}), float({parts[2]}))"
        elif len(parts) == 4:
            return f"textureLod({samp}, vec2({parts[0]}, {parts[1]}), float({parts[3]}))"
    return f"textureLod({samp}, ({coord}).xy, float(({coord}).w))"


def fix_return_zero_by_fn(code: str) -> str:
    """Replace `return 0;` with typed `return vecN(0.0);` matching the enclosing function's return type."""
    out = []
    i = 0
    n = len(code)
    cur_ret = "vec4"
    brace_depth = 0
    fn_pat = re.compile(r"\b(vec2|vec3|vec4|float|int|bool)\s+\w+\s*\([^\)]*\)\s*\{")
    while i < n:
        if brace_depth == 0:
            m = fn_pat.match(code, i)
            if m:
                cur_ret = m.group(1)
                out.append(m.group(0))
                i = m.end()
                brace_depth = 1
                continue
        if code[i] == "{":
            brace_depth += 1
            out.append("{")
            i += 1
            continue
        if code[i] == "}":
            brace_depth = max(0, brace_depth - 1)
            out.append("}")
            i += 1
            continue
        if code.startswith("return", i) and (i == 0 or not code[i - 1].isalnum()):
            rm = re.match(r"return\s+0(?:\.0)?\s*;", code[i:])
            if rm:
                if cur_ret in ("vec2", "vec3", "vec4"):
                    out.append(f"return {cur_ret}(0.0);")
                elif cur_ret == "float":
                    out.append("return 0.0;")
                else:
                    out.append("return 0;")
                i += rm.end()
                continue
        out.append(code[i])
        i += 1
    return "".join(out)


def convert_common_hlsl(raw: str):
    samplers: dict[str, int] = {}
    scalar_regs: dict[str, int] = {}
    array_regs: dict[str, tuple[int, int]] = {}

    code = strip_comments(raw)

    # Extract samplers & registers
    def handle_sampler(m):
        samplers[m.group(1)] = int(m.group(2))
        return ""
    code = re.sub(r"\bsampler2D\s+(\w+)\s*:\s*register\s*\(\s*s(\d+)\s*\)\s*;", handle_sampler, code)

    def handle_const(m):
        name, arr, idx = m.group(1), m.group(2), int(m.group(3))
        if arr:
            array_regs[name] = (idx, int(arr))
        else:
            scalar_regs[name] = idx
        return ""
    code = re.sub(r"\bfloat4\s+(\w+)(?:\s*\[\s*(\d+)\s*\])?\s*:\s*register\s*\(\s*c(\d+)\s*\)\s*;", handle_const, code)

    # Strip vs_main and fx_vs
    code = re.sub(r"\bfloat4\s+vs_main\s*\([^\)]*\)\s*:\s*POSITION\s*\{[^\}]*\}", "", code)
    code = re.sub(r"\bstruct\s+V\s*\{[^\}]*\}\s*;\s*V\s+fx_vs\s*\([^\)]*\)\s*\{[^\}]*\}", "", code)

    # Strip HLSL attributes
    code = re.sub(r"\[\s*(?:loop|unroll|branch|flatten)\s*\]", "", code)
    code = re.sub(r"\bstatic\s+const\b", "const", code)
    code = re.sub(r"\bstatic\b", "", code)

    # Rename GLSL reserved keyword `flat` -> `v_flat`
    code = re.sub(r"\bflat\b", "v_flat", code)
    # Fix v1.0.7 Guile HORA: max(0, 1.0 + float3(...)) -> max(vec3(0.0), 1.0 + vec3(...))
    code = code.replace("max(0, 1.0 + float3(", "max(vec3(0.0), 1.0 + float3(")

    # Replace lin(float3 c) and srgb(float3 c) cleanly (avoid vector <= and pow(vec3, float))
    code = re.sub(
        r"float3\s+lin\s*\(\s*float3\s+c\s*\)\s*\{[^\}]+\}",
        "vec3 lin(vec3 c) { return mix(pow(abs((c + 0.055) / 1.055), vec3(2.4)), c / 12.92, lessThanEqual(c, vec3(0.04045))); }",
        code
    )
    code = re.sub(
        r"float3\s+srgb\s*\(\s*float3\s+c\s*\)\s*\{[^\}]+\}",
        "vec3 srgb(vec3 c) { c = max(c, vec3(0.0)); return mix(1.055 * pow(c, vec3(1.0 / 2.4)) - 0.055, c * 12.92, lessThanEqual(c, vec3(0.0031308))); }",
        code
    )

    # Replace HLSL array initializers
    def fix_arr_init(m):
        ty, name, n, vals = m.group(1), m.group(2), m.group(3), m.group(4)
        return f"const {ty} {name}[{n}] = {ty}[{n}]({vals});"
    code = re.sub(r"\bconst\s+(float\d?|vec\d?|int)\s+(\w+)\s*\[\s*(\d+)\s*\]\s*=\s*\{([^\}]+)\}\s*;", fix_arr_init, code)

    # Replace array constant accesses name[expr] -> uC[base + int(expr)]
    for name, (base, _cnt) in array_regs.items():
        pat = re.compile(r"\b" + name + r"\s*\[")
        out, pos = [], 0
        while True:
            m = pat.search(code, pos)
            if not m:
                out.append(code[pos:])
                break
            out.append(code[pos:m.start()])
            i, depth = m.end(), 1
            while i < len(code) and depth > 0:
                if code[i] == "[": depth += 1
                elif code[i] == "]": depth -= 1
                i += 1
            idx_expr = code[m.end():i - 1]
            out.append(f"uC[{base} + int({idx_expr})]")
            pos = i
        code = "".join(out)

    # Replace HLSL types -> GLSL types
    for src_t, dst_t in [
        ("float4", "vec4"), ("float3", "vec3"), ("float2", "vec2"),
        ("int4", "ivec4"), ("int3", "ivec3"), ("int2", "ivec2"),
        ("bool4", "bvec4"), ("bool3", "bvec3"), ("bool2", "bvec2"),
        ("float2x2", "mat2"), ("float3x3", "mat3"), ("float4x4", "mat4"),
    ]:
        code = re.sub(r"\b" + src_t + r"\b", dst_t, code)

    # Convert struct output semantics (: COLOR0, : COLOR1, : COLOR2)
    code = re.sub(r"\s*:\s*COLOR\d*\s*;", ";", code)

    # Replace HLSL functions
    code = replace_call(code, "tex2Dlod", convert_tex2dlod)
    code = replace_call(code, "tex2D", lambda a: f"texture({a[0]}, {a[1]})")
    code = replace_call(code, "clip", lambda a: f"if (({a[0]}) < 0.0) discard")
    code = re.sub(r"\blerp\s*\(", "h_mix(", code)
    code = re.sub(r"\bdot\s*\(", "h_dot(", code)
    code = re.sub(r"\bstep\s*\(", "h_step(", code)
    code = re.sub(r"\bclamp\s*\(", "h_clamp(", code)
    code = re.sub(r"\bpow\s*\(", "h_pow(", code)
    code = re.sub(r"\bfrac\s*\(", "fract(", code)
    code = re.sub(r"\brsqrt\s*\(", "inversesqrt(", code)
    code = re.sub(r"\batan2\s*\(", "atan(", code)
    code = re.sub(r"\bddx\s*\(", "dFdx(", code)
    code = re.sub(r"\bddy\s*\(", "dFdy(", code)

    # Fix scalar swizzles like Lp.xxx -> vec3(Lp)
    code = re.sub(r"\b([A-Za-z_]\w*)\.xxx\b", r"vec3(\1)", code)
    code = re.sub(r"\b([A-Za-z_]\w*)\.xx\b", r"vec2(\1)", code)

    # Fix single-line vector scalar init: vec3 a = 0, b = -1;
    def fix_vec_init(m):
        vtype, rest = m.group(1), m.group(2)
        # Only replace literal scalar initializer right after '='
        rest2 = re.sub(r"=\s*(-?\d+(?:\.\d+)?)(?=\s*[,;])", lambda mm: f"= {vtype}({float(mm.group(1))})", rest)
        return f"{vtype} {rest2}"
    code = re.sub(r"\b(vec[234])\s+([^;\n]+;)", fix_vec_init, code)

    # Fix struct zero-init `MOut o = (MOut)0;` -> `MOut o;`
    code = re.sub(r"\b(\w+)\s+(\w+)\s*=\s*\(\s*\1\s*\)\s*0\s*;", r"\1 \2;", code)

    # Fix explicit `o.s = 0; o.f = 0;` (MOut / PSOut2 / PSOut2b fields are vec4)
    code = re.sub(r"\b(o\.(?:s|f|scene|bg|obj|a|b|c))\s*=\s*0(?:\.0)?\s*;", r"\1 = vec4(0.0);", code)

    # Fix specific HLSL scalar-to-vec2/vec3 assignments in fighters/guile/bison
    code = re.sub(r"\bv\s*=\s*0\s*;", "v = vec2(0.0);", code)
    code = re.sub(r"\(\s*(vec[234])\s*\)\s*0(?:\.0)?\b", r"\1(0.0)", code)
    code = code.replace("/ sqa(NVI(T(sFg, h, FG_SZ).rgb)) : 1.0; }", "/ sqa(NVI(T(sFg, h, FG_SZ).rgb)) : vec3(1.0); }")
    code = re.sub(r"\bl\s*=\s*0\.5\s*\*\s*b\s*\+\s*v\s*\*\s*\(", "l = vec3(0.5 * b + v * (", code)
    code = re.sub(r"exp\(-r \* cY2\.x\)\);", "exp(-r * cY2.x)));", code)
    code = code.replace(": 0;\n\tvec3 N", ": vec3(0.0);\n\tvec3 N")
    code = code.replace("i % 2 ? 3.0 : 1.0", "(i % 2) != 0 ? 3.0 : 1.0")

    # Fix C-style casts `(int)expr` / `(float)expr`
    code = re.sub(r"\(\s*int\s*\)\s*(\w+(?:\.\w+)?)", r"int(\1)", code)
    code = re.sub(r"\(\s*float\s*\)\s*(\w+(?:\.\w+)?)", r"float(\1)", code)

    # Strip function entry semantics
    code = re.sub(r"\)\s*:\s*COLOR\d*\s*\{", ") {", code)
    code = re.sub(r"\b(vec[234]|float)\s+(\w+)\s*:\s*(?:VPOS|TEXCOORD\d*|COLOR\d*)", r"\1 \2", code)

    # Typed return 0; -> return vecN(0.0);
    code = fix_return_zero_by_fn(code)

    # Convert C-style (int)(expr) casts to GLSL int(expr)
    code = re.sub(r"\(\s*int\s*\)\s*\(", "int(", code)
    return code, samplers, scalar_regs


def build_entry_glsl(common_code: str, samplers: dict[str, int], scalar_regs: dict[str, int],
                     entry: str, num_outputs: int, is_fx: bool) -> str:
    hdr = ["#version 330 core\n", GLSL_HELPERS, "\n"]
    for name, unit in sorted(samplers.items(), key=lambda kv: kv[1]):
        hdr.append(f"uniform sampler2D {name};\n")
    hdr.append("uniform vec4 uC[96];\n")
    for name, reg in sorted(scalar_regs.items(), key=lambda kv: kv[1]):
        hdr.append(f"#define {name} uC[{reg}]\n")

    if is_fx and entry in ("fx_ps", "fxb_ps"):
        hdr.append("in vec4 vA;\nin vec4 vB;\nin vec4 vC;\n")

    for i in range(num_outputs):
        hdr.append(f"layout(location = {i}) out vec4 FragColor{i};\n")

    m = re.search(r"\b(\w+)\s+" + entry + r"\s*\(", common_code)
    ret_type = m.group(1) if m else "vec4"

    fields = []
    if num_outputs > 1:
        sm = re.search(r"\bstruct\s+" + ret_type + r"\s*\{([^\}]+)\}", common_code, flags=re.S)
        if sm:
            for fm in re.finditer(r"\bvec4\s+(\w+)\s*;", sm.group(1)):
                fields.append(fm.group(1))

    wrapper = ["\nvoid main() {\n"]
    wrapper.append("    vec2 _vpos = floor(gl_FragCoord.xy);\n")
    if is_fx and entry in ("fx_ps", "fxb_ps"):
        wrapper.append(f"    FragColor0 = {entry}(_vpos, vA, vB, vC);\n")
    elif num_outputs == 1:
        wrapper.append(f"    FragColor0 = {entry}(_vpos);\n")
    else:
        wrapper.append(f"    {ret_type} _r = {entry}(_vpos);\n")
        for i, fname in enumerate(fields[:num_outputs]):
            wrapper.append(f"    FragColor{i} = _r.{fname};\n")
    wrapper.append("}\n")

    return "".join(hdr) + "\n" + common_code + "\n" + "".join(wrapper)


def validate_glsl_nvidia(programs: list[tuple[str, str]]) -> bool:
    user32 = ctypes.windll.user32
    gdi32 = ctypes.windll.gdi32
    opengl32 = ctypes.windll.opengl32
    user32.CreateWindowExW.restype = wintypes.HWND
    user32.GetDC.argtypes = [wintypes.HWND]
    user32.GetDC.restype = wintypes.HDC
    user32.ReleaseDC.argtypes = [wintypes.HWND, wintypes.HDC]
    user32.DestroyWindow.argtypes = [wintypes.HWND]
    gdi32.ChoosePixelFormat.argtypes = [wintypes.HDC, ctypes.c_void_p]
    gdi32.SetPixelFormat.argtypes = [wintypes.HDC, ctypes.c_int, ctypes.c_void_p]
    opengl32.wglCreateContext.argtypes = [wintypes.HDC]
    opengl32.wglCreateContext.restype = ctypes.c_void_p
    opengl32.wglMakeCurrent.argtypes = [wintypes.HDC, ctypes.c_void_p]
    opengl32.wglDeleteContext.argtypes = [ctypes.c_void_p]

    hwnd = user32.CreateWindowExW(0, "STATIC", "glval", 0, 0, 0, 64, 64, None, None, None, None)
    hdc = user32.GetDC(hwnd)

    class PFD(ctypes.Structure):
        _fields_ = [
            ("nSize", wintypes.WORD), ("nVersion", wintypes.WORD), ("dwFlags", wintypes.DWORD),
            ("iPixelType", ctypes.c_byte), ("cColorBits", ctypes.c_byte),
            ("cRedBits", ctypes.c_byte), ("cRedShift", ctypes.c_byte),
            ("cGreenBits", ctypes.c_byte), ("cGreenShift", ctypes.c_byte),
            ("cBlueBits", ctypes.c_byte), ("cBlueShift", ctypes.c_byte),
            ("cAlphaBits", ctypes.c_byte), ("cAlphaShift", ctypes.c_byte),
            ("cAccumBits", ctypes.c_byte), ("cAccumRedBits", ctypes.c_byte),
            ("cAccumGreenBits", ctypes.c_byte), ("cAccumBlueBits", ctypes.c_byte),
            ("cAccumAlphaBits", ctypes.c_byte), ("cDepthBits", ctypes.c_byte),
            ("cStencilBits", ctypes.c_byte), ("cAuxBuffers", ctypes.c_byte),
            ("iLayerType", ctypes.c_byte), ("bReserved", ctypes.c_byte),
            ("dwLayerMask", wintypes.DWORD), ("dwVisibleMask", wintypes.DWORD),
            ("dwDamageMask", wintypes.DWORD),
        ]

    pfd = PFD()
    pfd.nSize = ctypes.sizeof(PFD)
    pfd.nVersion = 1
    pfd.dwFlags = 0x25
    pfd.cColorBits = 32
    pf = gdi32.ChoosePixelFormat(hdc, ctypes.byref(pfd))
    gdi32.SetPixelFormat(hdc, pf, ctypes.byref(pfd))
    hrc = opengl32.wglCreateContext(hdc)
    opengl32.wglMakeCurrent(hdc, hrc)

    wglGetProcAddress = opengl32.wglGetProcAddress
    wglGetProcAddress.argtypes = [ctypes.c_char_p]
    wglGetProcAddress.restype = ctypes.c_void_p

    glCreateShader = ctypes.WINFUNCTYPE(ctypes.c_uint, ctypes.c_uint)(wglGetProcAddress(b"glCreateShader"))
    glShaderSource = ctypes.WINFUNCTYPE(None, ctypes.c_uint, ctypes.c_int, ctypes.POINTER(ctypes.c_char_p), ctypes.POINTER(ctypes.c_int))(wglGetProcAddress(b"glShaderSource"))
    glCompileShader = ctypes.WINFUNCTYPE(None, ctypes.c_uint)(wglGetProcAddress(b"glCompileShader"))
    glGetShaderiv = ctypes.WINFUNCTYPE(None, ctypes.c_uint, ctypes.c_uint, ctypes.POINTER(ctypes.c_int))(wglGetProcAddress(b"glGetShaderiv"))
    glGetShaderInfoLog = ctypes.WINFUNCTYPE(None, ctypes.c_uint, ctypes.c_int, ctypes.POINTER(ctypes.c_int), ctypes.c_char_p)(wglGetProcAddress(b"glGetShaderInfoLog"))
    glDeleteShader = ctypes.WINFUNCTYPE(None, ctypes.c_uint)(wglGetProcAddress(b"glDeleteShader"))

    all_ok = True
    for name, src in programs:
        s = glCreateShader(0x8B30)
        b = src.encode("utf-8")
        ptr = ctypes.c_char_p(b)
        length = ctypes.c_int(len(b))
        glShaderSource(s, 1, ctypes.byref(ptr), ctypes.byref(length))
        glCompileShader(s)
        ok = ctypes.c_int(0)
        glGetShaderiv(s, 0x8B81, ctypes.byref(ok))
        if ok.value:
            print(f"  [GLSL OK] {name} ({len(src)} B)")
        else:
            buf = ctypes.create_string_buffer(4096)
            glGetShaderInfoLog(s, 4096, None, buf)
            print(f"  [GLSL FAIL] {name}:\n{buf.value.decode('utf-8', errors='replace')}")
            dbg = ROOT / "generated" / f"fail_{name}.frag"
            dbg.write_text(src, encoding="utf-8")
            all_ok = False
        glDeleteShader(s)

    opengl32.wglMakeCurrent(0, 0)
    opengl32.wglDeleteContext(hrc)
    user32.ReleaseDC(hwnd, hdc)
    user32.DestroyWindow(hwnd)
    return all_ok


def make_fast_glsl(pack: str, glsl: str, mode: str) -> str:
    """Emit a lean, zero-register-spill 720p-native GLSL variant for Switch MEDIA (60 FPS stock) lighting."""
    s = glsl
    # 0) Render directly at Switch native 1280x720 (-33% shaded pixels across all 12 stages!)
    s = s.replace(
        "vec2 _vpos = floor(gl_FragCoord.xy);",
        "vec2 _vpos = floor(gl_FragCoord.xy * vec2(1.2, 1.2444444444));",
    )
    if pack == "fighters":
        # Smooth hardware bilinear sampling of 1536x896 fg art into 1280x720 (zero shimmer!)
        s = s.replace(
            "vec4 fg = T(sFg, h, FG_SZ), ax = T(sAux, h, FG_SZ);",
            "vec4 fg = textureLod(sFg, (gl_FragCoord.xy * vec2(1.2, 1.2444444444)) / FG_SZ, 0.0), ax = T(sAux, h, FG_SZ);",
        )
    # 1) Fast gamma 2.0 (eliminates 6-12x pow() SFU ops per pixel!)
    s = re.sub(r"vec3 lin\(vec3 c\) \{[^\n]+\}", "vec3 lin(vec3 c) { return c * c; }", s)
    s = re.sub(r"vec3 srgb\(vec3 c\) \{[^\n]+\}", "vec3 srgb(vec3 c) { return sqrt(max(c, vec3(0.0))); }", s)
    # 1b) Zero-SFU suma_luz + skip wasted exp() when wfar==0 (95% of pixels!) + halve sombra/sol_ancho tex fetches
    s = s.replace(
        "vec3 suma_luz(vec3 C, vec3 l) { return C + (1.0 - saturate(C)) * (1.0 - exp(-l)); }",
        "vec3 suma_luz(vec3 C, vec3 l) { vec3 la = max(l, vec3(0.0)); return C + (1.0 - saturate(C)) * (la / (vec3(1.0) + la)); }",
    )
    s = s.replace(
        "float r2 = sq(LZ(i).x - X) + sq(LZ(i).y - Y), wash = exp(-r2 / (2.0 * 420.0 * 420.0)) * wfar;",
        "float wash = wfar > 0.0 ? exp(-(sq(LZ(i).x - X) + sq(LZ(i).y - Y)) * 2.834467e-6) * wfar : 0.0;",
    )
    s = s.replace(
        "for (int k = 1; k <= 8; ++k) s += own_pt(floor(h + 0.5 + d * (k * an / 8.0)), mat);\n\tfloat r = 1.0 - s / 8.0,",
        "for (int k = 1; k <= 4; ++k) s += own_pt(floor(h + 0.5 + d * (k * an * 0.25)), mat);\n\tfloat r = 1.0 - s * 0.25,",
    )
    s = s.replace(
        "for (int q = 1; q <= 8; ++q) { vec4 a2 = T(sAux, h + vec2(0, -8.0 * q), FG_SZ); if (floor(a2.a * 255.0 + 0.5) == 6.0) { an = a2; break; }\n\t\t\t\ta2 = T(sAux, h + vec2(0, 8.0 * q), FG_SZ); if (floor(a2.a * 255.0 + 0.5) == 6.0) { an = a2; break; } }",
        "for (int q = 1; q <= 2; ++q) { vec4 a2 = T(sAux, h + vec2(0, -16.0 * q), FG_SZ); if (floor(a2.a * 255.0 + 0.5) == 6.0) { an = a2; break; }\n\t\t\t\ta2 = T(sAux, h + vec2(0, 16.0 * q), FG_SZ); if (floor(a2.a * 255.0 + 0.5) == 6.0) { an = a2; break; } }",
    )
    # 2) Fast shade_fighter: skip 8-tap Nd normal blur + 32-tap edge_soft (5 taps instead of 44!)
    s = re.sub(
        r"vec3 Nd = N \* 2\.0;.*?Nd = normalize\(Nd\);",
        "vec3 Nd = N;",
        s,
        flags=re.S,
    )
    s = s.replace("if (dentro < 11.5) g_soft = edge_soft(h, mat);", "g_soft = saturate(dentro * 0.25);")
    # 3) Skip 4-to-36-tap gradf/fcov silhouette AA pass across all 1.38M pixels
    s = s.replace("vec2 g = gradf(h);  if (h_dot(g, g) > 1e-4) {", "if (false) { vec2 g = vec2(0.0);")
    s = s.replace("vec2 g = gradf(h); if (h_dot(g, g) > 1e-4) {", "if (false) { vec2 g = vec2(0.0);")

    if pack == "fighters":
        # Strip dh_corrige (25-tap floor parallax) & floor_reflect (ALTA-only)
        s = s.replace(
            "if (cR0.x > 0.0 && abs(cR2.x - 0.777) < 0.001 && (HON || h.y >= cR0.y) && (mat == 6.0 || mat == 1.0) && fg.a > 0.0) dh_corrige(h, mat, fg, ax);",
            "/* MEDIA: no dh_corrige */",
        )
        s = s.replace(
            "if (cR0.x > 0.0 && h.y >= cR0.y && (mat == 6.0 || mat == 1.0 || mat == 0.0)) o = srgb(floor_reflect(h, lin(o), mat));",
            "/* MEDIA: no planar floor_reflect */",
        )
        # Compile-time specialize stage pipelines so Mesa nouveau allocates ~20 regs instead of spilling!
        want_bla = (mode == "blanka")
        want_ken = (mode == "ken")
        want_hon = (mode == "honda")
        want_sun = (mode == "sagat")
        s = s.replace("#define BLA (cY0.x > 0.0 && cY4.w < 1.5)", f"#define BLA {'true' if want_bla else 'false'}")
        s = s.replace("#define AMAN (cY0.x != 0.0 && cY4.w < 1.5)", f"#define AMAN {'true' if want_bla else 'false'}")
        s = s.replace("#define KEN (cY0.x > 0.0 && cY4.w > 2.5)", f"#define KEN {'true' if want_ken else 'false'}")
        s = s.replace("#define HON (cY0.x > 0.0 && cY4.w >= 1.5 && cY4.w < 2.5)", f"#define HON {'true' if want_hon else 'false'}")
        if not want_sun:
            s = s.replace(
                "if (cS0.x > 0.0 && mat != 9.0 && !(mat == 1.0 && h.y < 600.0) && !(mat == 0.0 && h.y < 600.0)) {",
                "if (false) {",
            )
            s = s.replace("if (cS0.x > 0.0) {", "if (false) {")
        if want_hon:
            s = s.replace(
                "if (cY0.x > 0.0 && cY4.w < 2.5 && mat != 9.0) { vec3 C = lin(o), l; vec2 sl = sol_xy(); if (HON) sl = sol_honda(); vec3 fl0 = destellos(h, sl);\n\t\tif (HON) honda(h, mat, fg.b - fg.r, fl0, saturate(fc0), C, l); else amanecer(h, mat, fl0, saturate(fc0), C, l); o = srgb(suma_luz(C, l)); o = h_mix(o, NV(o), nv); }",
                "if (mat != 9.0) { vec3 C = lin(o), l; honda(h, mat, fg.b - fg.r, vec3(0.0), saturate(fc0), C, l); o = srgb(suma_luz(C, l)); o = h_mix(o, NV(o), nv); }",
            )
            # Gate pool splash/foam strictly to pie > 0.001 (skips entire right half of bathhouse!)
            s = s.replace(
                "if (s4 + s6 > 0.0 || mat == 1.0) { if (y > cStZ.x) {",
                "if (pie > 0.001 && (s4 + s6 > 0.0 || mat == 1.0) && y > cStZ.x) {{",
            )
            # Gate steam (va) to visible upper-left bath area (1 tap instead of 2) & remove atan()/sin() sun starburst
            s = s.replace(
                "float va = um(uC[30 + int(4)].w * (hm(x * PM.z, y * PM.y + t).a + hm(x * PM.z + 0.5, y * PM.x + t).a), cY1.z) * saturate(0.25 - cY1.w * y) * exp(min(y, 0.0) * cY2.x) * saturate(0.5 - cY2.y * x) * (1.0 - sF) * (mat == 5.0 ? 0.25 : 1.0) * (1.0 - m4 * h_step(y, -1.0));",
                "float vaW = saturate(0.25 - cY1.w * y) * saturate(0.5 - cY2.y * x) * (1.0 - sF) * (1.0 - m4 * h_step(y, -1.0));\n\tfloat va = vaW > 0.005 ? um(uC[30 + int(4)].w * (hm(x * PM.z, y * PM.y + t).a * 2.0), cY1.z) * exp(min(y, 0.0) * cY2.x) * vaW * (mat == 5.0 ? 0.25 : 1.0) : 0.0;",
            )
            s = s.replace(
                "l = vec3(0.5 * b + v * (exp(-sq(r * cY3.w)) + (0.4 + 0.3 * sq(sq(sin(atan(D.y, D.x) * 3.0 + 0.5)))) * exp(-r * cY2.x)));",
                "l = vec3(0.5 * b + v * (exp(-sq(r * cY3.w)) + 0.52 * exp(-r * cY2.x)));",
            )
        elif want_bla:
            s = s.replace(
                "if (cY0.x > 0.0 && cY4.w < 2.5 && mat != 9.0) { vec3 C = lin(o), l; vec2 sl = sol_xy(); if (HON) sl = sol_honda(); vec3 fl0 = destellos(h, sl);\n\t\tif (HON) honda(h, mat, fg.b - fg.r, fl0, saturate(fc0), C, l); else amanecer(h, mat, fl0, saturate(fc0), C, l); o = srgb(suma_luz(C, l)); o = h_mix(o, NV(o), nv); }",
                "if (mat != 9.0) { vec3 C = lin(o), l; amanecer(h, mat, vec3(0.0), saturate(fc0), C, l); o = srgb(suma_luz(C, l)); }",
            )
        else:
            s = s.replace(
                "if (cY0.x > 0.0 && cY4.w < 2.5 && mat != 9.0) { vec3 C = lin(o), l; vec2 sl = sol_xy(); if (HON) sl = sol_honda(); vec3 fl0 = destellos(h, sl);\n\t\tif (HON) honda(h, mat, fg.b - fg.r, fl0, saturate(fc0), C, l); else amanecer(h, mat, fl0, saturate(fc0), C, l); o = srgb(suma_luz(C, l)); o = h_mix(o, NV(o), nv); }",
                "/* MEDIA: no honda/amanecer */",
            )
    return s


def main():
    all_progs = []
    sampler_tables = {}
    for pack, path, entries in SHADERS:
        raw = path.read_text(encoding="utf-8", errors="replace")
        common, samplers, scalar_regs = convert_common_hlsl(raw)
        sampler_tables[pack] = samplers
        for entry, nout in entries:
            glsl = build_entry_glsl(common, samplers, scalar_regs, entry, nout, pack == "fx")
            all_progs.append((f"{pack}_{entry}", glsl))
            if pack == "fighters" and entry == "main_ps":
                for mode in ("base", "honda", "blanka", "ken", "sagat"):
                    all_progs.append((f"fighters_fast_{mode}_ps", make_fast_glsl("fighters", glsl, mode)))
            elif pack in ("guile", "bison") and entry == "main_ps":
                all_progs.append((f"{pack}_fast_main_ps", make_fast_glsl(pack, glsl, "fast")))
            elif pack == "guile" and entry == "glint_ps":
                # Half-res (768x448 in 1024x512) glint pass for Switch MEDIA mode (-75% RGBA16F fillrate!)
                gfast = glsl.replace(
                    "vec2 _vpos = floor(gl_FragCoord.xy);",
                    "vec2 _vpos = floor(gl_FragCoord.xy * 2.0);",
                )
                all_progs.append(("guile_fast_glint_ps", gfast))

    print(f"Validating {len(all_progs)} generated GLSL 330 Core shaders on local OpenGL ...")
    ok = validate_glsl_nvidia(all_progs)
    if not ok:
        sys.exit(1)

    # Clean up any old fail_*.frag files
    for f in (ROOT / "generated").glob("fail_*.frag"):
        f.unlink()

    out = ["// Auto-generated & OpenGL-validated GLSL 330 Core shaders from SF2HD v1.0.5 HLSL\n", "#pragma once\n\n"]
    out.append("struct SfGlslSamplerBind { const char* name; int unit; };\n\n")
    for pack, samplers in sampler_tables.items():
        out.append(f"static const SfGlslSamplerBind kSfSamplers_{pack}[] = {{\n")
        for sname, unit in sorted(samplers.items(), key=lambda kv: kv[1]):
            out.append(f'    {{"{sname}", {unit}}},\n')
        out.append("    {nullptr, -1}\n};\n\n")

    for name, src in all_progs:
        out.append(f'static const char* const kSfGlsl_{name} = R"SFGLSL(\n')
        out.append(src)
        out.append('\n)SFGLSL";\n\n')

    OUT_H.parent.mkdir(parents=True, exist_ok=True)
    OUT_H.write_text("".join(out), encoding="utf-8")
    print(f"SUCCESS! Wrote {OUT_H} ({OUT_H.stat().st_size / 1024:.1f} KB)")


if __name__ == "__main__":
    main()
