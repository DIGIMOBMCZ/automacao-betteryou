"""O nascimento de Jesus em massinha, vertical 9:16. Uma função por cena; a luz da manjedoura
segue a "Adoração dos Pastores" de Gerard van Honthorst (1622, domínio público)."""
import math
import random
import bpy
from doc import *  # noqa: F401,F403

SKIN = ["#c98f68", "#b77a52", "#d9a27c", "#9a6340"]
R3 = random.Random


# ---------- movimento ----------
BICHOS = []
PASSO = 0.2          # radianos por quadro do passo a pé e do burrinho
PASSO_CAMELO = 0.17


def ss(t, a, b):
    """0 antes de a, 1 depois de b, com entrada e saída suaves."""
    u = max(0.0, min(1.0, (t - a) / (b - a)))
    return u * u * u * (u * (6 * u - 15) + 10)


_pose = K.Puppet.pose_arm


def _pose_guarda(self, side, sh=None, el=None, frame=None):
    self.__dict__.setdefault("pose", {})[side] = (sh, el)
    _pose(self, side, sh, el, frame)


K.Puppet.pose_arm = _pose_guarda


def idle(p, i, seed=0, look=0.13, nod=0.05, base=(0, 0, 0), corpo=1.0):
    """Vida contínua: cabeça, tronco, braços, respiração e piscada, tudo em curvas suaves."""
    t = i / 24
    p.head.rotation_euler = (base[0] + nod * math.sin(t * 1.9 + seed), base[1] + 0.045 * math.sin(t * 1.3 + seed * 2),
                             base[2] + look * math.sin(t * 1.15 + seed * 3))
    p.torso.rotation_euler = (corpo * 0.03 * math.sin(t * 1.5 + seed * 1.7), corpo * 0.035 * math.sin(t * 1.15 + seed * 2.3), corpo * 0.06 * math.sin(t * 0.95 + seed))
    p.torso.scale = (0.84, 0.84 + 0.012 * math.sin(t * 2.6 + seed), 0.92 + 0.014 * math.sin(t * 2.6 + seed))
    for k, (nm, (sh, el)) in enumerate(p.__dict__.get("pose", {}).items()):
        a, b = p.arm[nm]
        f = t * 1.7 + seed * 1.3 + k * 0.9
        if sh:
            a.rotation_euler = (sh[0] + 0.09 * math.sin(f), sh[1], sh[2] + 0.05 * math.sin(f * 0.7))
        if el:
            b.rotation_euler = (el[0] + 0.12 * math.sin(f + 0.8), el[1], el[2])
    m = (i + seed * 17) % 82
    c = math.sin(PI * m / 7) if m < 7 else 0.0            # fecha e abre em 7 quadros
    for l in p.lids:
        l.location = (0, 0.024 * c, 0.052 - 0.044 * c)


def vida(i):
    """Bichos: cabeça e orelhas nunca param."""
    t = i / 24
    for k, (h, b, orelhas) in enumerate(BICHOS):
        h.rotation_euler = (b[0] + 0.05 * math.sin(t * 1.1 + k), b[1] + 0.1 * math.sin(t * 1.5 + k * 2), b[2] + 0.16 * math.sin(t * 0.9 + k * 1.7))
        for q, (o, rb) in enumerate(orelhas):
            o.rotation_euler = (rb[0] + 0.14 * math.sin(t * 3.1 + q * 1.9 + k), rb[1], rb[2])


# ---------- base ----------
_ico = {}


def blob_leve(mat, loc=(0, 0, 0), scale=(1, 1, 1), rot=(0, 0, 0), parent=None, sub=3, lump=0.012, seed=None):
    """O K.blob do kit sem a subdivisão extra e com a malha em cache: 6x menos triângulos, cabe na memória."""
    if sub in _ico:
        try:
            me = _ico[sub].copy()
        except ReferenceError:
            me = None
    else:
        me = None
    if me is None:
        bpy.ops.mesh.primitive_ico_sphere_add(subdivisions=sub, radius=1)
        t = bpy.context.active_object
        bpy.ops.object.shade_smooth()
        _ico[sub] = t.data.copy()
        _ico[sub].use_fake_user = True
        me = _ico[sub].copy()
        bpy.data.objects.remove(t, do_unlink=True)
    o = bpy.data.objects.new("blob", me)
    bpy.context.scene.collection.objects.link(o)
    o.location, o.scale, o.rotation_euler, o.parent = loc, scale, rot, parent
    me.materials.append(mat)
    if lump > 0:
        t = bpy.data.textures.get("ln") or bpy.data.textures.new("ln", "CLOUDS")
        t.noise_scale, t.noise_depth = 0.55, 2
        d = o.modifiers.new("d", "DISPLACE")
        d.texture = t
        d.strength = lump / max(0.05, sum(scale) / 3)
        d.mid_level = 0.5
        d.texture_coords = "LOCAL"                          # preso à peça: a massa não ferve quando ela anda
    return o


K.blob = blob_leve
_texto = K.text


def texto(*a, **k):
    """Letras mais afastadas: o relevo arredondado do kit gruda as vizinhas."""
    o = _texto(*a, **k)
    o.data.space_character = 1.14
    return o


K.text = texto


def tira(p, *locs):
    """Remove peças da cabeça do boneco pelo lugar (|x|, y, z)."""
    for o in list(p.head.children):
        if any(abs(abs(o.location.x) - x) < 0.004 and abs(o.location.y - y) < 0.004 and abs(o.location.z - z) < 0.004 for x, y, z in locs):
            bpy.data.objects.remove(o, do_unlink=True)


def sky(col=(0.012, 0.022, 0.075), power=1.0):
    b = bpy.context.scene.world.node_tree.nodes["Background"]
    b.inputs[0].default_value = col + (1,)
    b.inputs[1].default_value = power * 0.42


def cam9(loc, target, lens=45, fstop=2.8, focus=None):
    return K.camera(loc, target, lens=lens, fstop=fstop, focus=focus)


def cone(mat, loc, r1, r2, h, parent=None):
    bpy.ops.mesh.primitive_cone_add(vertices=40, radius1=r1, radius2=r2, depth=h)
    o = bpy.context.active_object
    o.location = loc
    o.parent = parent
    o.data.materials.append(mat)
    m = o.modifiers.new("b", "BEVEL")
    m.width = 0.03
    m.segments = 3
    for p in o.data.polygons:
        p.use_smooth = True
    return o


def stars(n=60, y=-24, seed=1, x=11, z0=2, z1=22):
    r = R3(seed)
    for _ in range(n):
        s = r.uniform(0.015, 0.05)
        K.blob(K.emit("#fff3d6", 1.6, key="st"), (r.uniform(-x, x), y + r.uniform(-1, 1), r.uniform(z0, z1)), (s, s, s), sub=1, lump=0)


def big_star(loc, s=0.5):
    r = K.empty(loc, name="star")
    m = K.emit("#ffd98a", 1.3, key="bst")
    K.blob(m, (0, 0, 0), (0.24 * s, 0.08 * s, 0.24 * s), parent=r, lump=0)
    for a, l in ((0, 1.0), (PI / 2, 0.75), (PI / 4, 0.42), (-PI / 4, 0.42)):
        K.blob(m, (0, 0, 0), (0.05 * s, 0.03 * s, l * s), rot=(0, a, 0), parent=r, lump=0)
    K.blob(m, (0, 0, -1.0 * s), (0.035 * s, 0.03 * s, 1.5 * s), parent=r, lump=0)
    return r


def moon(loc, s=0.8):
    K.blob(K.emit("#f0dfb0", 0.2, key="mn"), loc, (s, 0.1, s), sub=4, lump=0.02)


def flame(loc, s=1.0, parent=None):
    """Chama em camadas: laranja por fora, amarelo por dentro."""
    r = K.empty(loc, parent=parent, name="flame")
    K.blob(K.emit("#ff7a1c", 0.42, key="fo"), (0, 0, 0), (0.34 * s, 0.3 * s, 0.42 * s), parent=r, lump=0)
    K.blob(K.emit("#ff7a1c", 0.42, key="fo"), (0.03 * s, 0, 0.42 * s), (0.17 * s, 0.15 * s, 0.46 * s), rot=(0, 0.12, 0), parent=r, lump=0)
    K.blob(K.emit("#ffd45a", 0.75, key="fi"), (0, 0.17 * s, -0.04 * s), (0.2 * s, 0.17 * s, 0.32 * s), parent=r, lump=0)
    return r


def desert(col="#a3764a"):
    K.box(K.clay(col, rough=0.7, thumb=1.0, sss=0.05), (0, -8, -0.05), (50, 44, 0.1), bevel=0)
    r = R3(4)
    for k in range(9):
        K.blob(K.clay("#8a6040" if k % 2 else "#97693f", rough=0.75, sss=0.05), (r.uniform(-13, 13), -12 - k * 1.0, -0.2),
               (r.uniform(3, 6), 1.8, r.uniform(0.7, 2.0)), sub=4, lump=0.02)
    for _ in range(16):
        s = r.uniform(0.04, 0.13)
        K.blob(K.clay("#6e5238", rough=0.8), (r.uniform(-4, 4), r.uniform(-5, 2.4), s * 0.4), (s * 1.3, s, s * 0.8), sub=2, lump=0.05)


# ---------- gente ----------
def fig(loc, rot_z=0, robe="#8a3b32", cloth="#2f4f86", skin=0, beard=None, hair="#2b1a10", sit=False, crown=None, hs=1.12,
        h=1.0, staff=False, belt="#c79a4b", turban=None, veil=True):
    """Boneco com túnica, manto e véu ou turbante, em cima do esqueleto do kit."""
    p = K.Puppet(loc, rot_z, skin=SKIN[skin], suit=robe, shirt=robe, hair=hair, female=True, sit=sit, head_scale=hs, height=h)
    tira(p, (0.078, 0.192, 0.035), (0.04, 0.13, 0.33))          # vinco do rosto e franja
    if not beard:
        tira(p, (0.09, 0.12, 0.315))
        for o in p.head.children:
            if abs(o.location.y - 0.205) < 0.004:
                o.scale = (0.036, 0.05, 0.04)                     # nariz menor
            if abs(o.location.y - 0.158) < 0.004:
                o.scale = (0.07, 0.036, 0.016)
    M = K.clay(robe, rough=0.62, wave=14, thumb=1.2)
    C = K.clay(cloth, rough=0.62, wave=12, thumb=1.3)
    if sit:
        K.blob(M, (0, 0.17, 0.4), (0.25, 0.33, 0.17), parent=p.root, sub=4)
        K.blob(M, (0, 0.38, 0.22), (0.22, 0.13, 0.24), parent=p.root, sub=4)
    else:
        cone(M, (0, 0, 0.5), 0.3, 0.17, 0.92, parent=p.root)
        cone(C, (0, -0.07, 0.68), 0.29, 0.19, 1.05, parent=p.root)
    K.tube(K.clay(belt), [(-0.2, 0.05, 0.06), (0, 0.16, 0.05), (0.2, 0.05, 0.06)], 0.022, parent=p.torso)
    K.blob(C, (0, -0.07, 0.36), (0.27, 0.15, 0.36), parent=p.torso, sub=4)
    for sx in (-1, 1):
        K.blob(C, (sx * 0.23, 0.0, 0.5), (0.13, 0.15, 0.14), parent=p.torso)
        K.blob(C, (sx * 0.17, 0.12, 0.34), (0.06, 0.05, 0.27), rot=(0.05, 0, 0), parent=p.torso)
    H = p.head
    V = K.clay(turban or cloth, rough=0.62, wave=16, thumb=1.2)
    if turban:
        for k, (z, r) in enumerate(((0.33, 0.245), (0.39, 0.225), (0.45, 0.17))):
            K.blob(V, (0, -0.03, z), (r, r, 0.06), rot=(0.12 * (-1) ** k, 0.1 * (-1) ** k, 0), parent=H, sub=4)
    elif veil:
        K.blob(V, (0, -0.075, 0.2), (0.27, 0.225, 0.285), parent=H, sub=4)
        for sx in (-1, 1):
            K.blob(V, (sx * 0.215, -0.02, -0.02), (0.065, 0.12, 0.26), parent=H)
        K.blob(V, (0, -0.13, -0.05), (0.2, 0.1, 0.26), parent=H)
        if beard:
            K.tube(K.clay(belt), [(-0.235, 0.06, 0.32), (-0.13, 0.14, 0.335), (0, 0.175, 0.34), (0.13, 0.14, 0.335), (0.235, 0.06, 0.32)], 0.02, parent=H)
    if beard:
        B = K.clay(beard, rough=0.6, wave=50, thumb=2.4)
        K.blob(B, (0, 0.125, -0.085), (0.135, 0.09, 0.12), parent=H, sub=4)
        for sx in (-1, 1):
            K.blob(B, (sx * 0.135, 0.08, 0.0), (0.05, 0.08, 0.12), parent=H)
            K.blob(B, (sx * 0.045, 0.196, 0.045), (0.05, 0.025, 0.017), rot=(0, sx * 0.25, 0), parent=H, lump=0)
    if staff:
        K.cyl(K.clay("#5b3a20", rough=0.6), (0.42, 0.2, 0.85), 0.022, 1.7, parent=p.root)
        p.pose_arm("R", (0.35, 0, -0.25), (0.9, 0, 0))
    return p


def mary(loc, rot_z=0, **k):
    return fig(loc, rot_z, robe="#a8382f", cloth="#2c4f92", skin=2, **{"hair": "#4a2a18", **k})


def joseph(loc, rot_z=0, **k):
    return fig(loc, rot_z, robe="#6a4530", cloth="#c08a35", skin=1, beard="#3a2415", **k)


# ---------- bichos ----------
def beast(loc, rot_z=0, col="#7d7268", s=1.0, horns=False, ears=0.2, down=0.0):
    """Burro ou boi; olha para +x."""
    r = K.empty(loc, name="beast")
    r.rotation_euler = (0, 0, rot_z)
    r.scale = (s, s, s)
    M = K.clay(col, rough=0.6, thumb=1.5)
    L = K.clay("#d8cdbb", rough=0.6)
    D_ = K.clay("#2a2019")
    K.blob(M, (0, 0, 0.82), (0.56, 0.25, 0.28), parent=r, sub=4)
    legs = []
    for x in (-0.36, 0.36):
        for y in (-0.13, 0.13):
            e = K.empty((x, y, 0.72), r, "leg")
            K.blob(M, (0, 0, -0.32), (0.075, 0.08, 0.36), parent=e)
            K.blob(D_, (0.02, 0, -0.67), (0.08, 0.075, 0.055), parent=e)
            legs.append(e)
    K.blob(M, (0.56, 0, 1.08), (0.15, 0.13, 0.34), rot=(0, 0.6, 0), parent=r)
    hd = K.empty((0.72, 0, 1.36), r, "bh")
    hd.rotation_euler = (0, down, 0)
    orelhas = []
    K.blob(M, (0.05, 0, 0.0), (0.19, 0.13, 0.15), parent=hd)
    K.blob(L, (0.24, 0, -0.07), (0.12, 0.1, 0.095), parent=hd)
    for sy in (-1, 1):
        K.blob(K.gloss("#0a0806", 0.1), (0.13, sy * 0.115, 0.05), (0.028, 0.02, 0.032), parent=hd, lump=0)
        K.blob(D_, (0.34, sy * 0.04, -0.05), (0.012, 0.014, 0.016), parent=hd, lump=0)
        if horns:
            K.tube(L, [(0, sy * 0.1, 0.1), (0, sy * 0.24, 0.16), (0.04, sy * 0.29, 0.3)], 0.03, parent=hd)
            o = K.blob(M, (-0.04, sy * 0.19, 0.04), (0.04, 0.1, 0.045), parent=hd)
            orelhas.append((o, (0, 0, 0)))
        else:
            orelhas.append((None, (sy * -0.22, -0.15, 0)))
            o = K.blob(M, (-0.06, sy * 0.08, 0.13 + ears), (0.04, 0.035, ears), rot=(sy * -0.22, -0.15, 0), parent=hd)
            orelhas[-1] = (o, orelhas[-1][1])
    K.tube(D_, [(-0.54, 0, 0.92), (-0.66, 0, 0.75), (-0.66, 0, 0.5)], 0.025, parent=r)
    BICHOS.append((hd, (0, down, 0), orelhas))
    return r, legs, hd


def walk(legs, i, amp=0.32, sp=PASSO):
    for k, e in enumerate(legs):
        e.rotation_euler = (0, amp * math.sin(i * sp + (0, PI, PI, 0)[k]), 0)


def sheep(loc, rot_z=0, s=0.6, seed=1, lie=False):
    r = K.empty(loc, name="sheep")
    r.rotation_euler = (0, 0, rot_z)
    r.scale = (s, s, s)
    W = K.clay("#e9e0cd", rough=0.8, thumb=2.0)
    F = K.clay("#4a3a2e", rough=0.6)
    z = 0.3 if lie else 0.55
    rr = R3(seed)
    K.blob(W, (0, 0, z), (0.42, 0.27, 0.27), parent=r, sub=4)
    for _ in range(20):
        a, b = rr.uniform(0, 2 * PI), rr.uniform(-0.3, 1.3)
        K.blob(W, (0.36 * math.cos(a) * math.cos(b), 0.24 * math.sin(a) * math.cos(b), z + 0.24 * math.sin(b)), (0.12,) * 3, parent=r, sub=2, lump=0.02)
    if not lie:
        for x in (-0.22, 0.22):
            for y in (-0.12, 0.12):
                K.cyl(F, (x, y, 0.17), 0.04, 0.36, parent=r)
    h = K.empty((0.45, 0, z + 0.2), r, "sh")
    K.blob(F, (0.05, 0, 0), (0.17, 0.1, 0.12), rot=(0, 0.4, 0), parent=h)
    K.blob(W, (-0.03, 0, 0.11), (0.1, 0.1, 0.07), parent=h)
    for sy in (-1, 1):
        K.blob(F, (-0.02, sy * 0.13, 0.03), (0.035, 0.08, 0.03), parent=h)
        K.blob(K.gloss("#f2ead8", 0.2), (0.1, sy * 0.085, 0.04), (0.022, 0.018, 0.024), parent=h, lump=0)
    BICHOS.append((h, (0, 0, 0), []))
    return r, h


def camel(loc, rot_z=0, col="#b3824d", s=1.0):
    r = K.empty(loc, name="camel")
    r.rotation_euler = (0, 0, rot_z)
    r.scale = (s, s, s)
    M = K.clay(col, rough=0.65, thumb=1.4)
    K.blob(M, (0, 0, 1.2), (0.65, 0.28, 0.3), parent=r, sub=4)
    K.blob(M, (-0.05, 0, 1.5), (0.27, 0.2, 0.28), parent=r)
    K.box(K.clay("#9b2f2a", rough=0.7, wave=14), (-0.05, 0, 1.42), (0.62, 0.58, 0.22), parent=r, bevel=0.07)
    legs = []
    for x in (-0.42, 0.42):
        for y in (-0.14, 0.14):
            e = K.empty((x, y, 1.05), r, "leg")
            K.blob(M, (0, 0, -0.5), (0.07, 0.075, 0.54), parent=e)
            K.blob(M, (0.03, 0, -1.0), (0.11, 0.09, 0.05), parent=e)
            legs.append(e)
    K.tube(M, [(0.55, 0, 1.2), (0.85, 0, 1.15), (0.98, 0, 1.5), (1.0, 0, 1.9)], 0.11, parent=r)
    K.blob(M, (1.1, 0, 1.98), (0.23, 0.11, 0.12), rot=(0, 0.2, 0), parent=r)
    for sy in (-1, 1):
        K.blob(M, (0.95, sy * 0.09, 2.1), (0.03, 0.03, 0.06), parent=r)
        K.blob(K.gloss("#0a0806", 0.1), (1.12, sy * 0.1, 2.02), (0.025, 0.018, 0.028), parent=r, lump=0)
    return r, legs


# ---------- cenário ----------
def house(loc, w=1.6, d=1.4, h=1.8, col="#b8905f", lit=True, door=False, dome=False, seed=0):
    r = K.empty(loc, name="house")
    M = K.clay(col, rough=0.75, thumb=1.2, sss=0.05)
    K.box(M, (0, 0, h / 2), (w, d, h), parent=r, bevel=0.06)
    K.box(M, (0, 0, h + 0.05), (w + 0.1, d + 0.1, 0.14), parent=r, bevel=0.04)
    if dome:
        K.blob(M, (0, 0, h + 0.1), (w * 0.36, d * 0.36, w * 0.3), parent=r, sub=4)
    rr = R3(seed)
    if lit:
        x = rr.uniform(-0.25, 0.25) * w
        K.box(K.emit("#ff9a3c", 0.45, key="hw"), (x, d / 2 + 0.005, h * 0.66), (0.24, 0.02, 0.34), parent=r, bevel=0.0)
        K.box(K.clay("#4a2f1b"), (x, d / 2 + 0.015, h * 0.66), (0.025, 0.02, 0.34), parent=r, bevel=0.0)
    if door:
        K.box(K.wood("#5a3820", plank=False), (0, d / 2 + 0.02, 0.62), (0.7, 0.06, 1.24), parent=r, bevel=0.03)
    return r


def straw(cx, cy, z, n=50, rx=0.5, ry=0.25, seed=3, parent=None):
    r = R3(seed)
    M = K.clay("#d9b04f", rough=0.6, thumb=0.3)
    for _ in range(n):
        x, y, a = cx + r.uniform(-rx, rx), cy + r.uniform(-ry, ry), r.uniform(0, PI)
        l = r.uniform(0.1, 0.2)
        K.tube(M, [(x - l * math.cos(a), y - l * math.sin(a), z + r.uniform(0, 0.05)), (x, y, z + r.uniform(0.03, 0.09)),
                   (x + l * math.cos(a), y + l * math.sin(a), z + r.uniform(-0.05, 0.06))], 0.008, parent=parent, res=2)


def manger(loc, glow=30):
    """Manjedoura com o menino enfaixado; a luz da cena nasce daqui."""
    r = K.empty(loc, name="manger")
    W = K.wood("#6b4424", plank=False)
    for sx in (-1, 1):
        for a in (-0.5, 0.5):
            K.box(W, (sx * 0.42, 0, 0.27), (0.07, 0.06, 0.72), rot=(a, 0, 0), parent=r, bevel=0.015)
    for sy in (-1, 1):
        for k in range(2):
            K.box(W, (0, sy * (0.2 + k * 0.075), 0.42 + k * 0.13), (1.1, 0.05, 0.12), rot=(sy * -0.5, 0, 0), parent=r, bevel=0.015)
    K.box(W, (0, 0, 0.36), (1.0, 0.34, 0.05), parent=r, bevel=0.01)
    K.blob(K.clay("#c99d3f", rough=0.7), (0, 0, 0.46), (0.5, 0.23, 0.1), parent=r)
    straw(0, 0, 0.53, 60, 0.46, 0.22, parent=r)
    L = K.clay("#f2e8d3", rough=0.7, wave=18, thumb=0.9)
    b = K.empty((0, 0, 0.66), r, "baby")
    K.blob(L, (0.08, 0, 0), (0.27, 0.125, 0.11), parent=b, sub=4)
    for k in range(4):
        K.blob(L, (-0.08 + k * 0.1, 0, 0.005), (0.03, 0.132 - 0.008 * k, 0.118 - 0.006 * k), rot=(0, 0.35, 0), parent=b, lump=0.003)
    S_ = K.clay("#e0a985", rough=0.42, sss=0.35)
    hd = K.empty((-0.24, 0, 0.05), b, "bhd")
    K.blob(S_, (0, 0, 0), (0.105, 0.11, 0.115), parent=hd, sub=4, lump=0.004)
    K.blob(L, (-0.035, 0, 0.005), (0.105, 0.125, 0.125), parent=hd, sub=4, lump=0.004)
    # rosto virado para cima e para a câmera (+y): olhos fechados, nariz, boca
    f = K.empty((0.01, 0.06, 0.07), hd, "face")
    for sx in (-1, 1):
        K.tube(K.clay("#5a3322"), [(0.035 + sx * 0.03 - 0.018, 0.035, 0.03), (0.035 + sx * 0.03, 0.045, 0.026), (0.035 + sx * 0.03 + 0.018, 0.035, 0.03)], 0.004, parent=f, res=3)
    K.blob(S_, (0.04, 0.045, 0.01), (0.014, 0.018, 0.014), parent=f, lump=0)
    K.blob(K.clay("#a8584a"), (0.045, 0.045, -0.018), (0.016, 0.007, 0.006), parent=f, lump=0)
    K.light("POINT", (loc[0], loc[1] + 0.1, loc[2] + 1.05), glow, (1, 0.74, 0.4), size=0.12)
    return r, b


def lantern(loc, power=14, parent=None):
    r = K.empty(loc, parent=parent, name="lant")
    K.blob(K.emit("#ffb04a", 0.9, key="lt"), (0, 0, 0), (0.05, 0.05, 0.08), parent=r, lump=0)
    for z in (-0.1, 0.11):
        K.cyl(K.clay("#3a2a1c"), (0, 0, z), 0.085, 0.03, parent=r)
    for a in range(4):
        K.cyl(K.clay("#3a2a1c"), (0.07 * math.cos(a * PI / 2), 0.07 * math.sin(a * PI / 2), 0), 0.008, 0.2, parent=r)
    l = K.light("POINT", (0, 0.02, 0.0), power, (1, 0.66, 0.32), size=0.1)
    l.parent = r
    return r


def stable():
    """Abrigo de madeira visto de frente (tradição, não afirmado na narração)."""
    W = K.wood("#5a3a20", plank=False)
    for x in (-1.75, 1.75):
        for y in (-1.6, 0.2):
            K.cyl(W, (x, y, 1.35), 0.09, 2.7)
    for y in (-1.6, 0.2):
        for sx in (-1, 1):
            K.box(W, (sx * 0.95, y, 3.05), (2.3, 0.13, 0.13), rot=(0, sx * 0.42, 0), bevel=0.03)
        K.box(W, (0, y, 2.62), (3.7, 0.13, 0.13), bevel=0.03)
    T = K.clay("#8a6a34", rough=0.8, wave=24, thumb=1.6)
    for sx in (-1, 1):
        for k in range(5):
            K.box(T, (sx * (0.24 + 0.44 * k), -0.7, 3.52 - 0.197 * k), (0.52, 2.5, 0.1), rot=(0, sx * 0.42, 0), bevel=0.04)
    for k in range(9):
        K.box(K.wood("#4a2f1a" if k % 2 else "#54361e", plank=False), (-1.6 + k * 0.4, -1.72, 1.35), (0.37, 0.06, 2.7), bevel=0.02)
    straw(0, 0.2, 0.02, 90, 1.7, 1.0, seed=8)


# ---------- cenas ----------
def s01():
    """A estrada: Maria no burrinho, José a pé com a lanterna, lua enorme"""
    sky((0.02, 0.04, 0.13), 1.0)
    desert()
    stars(70)
    moon((1.9, -21, 10.2), 2.0)
    g = K.empty((0, 0, 0), name="grupo")
    b, legs, hd = beast((0, 0, 0), PI)
    b.parent = g
    m = mary((0.05, 0, 0.62), PI / 2, sit=True)
    m.root.parent = g
    K.blob(K.clay("#a8382f", rough=0.62, wave=14), (0, 0.2, 0.16), (0.2, 0.15, 0.19), parent=m.torso, sub=4)
    m.pose_arm("L", (0.75, 0, -0.25), (0.9, 0, 0))
    m.pose_arm("R", (0.75, 0, 0.25), (0.9, 0, 0))
    j = joseph((-1.55, 0.15, 0), PI / 2, staff=True)
    j.root.parent = g
    j.pose_arm("L", (0.85, 0, 0), (0.5, 0, 0))
    ln = lantern((-1.98, 0.5, 0.98), 26, parent=g)
    K.light("AREA", (3, -5, 7), 900, (0.45, 0.6, 1.0), size=4, target=(0, 0, 0.8))
    K.light("AREA", (-2, 5, 4), 130, (1, 0.75, 0.5), size=3, target=(-0.3, 0, 0.9))
    cam, tgt = cam9((0, 7.6, 1.1), (0, 0, 1.7), lens=42, fstop=3.2, focus=(0, 0.2, 1.1))
    foco = cam.data.dof.focus_object

    def up(i, n):
        t = i / n
        x = 0.7 / 24 * i - 0.7 / 48 * n                      # 0,7 m/s: a passada bate com o chão
        g.location = (-x, 0, 0)
        cx = -x * 0.86 - 0.15 - 0.25 * t
        cam.location = (cx + 0.7 - 0.9 * t, 8.2 - 1.0 * t, 1.0 + 0.15 * t)
        tgt.location = (cx - 0.3, 0, 2.0 - 0.3 * t)
        foco.location = (-x, 0.2, 1.1)
        walk(legs, i)
        f = i * PASSO
        z = -0.018 * (1 - math.cos(2 * f))            # corpo desce quando as pernas abrem: pata no chão
        b.location = (0, 0, z)
        b.rotation_euler = (0.012 * math.sin(f), 0.012 * math.sin(2 * f), PI)
        m.root.location = (0.05, 0, 0.62 + z)
        j.root.location = (-1.55, 0.15, 0.02 * (1 - math.cos(2 * f + 1)))
        j.root.rotation_euler = (0.03 * math.sin(2 * f), 0.05 * math.sin(f + 0.5), PI / 2)
        ln.location = (-1.98 + 0.04 * math.sin(2 * f), 0.5, 0.98 + 0.02 * math.sin(2 * f + 1))
        ln.rotation_euler = (0, 0.16 * math.sin(f), 0)
        idle(m, i, 2, base=(0.06, 0, -0.55))
        m.torso.rotation_euler[0] += 0.04 * math.sin(2 * f)
        idle(j, i, 5, base=(0.0, 0, -0.45))
        vida(i)
    return up


def s02():
    """O mapa de massinha: a rota se desenha de Nazaré a Belém"""
    K.box(K.wood("#3a2415"), (0, 0, -0.1), (8, 8, 0.1), bevel=0)
    K.box(K.clay("#d3b27a", rough=0.8, thumb=1.3, sss=0.05), (0, 0, 0), (2.5, 3.9, 0.08), bevel=0.05)
    K.blob(K.clay("#2f6f8f", rough=0.35, wave=10), (1.12, 0.1, 0.035), (0.42, 2.0, 0.05), sub=4, lump=0.03)   # Mediterrâneo
    K.blob(K.clay("#3a7f9d", rough=0.3), (-0.72, -1.25, 0.045), (0.14, 0.23, 0.03), sub=4)    # mar da Galileia
    K.blob(K.clay("#2f6f8f", rough=0.3), (-0.72, 1.25, 0.045), (0.15, 0.5, 0.03), sub=4)      # mar Morto
    K.tube(K.clay("#3a7f9d", rough=0.3), [(-0.72, -1.05, 0.05), (-0.66, -0.5, 0.05), (-0.78, 0.1, 0.05), (-0.72, 0.8, 0.05)], 0.022)
    r = R3(5)
    for _ in range(26):
        x, y = r.uniform(-0.55, 0.45), r.uniform(-1.5, 1.6)
        s = r.uniform(0.05, 0.12)
        if (y < -0.95 and x > -0.1) or (y > 0.75 and abs(x) < 0.45) or (abs(y) < 0.25 and x > -0.35):
            continue                                              # deixa os nomes limpos
        K.blob(K.clay("#b08a55" if r.random() > 0.4 else "#8f9a5a", rough=0.8), (x, y, 0.05), (s, s, s * 0.9), sub=3, lump=0.02)
    pts = [(-0.1, -1.35), (-0.3, -1.05), (-0.5, -0.65), (-0.58, -0.2), (-0.56, 0.25), (-0.45, 0.62), (-0.2, 0.85), (0.02, 1.08)]
    dots = []
    N = 26
    for k in range(N):
        u = k / (N - 1) * (len(pts) - 1)
        a = min(int(u), len(pts) - 2)
        f = u - a
        x, y = pts[a][0] + (pts[a + 1][0] - pts[a][0]) * f, pts[a][1] + (pts[a + 1][1] - pts[a][1]) * f
        dots.append(K.blob(K.clay("#b3261e", rough=0.4), (x, y, 0.1), (0.034, 0.034, 0.03), lump=0.002))
    ink = K.clay("#3a1a10", rough=0.6, thumb=0.2, sss=0)
    for (x, y), t, dx, dy in ((pts[0], "NAZARÉ", 0.27, 0.27), (pts[-1], "BELÉM", 0, 0.34)):
        house((x + 0.0, y, 0.05), 0.17, 0.15, 0.15, col="#efe0bd", lit=False, dome=True)
        K.text(t, ink, (x + dx, y + dy, 0.135), size=0.27, depth=0.012, rot=(0, 0, PI), font=K.FONT_BOLD)
    K.text("150 km", K.clay("#b3261e", rough=0.5, thumb=0.2, sss=0), (0.12, -0.05, 0.16), size=0.3, depth=0.015, rot=(0, 0, PI), font=K.FONT_BOLD)
    lantern((-1.5, -1.3, 0.12), 14)
    K.light("AREA", (1.5, 1.5, 3), 90, (1, 0.82, 0.6), size=2, target=(0, 0, 0))
    cam, tgt = cam9((0, 2.2, 4.4), (0, 0, 0), lens=42, fstop=14)
    mv = mover(cam, tgt, (0.35, 0.9, 3.7), (-0.1, 1.9, 4.5), (0.0, -0.75, 0), (-0.03, 0.05, 0))

    def up(i, n):
        t = i / n
        mv(t)
        for q, d in enumerate(dots):                      # cada bolinha cresce e assenta
            u = ss(t, 0.08 + 0.6 * q / N, 0.08 + 0.6 * q / N + 0.09)
            k = max(0.001, u + 0.45 * math.sin(PI * u))
            d.scale = (0.034 * k, 0.034 * k, 0.03 * k)
    return up


def s03():
    """O censo: funcionário romano, rolo e moedas"""
    S.room("#6b2a22", "#7a3329", "#4a3524", w=7, plank=False)
    for x in (-1.5, 1.5):
        K.cyl(K.clay("#d6c9ae", rough=0.5, wave=20), (x, -1.9, 1.7), 0.24, 3.4)
        K.box(K.clay("#d6c9ae"), (x, -1.9, 3.45), (0.7, 0.7, 0.2), bevel=0.04)
    K.box(K.clay("#8f1d1d", rough=0.7, wave=9), (0, -2.3, 2.7), (1.35, 0.06, 2.2), bevel=0.02)
    K.text("ROMA", K.clay("#e0b04a", rough=0.35, thumb=0.3), (0, -2.24, 2.95), size=0.42, depth=0.03, font=K.FONT_BOLD)
    S.desk((0, 0.1, 0), w=2.0, d=0.85, col="#4f301b")
    p = fig((0, -0.62, 0), 0, robe="#e6dcc4", cloth="#a3211f", skin=2, hair="#2a1a10", hs=1.15, veil=False)
    tira(p, (0.19, -0.03, 0.0), (0, -0.1, -0.04))
    for k in range(-4, 5):
        a = k * 0.33
        for sg in (0.0, 0.05):
            K.blob(K.clay("#c9a13b", rough=0.35), (0.235 * math.sin(a), -0.02 + 0.2 * math.cos(a), 0.31 + sg), (0.05, 0.02, 0.024), rot=(0, 0.6, -a), parent=p.head, lump=0)
    p.pose_arm("R", (0.6, 0, -0.3), (0.8, 0, 0))
    p.pose_arm("L", (0.6, 0, 0.3), (0.8, 0, 0))
    K.box(K.clay("#ead9b0", rough=0.8, thumb=0.4), (0, 0.22, 0.785), (0.8, 0.5, 0.012), bevel=0.004)
    for sx in (-1, 1):
        K.cyl(K.clay("#6b4424"), (sx * 0.42, 0.22, 0.81), 0.04, 0.56, rot=(PI / 2, 0, 0))
    rows = []
    for k in range(6):
        rows.append(K.box(K.clay("#3a2015", thumb=0), (0.02 * (k % 2), 0.05 + k * 0.065, 0.794), (0.56 - 0.07 * (k % 3), 0.018, 0.004), bevel=0))
    G = K.gloss("#d9a52e", 0.25)
    for k in range(16):
        rr = R3(k)
        K.cyl(G, (-0.72 + rr.uniform(-0.1, 0.1), 0.2 + rr.uniform(-0.1, 0.1), 0.79 + 0.022 * (k // 4)), 0.055, 0.018)
    pen = K.cyl(K.clay("#efe6d0"), (0.16, 0.3, 0.92), 0.012, 0.3, rot=(0.6, 0.3, 0))
    K.blob(K.clay("#a8683c"), (0.72, 0.0, 0.815), (0.13, 0.09, 0.045))     # lamparina de óleo
    flame((0.61, 0.03, 0.88), 0.1)
    K.light("POINT", (0.6, 0.1, 0.98), 12, (1, 0.66, 0.32), size=0.06)
    K.light("AREA", (-2, 3, 3.5), 110, (1, 0.8, 0.58), size=2, target=(0, 0, 1.2))
    K.light("SPOT", (0, 1.5, 4.5), 160, (1, 0.75, 0.5), size=0.4, target=(0, -2.2, 2.6), spot=45)
    cam, tgt = cam9((0.6, 3.9, 1.9), (0, -0.4, 1.4), lens=42, fstop=2.6, focus=(0, -0.4, 1.4))
    mv = mover(cam, tgt, (0.8, 4.3, 2.0), (0.35, 3.5, 1.85), (0, -0.4, 1.6), (0, -0.4, 1.45))

    def up(i, n):
        t = i / n
        mv(t)
        idle(p, i, 4, base=(-0.12 - 0.2 * ss(t, 0.3, 0.7), 0, 0.1))
        f = t * 6.0
        for q, o in enumerate(rows):
            u = max(0.001, min(1, f - q))
            w = 0.56 - 0.07 * (q % 3)
            o.scale[0] = u
            o.location[0] = 0.02 * (q % 2) + w / 2 * (1 - u)
        q, u = min(5, int(f)), min(1, f - min(5, int(f)))
        w = 0.56 - 0.07 * (q % 3)
        pen.location = (w / 2 - w * u, 0.09 + 0.065 * f, 0.92 + 0.02 * math.sin(i * 0.9))
        p.pose_arm("R", (0.75 + 0.12 * math.sin(i * 0.35), 0, -0.3 - 0.2 * math.sin(f * 2 * PI)), (0.8, 0, 0))
    return up


def s04a():
    """Belém à noite: José bate, a porta não abre"""
    sky((0.015, 0.03, 0.1))
    stars(50, y=-16, x=8, z0=3, z1=15)
    K.box(K.clay("#7d6040", rough=0.8), (0, 0, -0.05), (20, 24, 0.1), bevel=0)
    r = R3(2)
    for _ in range(46):
        s = r.uniform(0.1, 0.2)
        K.blob(K.clay("#6a5138", rough=0.8), (r.uniform(-2.5, 2.5), r.uniform(-0.6, 3), 0), (s, s, 0.045), sub=2)
    house((0, -1.7, 0), 3.4, 1.6, 2.75, col="#c19a68", lit=False)
    K.box(K.wood("#5a3820", plank=False), (-0.12, -0.88, 0.85), (0.92, 0.07, 1.7), bevel=0.03)
    for z in (0.4, 1.3):
        K.box(K.clay("#2a1c12"), (-0.12, -0.83, z), (0.92, 0.03, 0.07), bevel=0.01)
    K.blob(K.clay("#b8862f", rough=0.35), (0.2, -0.82, 0.85), (0.04, 0.04, 0.04))
    K.box(K.clay("#2a1c12"), (-0.12, -0.9, 2.15), (0.46, 0.03, 0.4), bevel=0.01)
    lit = K.box(K.emit("#ff9a3c", 0.5, key="jan"), (-0.12, -0.89, 2.15), (0.42, 0.03, 0.36), bevel=0)
    K.box(K.clay("#4a2f1b"), (-0.12, -0.87, 2.15), (0.03, 0.03, 0.36), bevel=0)
    wl = K.light("POINT", (-0.12, -0.6, 2.15), 16, (1, 0.65, 0.3), size=0.2)
    house((2.75, -2.6, 0), 1.7, 1.6, 3.3, col="#a67e50", seed=3)
    house((-2.8, -2.6, 0), 1.8, 1.6, 2.9, col="#ab8455", seed=5, dome=True)
    house((0.9, -4.4, 0), 2.0, 1.6, 4.1, col="#967045", seed=8, dome=True)
    j = joseph((0.72, -0.38, 0), PI / 2 + 0.45)
    m = mary((-0.9, 0.05, 0), -0.75)
    K.blob(K.clay("#a8382f", rough=0.62, wave=14), (0, 0.17, 0.12), (0.2, 0.17, 0.2), parent=m.torso, sub=4)
    m.pose_arm("R", (0.6, 0, 0.5), (1.1, 0, 0))
    lantern((0.35, 0.25, 0.14), 24)
    K.light("AREA", (3, 3, 6), 260, (0.45, 0.6, 1.0), size=3, target=(0, -0.5, 1))
    K.light("AREA", (-2.5, 4, 3), 45, (1, 0.75, 0.5), size=2, target=(-0.4, 0, 1))
    cam, tgt = cam9((1.2, 4.2, 1.5), (-0.2, -0.8, 1.5), lens=40, fstop=2.8, focus=(0, -0.1, 1.3))
    mv = mover(cam, tgt, (0.7, 5.6, 1.35), (0.3, 6.3, 1.5), (-0.1, -0.8, 1.5), (-0.1, -0.8, 1.75))

    def up(i, n):
        t = i / n
        mv(t)
        k = math.sin(i * 0.62) * (1 - ss(t, 0.42, 0.52))
        fim = ss(t, 0.5, 0.75)
        idle(j, i, 3, base=(0.05 - 0.4 * fim, 0, -0.7 * fim))
        j.pose_arm("R", (1.5 - 0.95 * fim, 0, 0.1), (0.6 + 0.4 * k, 0, 0))
        idle(m, i, 6, base=(-0.12 * fim, 0, 0.3 * fim))
        e = 1 - ss(t, 0.46, 0.56)                             # a janela apaga
        lit.location[1] = -0.89 if e > 0.02 else -1.2
        wl.data.energy = 16 * e
    return up


def nativity(glow=34):
    sky((0.015, 0.03, 0.1))
    K.box(K.clay("#7a5a38", rough=0.85), (0, 0, -0.05), (24, 24, 0.1), bevel=0)
    stable()
    mg, b = manger((0, 0.05, 0), glow)
    m = mary((0.78, -0.35, -0.16), 0.62)
    j = joseph((-0.82, -0.42, 0), -0.6)
    m.pose_arm("L", (0.8, 0, -0.25), (0.7, 0, 0))
    m.pose_arm("R", (0.7, 0, 0.35), (0.9, 0, 0))
    j.pose_arm("R", (0.45, 0, 0.35), (1.3, 0, 0))
    j.pose_arm("L", (0.45, 0, -0.35), (1.3, 0, 0))
    return mg, b, m, j


def s04b():
    """O menino na manjedoura, luz de Honthorst"""
    mg, b, m, j = nativity(26)
    beast((0.3, -1.3, 0), PI / 2 + 0.12, col="#7a4a2c", s=0.95, horns=True, down=0.25)
    beast((-0.33, -1.35, 0), PI / 2 - 0.12, col="#7d7268", s=0.9, down=0.25)
    K.light("AREA", (0, 4, 4), 30, (0.6, 0.7, 1), size=3, target=(0, 0, 0.8))
    cam, tgt = cam9((0.2, 2.9, 1.7), (0, 0, 0.95), lens=44, fstop=2.6, focus=(0, 0.1, 0.8))
    mv = mover(cam, tgt, (0.35, 4.3, 1.85), (-0.12, 3.1, 1.7), (0, -0.1, 1.25), (-0.02, 0, 1.08))

    def up(i, n):
        mv(i / n)
        idle(m, i, 2, base=(-0.42, 0, 0.15))
        idle(j, i, 5, base=(-0.38, 0, -0.1))
        b.rotation_euler = (0.07 * math.sin(i * 0.11), 0.03 * math.sin(i * 0.08), 0.05 * math.sin(i * 0.09))
        vida(i)
    return up


def s05():
    """Pastores à noite: a luz no céu acorda o acampamento"""
    sky((0.015, 0.03, 0.1))
    desert("#6d7046")
    stars(80, seed=6)
    fl = flame((0, 0.5, 0.2), 0.42)
    for a in range(5):
        K.cyl(K.clay("#4a2f1b"), (0.12 * math.cos(a * 1.25), 0.5 + 0.12 * math.sin(a * 1.25), 0.06), 0.035, 0.42, rot=(PI / 2, 0, a * 1.25))
    fire = K.light("POINT", (0, 0.6, 0.45), 40, (1, 0.5, 0.2), size=0.15)
    ps = [fig((-0.85, -0.25, 0), -0.45, robe="#7c6a48", cloth="#8b4a2b", skin=1, beard="#5a4632", staff=True),
          fig((0.95, -0.1, -0.22), 0.5, robe="#8c7a55", cloth="#4f6b4a", skin=3, sit=True),
          fig((0.1, -1.1, 0), 0.05, robe="#6d5a40", cloth="#a88a5a", skin=0, beard="#cfc6b4", h=0.95)]
    for k, (x, y, rz) in enumerate(((-1.6, 0.6, 0.6), (1.75, 0.75, 2.4), (-1.4, -1.6, 0.2), (1.5, -1.9, 2.9), (0.8, 1.35, 2.7), (-0.75, 1.3, 0.3))):
        sheep((x, y, 0), rz, 0.62, seed=k, lie=k > 3)
    st = big_star((0, -15, 9.5), 1.5)
    sl = K.light("AREA", (0, -4, 8), 0, (1, 0.9, 0.65), size=3, target=(0, 0, 0.6))
    K.light("AREA", (0, 6, 5), 60, (0.5, 0.65, 1), size=4, target=(0, 0, 0.8))
    cam, tgt = cam9((0, 5.6, 1.4), (0, 0, 1.3), lens=38, fstop=3.2, focus=(0, -0.2, 1.1))
    mv = mover(cam, tgt, (0.3, 5.0, 1.25), (0, 6.0, 1.0), (0, 0, 1.05), (0, 0, 2.15))

    def up(i, n):
        t = i / n
        mv(t)
        k = ss(t, 0.36, 0.62)
        st.scale = (max(0.001, k * (1 + 0.06 * math.sin(i * 0.35))),) * 3
        sl.data.energy = 900 * k
        fire.data.energy = 40 + 7 * math.sin(i * 0.55) + 4 * math.sin(i * 0.93)
        fl.scale = (1 - 0.06 * math.sin(i * 0.7), 1, 1 + 0.16 * math.sin(i * 0.7))
        fl.rotation_euler = (0, 0.1 * math.sin(i * 0.43), 0)
        vida(i)
        for q, p in enumerate(ps):
            up_ = 0.45 * k
            idle(p, i, q + 2, base=(-0.3 * (1 - k) + up_, 0, 0))
            p.torso.rotation_euler[0] -= 0.1 * k
        ps[1].pose_arm("R", (0.4 + 1.9 * k, 0, 0), (0.6, 0, 0))
    return up


def s06a():
    """A caravana dos magos em contraluz, a estrela na frente"""
    sky((0.03, 0.035, 0.13))
    desert("#a8783f")
    stars(80, seed=9)
    big_star((3.0, -17, 10.6), 1.7)
    g = K.empty((0, 0, 0), name="car")
    rows = []
    for k, (rb, cl, tb, bd, sk) in enumerate((("#5a2a6e", "#d0a03a", "#efe2c0", "#e2dccd", 2), ("#1f6a5e", "#b3402c", "#c9a13b", "#2a1a10", 3), ("#8f2f2a", "#33538f", "#5a2a6e", "#6a3a1e", 1))):
        x, y = -1.35 + k * 1.75, -0.2 - k * 1.5
        c, legs = camel((x, y, 0), 0)
        c.parent = g
        p = fig((x - 0.05, y, 1.12), -PI / 2, robe=rb, cloth=cl, skin=sk, beard=bd, sit=True, turban=tb)
        p.root.parent = g
        p.pose_arm("R", (0.8, 0, 0), (0.7, 0, 0))
        p.pose_arm("L", (0.8, 0, 0), (0.7, 0, 0))
        rows.append((c, legs, p, x, y))
    K.light("AREA", (5, -7, 8), 1500, (1, 0.85, 0.55), size=3, target=(0, -1, 1.5))
    K.light("AREA", (-3, 6, 4), 260, (0.75, 0.75, 1), size=3, target=(0, -0.5, 1.6))
    cam, tgt = cam9((-1.2, 8.2, 1.3), (0.6, -1, 2.4), lens=38, fstop=3.5, focus=(0, -0.5, 1.8))

    def up(i, n):
        t = i / n
        x = 0.65 / 24 * (i - n / 2)
        g.location = (0.2 + x, 0, 0)
        cam.location = (-0.35 + 0.75 * x, 10.6 - 0.8 * t, 1.0 + 0.2 * t)
        tgt.location = (0.35 + 0.75 * x, -1, 2.7 + 0.2 * t)
        for q, (c, legs, p, x0, y) in enumerate(rows):
            f = i * PASSO_CAMELO + q * 1.3
            walk(legs, i + q * 1.3 / PASSO_CAMELO, 0.24, PASSO_CAMELO)
            z = -0.015 * (1 - math.cos(2 * f))
            c.location = (x0, y, z)
            c.rotation_euler = (0.02 * math.sin(f), 0.025 * math.sin(2 * f + 0.6), 0)
            p.root.location = (x0 - 0.05, y, 1.12 + z)
            idle(p, i, q, base=(0.15, 0, 0.45))
            p.torso.rotation_euler[0] += 0.07 * math.sin(2 * f + 0.4)
    return up


def s06b():
    """Ouro, incenso e mirra: três presentes na palha"""
    K.box(K.clay("#5a3f28", rough=0.85), (0, 0, -0.05), (10, 10, 0.1), bevel=0)
    K.box(K.wood("#4a2f1a"), (0, -1.9, 1.5), (6, 0.1, 3.4), bevel=0)
    straw(0, 0.1, 0.02, 130, 1.1, 0.7, seed=12)
    G = K.gloss("#d9a52e", 0.25)
    K.box(K.clay("#7a1f22", rough=0.5), (0.62, -0.15, 0.2), (0.52, 0.36, 0.34), bevel=0.03)
    K.box(K.clay("#7a1f22", rough=0.5), (0.62, -0.35, 0.5), (0.52, 0.06, 0.34), rot=(0.35, 0, 0), bevel=0.03)
    for sx in (-0.2, 0.2):
        K.box(G, (0.62 + sx, -0.15, 0.2), (0.05, 0.38, 0.36), bevel=0.01)
    r = R3(3)
    for _ in range(26):
        K.cyl(G, (0.62 + r.uniform(-0.2, 0.2), -0.13 + r.uniform(-0.12, 0.14), 0.39 + r.uniform(0, 0.06)), 0.055, 0.016, rot=(r.uniform(-0.6, 0.6), r.uniform(-0.6, 0.6), 0))
    K.blob(G, (0, -0.1, 0.3), (0.2, 0.2, 0.17), lump=0.004)
    K.cyl(G, (0, -0.1, 0.08), 0.13, 0.12)
    K.blob(K.emit("#ff5a1a", 0.5, key="br"), (0, -0.1, 0.45), (0.12, 0.12, 0.03))
    smoke = [K.tube(K.clay("#cfc8bd", rough=0.95, thumb=0.6, sss=0.6), [(0, -0.1, 0.45 + 0.14 * q) for q in range(9)], 0.034) for _ in range(2)]
    J = K.clay("#3f7f78", rough=0.3, wave=22)
    K.blob(J, (-0.62, -0.05, 0.24), (0.2, 0.2, 0.25), sub=4)
    K.cyl(J, (-0.62, -0.05, 0.5), 0.075, 0.16)
    K.blob(K.clay("#c9a13b", rough=0.4), (-0.62, -0.05, 0.62), (0.09, 0.09, 0.07))
    K.tube(J, [(-0.8, -0.05, 0.34), (-0.92, -0.05, 0.46), (-0.72, -0.05, 0.54)], 0.025)
    K.tube(J, [(-0.44, -0.05, 0.34), (-0.32, -0.05, 0.46), (-0.52, -0.05, 0.54)], 0.025)
    ink = K.emit("#ffc25c", 0.35, key="lbl")
    for x, t in ((0.62, "OURO"), (0, "INCENSO"), (-0.62, "MIRRA")):
        K.text(t, ink, (x, 1.05, 0.075), size=0.17, depth=0.008, rot=(PI / 2 - 0.5, 0, PI), font=K.FONT_BOLD)
    K.light("POINT", (0.2, 1.0, 1.5), 40, (1, 0.74, 0.42), size=0.2)
    K.light("AREA", (-2, 1, 2.5), 40, (0.6, 0.7, 1), size=1.5, target=(0, 0, 0.3))
    cam, tgt = cam9((0, 3.0, 1.3), (0, -0.1, 0.45), lens=48, fstop=2.8, focus=(0, 0.1, 0.3))
    mv = mover(cam, tgt, (0.6, 5.4, 1.5), (-0.3, 5.0, 1.6), (0.04, -0.1, 0.34), (0, -0.1, 0.3))

    def up(i, n):
        mv(i / n)
        for k, o in enumerate(smoke):
            for q, p in enumerate(o.data.splines[0].bezier_points):
                u = q / 8
                a = u * 5.5 - i * 0.16 + k * 2.4
                p.co = (0.04 * k * (1 - u) + (0.03 + 0.12 * u) * math.sin(a), -0.1 + 0.04 * math.cos(a), 0.44 + 1.0 * u)
                p.radius = 1.5 * (1 - u) ** 0.8 + 0.02
    return up


def s07():
    """Três magos... a câmera recua e a fila não acaba"""
    sky((0.02, 0.025, 0.09))
    desert("#9a6f42")
    stars(60, seed=12)
    cfg = [("#5a2a6e", "#d0a03a", "#efe2c0", "#e2dccd", 2), ("#1f6a5e", "#b3402c", "#c9a13b", "#2a1a10", 3), ("#8f2f2a", "#33538f", "#5a2a6e", "#6a3a1e", 1),
           ("#33538f", "#8a3b32", "#d8cba8", "#1c120c", 0), ("#7a5a20", "#4a6b3a", "#a8382f", "#8a8276", 3), ("#3a5a3a", "#c9a13b", "#2c4f92", "#3a2415", 2),
           ("#a0522d", "#5a2a6e", "#efe2c0", "#cfc6b4", 1), ("#4a3a6a", "#1f6a5e", "#c9a13b", "#2a1a10", 0), ("#8a3b32", "#d0a03a", "#1f6a5e", "#5a4632", 2)]
    pos = [(0.68, 0), (0, 0.18), (-0.68, 0), (1.35, -0.95), (0.45, -1.05), (-0.45, -1.05), (-1.35, -0.95), (0.95, -2.0), (-0.95, -2.0)]
    ps = []
    for k, (c, (x, y)) in enumerate(zip(cfg, pos)):
        p = fig((x, y, 0), 0.0, robe=c[0], cloth=c[1], turban=c[2], beard=c[3], skin=c[4], h=1.0 + 0.05 * (k % 3) + (0.1 if y < -0.5 else 0) + (0.12 if y < -1.5 else 0))
        p.pose_arm("R", (0.6, 0, 0.45), (1.2, 0, 0))
        p.pose_arm("L", (0.6, 0, -0.45), (1.2, 0, 0))
        ps.append(p)
        gm = [K.gloss("#d9a52e", 0.25), K.clay("#3f7f78", rough=0.3), K.clay("#7a1f22")][k % 3]
        K.box(gm, (0, 0.42, 0.2), (0.2, 0.16, 0.14), parent=p.torso, bevel=0.03)
    K.light("AREA", (0, 5, 4), 230, (1, 0.8, 0.55), size=3, target=(0, 0, 1.1))
    K.light("AREA", (2, -6, 7), 900, (0.6, 0.7, 1), size=3, target=(0, -1, 1.2))
    cam, tgt = cam9((0, 4.4, 1.5), (0, 0, 1.3), lens=44, fstop=3.5, focus=(0, 0, 1.4))
    back = [p for p in ps[3:]]

    def up(i, n):
        t = i / n
        k = ss(t, 0.02, 0.8)
        cam.location = (0, 3.6 + 2.7 * k, 1.45 + 0.55 * k)
        tgt.location = (0, -0.3 * k, 1.32 + 0.2 * k)
        for q, p in enumerate(back):
            on = ss(t, 0.1 + q * 0.045, 0.42 + q * 0.045)
            px, py = pos[q + 3]
            p.root.location = (px + (1 if px > 0 else -1) * 4.2 * (1 - on), py, 0.025 * (1 - math.cos(i * 0.5 + q)) * (1 - on))
            p.root.rotation_euler = (0, 0.06 * math.sin(i * 0.25 + q) * (1 - on), (1 if px > 0 else -1) * 1.0 * (1 - on))
        for q, p in enumerate(ps):
            idle(p, i, q, base=(0, 0, 0.35 * math.sin(q * 2.1) * k))
    return up


def s08():
    """O calendário romano: 25 de dezembro aparece talhado na placa"""
    S.room("#3b2a22", "#463229", "#3a2c20", w=7, plank=False)
    K.box(K.clay("#d9cdb4", rough=0.6, thumb=1.5), (0, -0.9, 1.75), (1.75, 0.22, 2.5), bevel=0.06)
    K.box(K.clay("#c6b898", rough=0.6), (0, -0.9, 3.1), (2.0, 0.34, 0.24), bevel=0.05)
    K.box(K.clay("#c6b898", rough=0.6), (0, -0.9, 0.4), (2.0, 0.4, 0.3), bevel=0.05)
    ink = K.clay("#7a1f16", rough=0.6, thumb=0.2, sss=0)
    K.text("ROMA", ink, (0, -0.775, 2.55), size=0.34, depth=0.03, font=K.FONT_BOLD)
    K.text("SÉCULO IV", ink, (0, -0.775, 2.2), size=0.24, depth=0.03, font=K.FONT_BOLD)
    a = K.text("25", K.clay("#b3261e", rough=0.45, thumb=0.2, sss=0), (0, -0.765, 1.42), size=0.95, depth=0.05, font=K.FONT_BOLD)
    b = K.text("DEZEMBRO", K.clay("#b3261e", rough=0.45, thumb=0.2, sss=0), (0, -0.765, 0.95), size=0.27, depth=0.04, font=K.FONT_BOLD)
    p = fig((-1.0, -0.2, 0), PI + 1.75, robe="#e6dcc4", cloth="#5a4a7a", skin=1, hs=1.1)
    hm = K.box(K.clay("#5b3a20"), (0, 0.02, -0.42), (0.05, 0.05, 0.3), rot=(1.3, 0, 0), parent=p.arm["R"][1], bevel=0.01)
    K.box(K.clay("#6c6f78", rough=0.35), (0, 0.17, -0.38), (0.1, 0.1, 0.18), parent=p.arm["R"][1], bevel=0.02)
    for x in (-1.75, 1.75):
        K.cyl(K.clay("#3a2a1c"), (abs(x), -1.3, 1.9), 0.04, 0.6)
        flame((x, -1.3, 2.28), 0.25) if x > 0 else None
    tl = [K.light("POINT", (x, -0.9, 2.45), 32, (1, 0.6, 0.28), size=0.15) for x in (-1.75, 1.75)]
    K.light("AREA", (1.5, 4, 3), 100, (1, 0.82, 0.62), size=2, target=(0, -0.8, 1.6))
    cam, tgt = cam9((0.4, 4.6, 1.7), (0, -0.8, 1.7), lens=44, fstop=3.0, focus=(0, -0.75, 1.6))
    mv = mover(cam, tgt, (1.9, 5.3, 1.6), (1.5, 4.9, 1.7), (-0.2, -0.7, 1.72), (-0.17, -0.7, 1.7))

    def up(i, n):
        t = i / n
        mv(t)
        k = math.sin(i * 0.5)
        p.pose_arm("R", (1.55, 0, 0.0), (0.6 + 0.35 * k, 0, 0))
        idle(p, i, 3, base=(0.1, 0, 0))
        p.pose_arm("R", (1.55 + 0.08 * k, 0, 0.0), (0.6 + 0.35 * k, 0, 0))
        for o, t0 in ((a, 0.06), (b, 0.18)):                   # as letras brotam da pedra
            u = ss(t, t0, t0 + 0.16)
            o.scale = (0.7 + 0.3 * u, 0.7 + 0.3 * u, 1)
            o.location[1] = -0.93 + 0.165 * u
        for q, l in enumerate(tl):
            l.data.energy = 32 + 5 * math.sin(i * 0.5 + q * 2)
    return up


def s09():
    """Um mar de velas: gente de hoje, até o horizonte"""
    sky((0.02, 0.03, 0.1))
    K.box(K.clay("#23283a", rough=0.8), (0, -14, -0.05), (50, 50, 0.1), bevel=0)
    stars(60, y=-40, seed=15, x=16, z0=8, z1=34)
    r = R3(8)
    cols = ["#8a3b32", "#33538f", "#3a6b4a", "#c08a35", "#6a4a7a", "#b5654a", "#2f6f78"]
    fr = []
    for k, (x, y) in enumerate(((-0.75, 0.3), (0.1, 0.0), (0.85, 0.35), (-1.3, -0.9), (-0.4, -1.0), (0.5, -1.05), (1.4, -0.95))):
        p = K.Puppet((x, y, 0), 0.0, skin=SKIN[(k * 3 + 1) % 4], suit=cols[k], shirt="#e8e2d2", tie=cols[(k + 3) % 7],
                     hair=["#1a120c", "#5a3a22", "#2b1c12", "#8a8276"][k % 4], female=k % 2 == 0, head_scale=1.15, height=0.92 + 0.06 * (k % 3), glasses=k == 5)
        p.pose_arm("R", (0.7, 0, 0.35), (1.35, 0, 0))
        p.pose_arm("L", (0.7, 0, -0.35), (1.35, 0, 0))
        K.cyl(K.clay("#d8c7a0"), (0, 0.42, 0.3), 0.03, 0.18, parent=p.torso)
        K.blob(K.emit("#ffab3d", 0.9, key="vl"), (0, 0.42, 0.44), (0.034, 0.034, 0.07), parent=p.torso, lump=0)
        if k < 5:
            l = K.light("POINT", (0, 0.5, 0.5), 5, (1, 0.65, 0.3), size=0.05)
            l.parent = p.torso
        fr.append(p)
    # multidão ao fundo: corpo, cabeça e chama, malhas compartilhadas
    body = [K.blob(K.clay(c, rough=0.6), (0, 0, -9), (0.24, 0.17, 0.62), sub=2) for c in cols]
    head = [K.blob(K.clay(c, rough=0.5), (0, 0, -9), (0.17, 0.17, 0.2), sub=2) for c in SKIN]
    hair = [K.blob(K.clay(c, rough=0.6), (0, 0, -9), (0.185, 0.18, 0.15), sub=2) for c in ("#1a120c", "#3a2415", "#2b1c12", "#6a4a2a", "#8a8276")]
    fl = K.blob(K.emit("#ffab3d", 2.2, key="vl2"), (0, 0, -9), (0.05, 0.05, 0.1), sub=1, lump=0)

    def inst(o, loc):
        c = bpy.data.objects.new("i", o.data)
        c.scale = o.scale
        c.rotation_euler = o.rotation_euler
        c.location = loc
        bpy.context.scene.collection.objects.link(c)
    y = -2.0
    while y > -34:
        w = 1.6 + abs(y) * 0.62
        x = -w
        while x < w:
            xx, yy = x + r.uniform(-0.15, 0.15), y + r.uniform(-0.2, 0.2)
            z = 0.03 * max(0, -yy - 2)
            inst(r.choice(body), (xx, yy, z + 0.6))
            inst(r.choice(head), (xx, yy, z + 1.38))
            inst(r.choice(hair), (xx, yy - 0.05, z + 1.47))
            inst(fl, (xx + 0.08, yy + 0.3, z + 1.05))
            x += 0.72
        y -= 0.95
    K.light("AREA", (0, 5, 4), 70, (1, 0.72, 0.42), size=3, target=(0, 0, 1))
    K.light("AREA", (0, -14, 12), 2600, (1, 0.62, 0.3), size=16, target=(0, -14, 0))
    cam, tgt = cam9((0, 5, 1.6), (0, -2, 1.3), lens=38, fstop=4, focus=(0, 0, 1.3))
    mv = mover(cam, tgt, (0, 4.2, 1.5), (0, 6.0, 4.3), (0, -2, 1.45), (0, -7, 1.1))

    def up(i, n):
        mv(i / n)
        for q, p in enumerate(fr):
            idle(p, i, q + 1, base=(0.12, 0, 0))
    return up


def s10():
    """O quadro completo: a câmera recua do berço até a estrela"""
    mg, b, m, j = nativity(40)
    stars(70, y=-20, seed=21)
    big_star((0, -9, 7.4), 1.25)
    beast((0.3, -1.3, 0), PI / 2 + 0.12, col="#7a4a2c", s=0.95, horns=True, down=0.25)
    beast((-0.33, -1.35, 0), PI / 2 - 0.12, col="#7d7268", s=0.9, down=0.25)
    p1 = fig((-1.42, 0.75, -0.1), -1.75, robe="#7c6a48", cloth="#8b4a2b", skin=1, beard="#5a4632", h=0.95)
    p2 = fig((1.42, 0.7, -0.1), 1.75, robe="#5a2a6e", cloth="#d0a03a", skin=3, beard="#e2dccd", turban="#efe2c0", h=0.95)
    for p in (p1, p2):
        p.pose_arm("R", (0.6, 0, 0.4), (1.2, 0, 0))
        p.pose_arm("L", (0.6, 0, -0.4), (1.2, 0, 0))
    sheep((-0.95, 1.45, 0), 0.9, 0.55, seed=3, lie=True)
    sheep((1.05, 1.55, 0), 2.2, 0.5, seed=5, lie=True)
    K.light("AREA", (0, -6, 9), 700, (1, 0.88, 0.6), size=3, target=(0, 0, 2.5))
    K.light("AREA", (0, 7, 5), 130, (0.55, 0.68, 1), size=4, target=(0, 0, 1.5))
    cam, tgt = cam9((0, 4, 1.6), (0, 0, 1), lens=40, fstop=3.5, focus=(0, 0.1, 0.9))

    def up(i, n):
        t = i / n
        k = ease(0, 1, min(1, t * 1.15))
        cam.location = (0.15 - 0.15 * k, 3.2 + 7.0 * k, 1.55 + 0.35 * k)
        tgt.location = (0, 0, 0.95 + 1.65 * k)
        idle(m, i, 2, base=(-0.42, 0, 0.15))
        idle(j, i, 5, base=(-0.38, 0, -0.1))
        idle(p1, i, 7, base=(-0.25, 0, 0))
        idle(p2, i, 9, base=(-0.25, 0, 0))
        b.rotation_euler = (0.07 * math.sin(i * 0.11), 0.03 * math.sin(i * 0.08), 0.05 * math.sin(i * 0.09))
        vida(i)
    return up


def leve(f):
    """Render sem placa de vídeo: menos rebatidas de luz e sem luz interna na massa, que mal se nota e custa 1/3 do tempo."""
    def g():
        up = f()
        c = bpy.context.scene.cycles
        c.max_bounces, c.diffuse_bounces, c.glossy_bounces, c.transmission_bounces = 3, 2, 1, 0
        c.denoising_quality, c.denoising_prefilter = "BALANCED", "FAST"
        for m in bpy.data.materials:
            b = m.node_tree and m.node_tree.nodes.get("Principled BSDF")
            if b:
                b.inputs["Subsurface Weight"].default_value = 0
        return up
    g.__doc__ = f.__doc__
    return g


SHOTS = {f.__name__: leve(f) for f in (s01, s02, s03, s04a, s04b, s05, s06a, s06b, s07, s08, s09, s10)}
