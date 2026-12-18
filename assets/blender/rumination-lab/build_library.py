import argparse, hashlib, json, math, os, sys
import bpy
import numpy as np

def parse_args():
    argv = sys.argv[sys.argv.index("--") + 1:] if "--" in sys.argv else []
    p = argparse.ArgumentParser()
    p.add_argument("--only", default="")
    p.add_argument("--force", action="store_true")
    p.add_argument("--out", default="source/capsules/four-head-looper/ui/assets")
    return p.parse_args(argv)

def configure_cycles(scene, cfg):
    scene.render.engine = "CYCLES"
    scene.cycles.samples = int(cfg["render"]["samples"])
    scene.cycles.use_denoising = bool(cfg["render"]["denoise"])
    scene.render.film_transparent = bool(cfg["render"]["film_transparent"])
    scene.render.image_settings.file_format = "PNG"
    scene.render.image_settings.color_mode = "RGBA"
    try:
        scene.view_settings.view_transform = cfg["render"]["view_transform"]
    except TypeError:
        pass
    try:
        scene.view_settings.look = "None"
    except TypeError:
        pass

def setup_world_dome(scene):
    world = scene.world or bpy.data.worlds.new("RuminationWorld")
    scene.world = world
    if world.node_tree is None:
        world.use_nodes = True
    nt = world.node_tree
    nt.nodes.clear()

    out = nt.nodes.new("ShaderNodeOutputWorld")
    bg = nt.nodes.new("ShaderNodeBackground")
    bg.inputs["Strength"].default_value = 0.85

    tex = nt.nodes.new("ShaderNodeTexCoord")
    sep = nt.nodes.new("ShaderNodeSeparateXYZ")
    ramp = nt.nodes.new("ShaderNodeMapRange")
    ramp.inputs["From Min"].default_value = -1.0
    ramp.inputs["From Max"].default_value = 1.0

    mix = nt.nodes.new("ShaderNodeMix")
    mix.data_type = "RGBA"
    mix.inputs["A"].default_value = (0.04, 0.05, 0.07, 1.0)
    mix.inputs["B"].default_value = (1.0, 0.84, 0.62, 1.0)

    nt.links.new(tex.outputs["Generated"], sep.inputs["Vector"])
    nt.links.new(sep.outputs["Z"], ramp.inputs["Value"])
    nt.links.new(ramp.outputs["Result"], mix.inputs["Factor"])
    nt.links.new(mix.outputs["Result"], bg.inputs["Color"])
    nt.links.new(bg.outputs["Background"], out.inputs["Surface"])

def clear_scene():
    bpy.ops.object.select_all(action="SELECT")
    bpy.ops.object.delete(use_global=False)

def add_bevel_weighted(obj, width=0.015, segments=3):
    bev = obj.modifiers.new("Bevel", "BEVEL")
    bev.width = width
    bev.segments = segments
    bev.limit_method = "ANGLE"
    bev.harden_normals = True
    wn = obj.modifiers.new("WeightedNormal", "WEIGHTED_NORMAL")
    wn.keep_sharp = True

def make_brass_mat(name, color):
    mat = bpy.data.materials.get(name) or bpy.data.materials.new(name)
    if mat.node_tree is None:
        mat.use_nodes = True
    nt = mat.node_tree
    nt.nodes.clear()
    out = nt.nodes.new("ShaderNodeOutputMaterial")
    bsdf = nt.nodes.new("ShaderNodeBsdfPrincipled")
    bsdf.inputs["Base Color"].default_value = color
    bsdf.inputs["Metallic"].default_value = 0.94
    bsdf.inputs["Anisotropic"].default_value = 0.65
    if "Coat Weight" in bsdf.inputs:
        bsdf.inputs["Coat Weight"].default_value = 0.35
    tex = nt.nodes.new("ShaderNodeTexCoord")
    mapping = nt.nodes.new("ShaderNodeMapping")
    mapping.inputs["Scale"].default_value = (24.0, 2.0, 1.0)
    noise = nt.nodes.new("ShaderNodeTexNoise")
    noise.inputs["Scale"].default_value = 18.0
    ramp = nt.nodes.new("ShaderNodeMapRange")
    ramp.inputs["To Min"].default_value = 0.18
    ramp.inputs["To Max"].default_value = 0.34
    bump = nt.nodes.new("ShaderNodeBump")
    bump.inputs["Strength"].default_value = 0.08
    nt.links.new(tex.outputs["Object"], mapping.inputs["Vector"])
    nt.links.new(mapping.outputs["Vector"], noise.inputs["Vector"])
    nt.links.new(noise.outputs["Fac"], ramp.inputs["Value"])
    nt.links.new(ramp.outputs["Result"], bsdf.inputs["Roughness"])
    nt.links.new(noise.outputs["Fac"], bump.inputs["Height"])
    nt.links.new(bump.outputs["Normal"], bsdf.inputs["Normal"])
    nt.links.new(bsdf.outputs["BSDF"], out.inputs["Surface"])
    return mat

def make_bakelite_mat(name, color):
    mat = bpy.data.materials.get(name) or bpy.data.materials.new(name)
    if mat.node_tree is None:
        mat.use_nodes = True
    nt = mat.node_tree
    nt.nodes.clear()
    out = nt.nodes.new("ShaderNodeOutputMaterial")
    bsdf = nt.nodes.new("ShaderNodeBsdfPrincipled")
    bsdf.inputs["Base Color"].default_value = color
    bsdf.inputs["Metallic"].default_value = 0.0
    bsdf.inputs["Roughness"].default_value = 0.24
    if "Coat Weight" in bsdf.inputs:
        bsdf.inputs["Coat Weight"].default_value = 0.88
        bsdf.inputs["Coat Roughness"].default_value = 0.045
    nt.links.new(bsdf.outputs["BSDF"], out.inputs["Surface"])
    return mat

def make_led_mat(name, color, active):
    mat = bpy.data.materials.get(name) or bpy.data.materials.new(name)
    if mat.node_tree is None:
        mat.use_nodes = True
    nt = mat.node_tree
    nt.nodes.clear()
    out = nt.nodes.new("ShaderNodeOutputMaterial")
    bsdf = nt.nodes.new("ShaderNodeBsdfPrincipled")
    bsdf.inputs["Base Color"].default_value = color if active else (0.04, 0.04, 0.04, 1.0)
    bsdf.inputs["Roughness"].default_value = 0.08
    if active and "Emission Color" in bsdf.inputs:
        bsdf.inputs["Emission Color"].default_value = color
        bsdf.inputs["Emission Strength"].default_value = 1.4   # more burns out to white
    nt.links.new(bsdf.outputs["BSDF"], out.inputs["Surface"])
    return mat

def setup_rig(scene, ortho_scale=2.4):
    clear_scene()
    setup_world_dome(scene)

    bpy.ops.object.camera_add(location=(0.0, 0.0, 8.0), rotation=(0.0, 0.0, 0.0))
    cam = bpy.context.active_object
    cam.data.type = "ORTHO"
    cam.data.ortho_scale = ortho_scale
    scene.camera = cam

    bpy.ops.object.light_add(type="AREA", location=(-2.4, 2.2, 4.5))
    key = bpy.context.active_object
    key.data.energy = 160.0
    key.data.color = (1.0, 0.88, 0.72)
    key.data.size = 2.2

    bpy.ops.object.light_add(type="AREA", location=(2.6, -2.0, 3.2))
    fill = bpy.context.active_object
    fill.data.energy = 45.0
    fill.data.color = (0.72, 0.85, 1.0)
    fill.data.size = 2.5

    bpy.ops.mesh.primitive_plane_add(size=12.0, location=(0.0, 0.0, 0.0))
    ground = bpy.context.active_object
    ground.is_shadow_catcher = True
    return cam

def feather_alpha(rgba, margin=10):
    alpha = rgba[:, :, 3].astype(np.float32)
    h, w = alpha.shape
    m = min(margin, h // 4, w // 4)
    if m <= 0:
        return rgba
    ramp = np.linspace(0.0, 1.0, m, dtype=np.float32)
    mask = np.ones((h, w), dtype=np.float32)
    mask[:m, :] *= ramp[:, None]
    mask[-m:, :] *= ramp[::-1, None]
    mask[:, :m] *= ramp[None, :]
    mask[:, -m:] *= ramp[None, ::-1]
    out = rgba.copy()
    out[:, :, 3] = np.clip(alpha * mask, 0.0, 1.0)
    return out

def render_rgba(scene, path, feather=True):
    scene.render.filepath = path
    bpy.ops.render.render(write_still=True)
    img = bpy.data.images.load(path, check_existing=False)
    arr = np.array(img.pixels[:], dtype=np.float32).reshape((img.size[1], img.size[0], 4))
    arr = np.flipud(arr)
    if feather:
        arr = feather_alpha(arr)
    img.pixels.foreach_set(np.flipud(arr).ravel())
    img.save()
    bpy.data.images.remove(img)

def stitch_vertical(frame_paths, out_path, tile):
    tiles = []
    for p in frame_paths:
        img = bpy.data.images.load(p, check_existing=False)
        arr = np.array(img.pixels[:], dtype=np.float32).reshape((img.size[1], img.size[0], 4))
        arr = np.flipud(arr)
        tiles.append(arr)
        bpy.data.images.remove(img)
    strip = np.vstack(tiles)
    out_img = bpy.data.images.new("StripOut", width=tile, height=tile * len(tiles), alpha=True)
    out_img.filepath_raw = out_path
    out_img.file_format = "PNG"
    out_img.pixels.foreach_set(np.flipud(strip).ravel())
    out_img.save()
    bpy.data.images.remove(out_img)

def build_knob_mesh(brass_mat, bakelite_mat):
    bpy.ops.mesh.primitive_cylinder_add(vertices=48, radius=0.78, depth=0.14, location=(0, 0, 0.07))
    skirt = bpy.context.active_object
    skirt.data.materials.append(brass_mat)
    add_bevel_weighted(skirt, width=0.012)

    bpy.ops.mesh.primitive_cylinder_add(vertices=48, radius=0.62, depth=0.36, location=(0, 0, 0.28))
    body = bpy.context.active_object
    body.data.materials.append(bakelite_mat)
    add_bevel_weighted(body, width=0.02)

    bpy.ops.mesh.primitive_cube_add(size=1.0, scale=(0.07, 0.56, 0.04), location=(0.0, 0.30, 0.465))
    ptr = bpy.context.active_object
    ptr.data.materials.append(brass_mat)
    # Its origin goes to the knob's centre, so it turns round that and not round its own middle.
    bpy.ops.object.transform_apply(location=True, rotation=False, scale=False)
    return [skirt, body, ptr]

def build_button_mesh(brass_mat, bakelite_mat, depressed):
    z_off = 0.04 if depressed else 0.14
    bpy.ops.mesh.primitive_cube_add(size=1.0, scale=(1.35, 0.52, 0.08), location=(0, 0, 0.04))
    collar = bpy.context.active_object
    collar.data.materials.append(brass_mat)
    add_bevel_weighted(collar, width=0.01)

    bpy.ops.mesh.primitive_cube_add(size=1.0, scale=(1.15, 0.38, 0.16), location=(0, 0, z_off))
    cap = bpy.context.active_object
    cap.data.materials.append(bakelite_mat)
    add_bevel_weighted(cap, width=0.025)
    return [collar, cap]

def build_switch_mesh(brass_mat, state_idx):
    bpy.ops.mesh.primitive_cylinder_add(vertices=32, radius=0.34, depth=0.08, location=(0, 0, 0.04))
    nut = bpy.context.active_object
    nut.data.materials.append(brass_mat)

    angle = -0.45 if state_idx == 0 else 0.45
    bpy.ops.mesh.primitive_cylinder_add(vertices=20, radius=0.08, depth=0.62, location=(0, 0, 0.32))
    bat = bpy.context.active_object
    bat.rotation_euler = (angle, 0.0, 0.0)
    bat.data.materials.append(brass_mat)
    return [nut, bat]

def build_led_mesh(brass_mat, led_mat):
    bpy.ops.mesh.primitive_cylinder_add(vertices=32, radius=0.28, depth=0.10, location=(0, 0, 0.05))
    bezel = bpy.context.active_object
    bezel.data.materials.append(brass_mat)

    bpy.ops.mesh.primitive_uv_sphere_add(segments=24, ring_count=16, radius=0.19, location=(0, 0, 0.11))
    lens = bpy.context.active_object
    lens.data.materials.append(led_mat)
    return [bezel, lens]

def build_fader_cap_mesh(bakelite_mat, brass_mat):
    bpy.ops.mesh.primitive_cube_add(size=1.0, scale=(0.95, 0.34, 0.24), location=(0, 0, 0.12))
    cap = bpy.context.active_object
    cap.data.materials.append(bakelite_mat)
    add_bevel_weighted(cap, width=0.02)

    bpy.ops.mesh.primitive_cube_add(size=1.0, scale=(0.86, 0.04, 0.03), location=(0, 0, 0.245))
    stripe = bpy.context.active_object
    stripe.data.materials.append(brass_mat)
    return [cap, stripe]

def render_component(scene, comp, theme, out_dir, cache_dir, force):
    cid = comp["id"]
    ctype = comp["type"]
    frames = int(comp["frames"])
    tile = int(comp["tile"])

    payload = json.dumps({"comp": comp, "palette": theme["palette"], "render": theme["render"],
                          "script": open(os.path.abspath(__file__)).read()}, sort_keys=True)
    digest = hashlib.sha256(payload.encode()).hexdigest()[:16]
    stamp_path = os.path.join(cache_dir, f"{cid}.sha256")
    strip_path = os.path.join(out_dir, f"{cid}_strip.png")

    if not force and os.path.exists(strip_path) and os.path.exists(stamp_path):
        if open(stamp_path).read().strip() == digest:
            print(f"[cache] {cid} -> {strip_path}")
            return strip_path

    scene.render.resolution_x = tile
    scene.render.resolution_y = tile
    scene.render.resolution_percentage = 100

    brass = make_brass_mat("RuminationBrass", theme["palette"]["brass_aged"])
    bakelite = make_bakelite_mat("RuminationBakelite", theme["palette"]["bakelite_dark"])
    glow_color = theme["palette"].get("amber_glow", [1.0, 0.71, 0.227, 1.0])

    frame_paths = []
    for i in range(frames):
        setup_rig(scene, ortho_scale=2.2)
        if ctype == "knob":
            parts = build_knob_mesh(brass, bakelite)
            t = 0.0 if frames <= 1 else i / (frames - 1)
            ang = math.radians(135.0 - 270.0 * t)   # clockwise seen from above
            for p in parts:
                p.rotation_euler = (0.0, 0.0, ang)
        elif ctype == "button":
            build_button_mesh(brass, bakelite, depressed=(i > 0))
        elif ctype == "switch":
            build_switch_mesh(brass, state_idx=i)
        elif ctype == "led":
            led_mat = make_led_mat(f"RuminationLed_{i}", glow_color, active=(i > 0))
            build_led_mesh(brass, led_mat)
        elif ctype == "fader_cap":
            build_fader_cap_mesh(bakelite, brass)
        else:
            raise ValueError(f"Unknown component type: {ctype}")

        fp = os.path.join(cache_dir, f"{cid}_f{i:03d}.png")
        render_rgba(scene, fp)
        frame_paths.append(fp)

    stitch_vertical(frame_paths, strip_path, tile)
    with open(stamp_path, "w") as f:
        f.write(digest + "\n")
    print(f"[built] {cid} ({frames} frames) -> {strip_path}")
    return strip_path

def linear(color):
    # The palette holds screen (sRGB) values; a material takes linear ones.
    return [c / 12.92 if c <= 0.04045 else ((c + 0.055) / 1.055) ** 2.4 for c in color[:3]] + [color[3]]

def render_faceplate(scene, theme, size, out_dir):
    scale = int(theme["render"].get("faceplate_scale", 2))
    scene.render.resolution_x = size["width"] * scale
    scene.render.resolution_y = size["height"] * scale
    scene.render.resolution_percentage = 100
    # The whole plate, edge to edge: one unit is 100 pixels of the page.
    w, h = size["width"] / 100.0, size["height"] / 100.0
    setup_rig(scene, ortho_scale=max(w, h))
    # The lights are placed for one small part: spread them over the plate, and keep them out
    # of its shine, or they show as white squares.
    for light in [o for o in scene.objects if o.type == "LIGHT"]:
        light.location = [v * 4.0 for v in light.location]
        light.data.size *= 4.0
        light.data.energy *= 16.0
        light.visible_glossy = False
    scene.camera.location.z = 30.0

    walnut = make_bakelite_mat("RuminationWalnut", linear(theme["palette"]["walnut_cheek"]))
    walnut.node_tree.nodes["Principled BSDF"].inputs["Roughness"].default_value = 0.58
    enamel = make_bakelite_mat("RuminationEnamel", linear(theme["palette"]["enamel_green"]))
    enamel.node_tree.nodes["Principled BSDF"].inputs["Roughness"].default_value = 0.16
    brass = make_brass_mat("RuminationBrass", theme["palette"]["brass_aged"])

    bpy.ops.mesh.primitive_cube_add(size=1.0, scale=(w, h, 0.35), location=(0, 0, 0.175))
    cheeks = bpy.context.active_object
    cheeks.data.materials.append(walnut)
    add_bevel_weighted(cheeks, width=0.05)

    # The page's own layout: 26 pixels of walnut each side, screws in the plate's corners.
    bpy.ops.mesh.primitive_cube_add(size=1.0, scale=(w - 0.52, h - 0.06, 0.12), location=(0, 0, 0.36))
    plate = bpy.context.active_object
    plate.data.materials.append(enamel)
    add_bevel_weighted(plate, width=0.02)

    sx, sy = w / 2 - 0.26 - 0.13, h / 2 - 0.13
    for x, y in [(-sx, sy), (sx, sy), (-sx, -sy), (sx, -sy)]:
        bpy.ops.mesh.primitive_cylinder_add(vertices=24, radius=0.065, depth=0.06, location=(x, y, 0.44))
        screw = bpy.context.active_object
        screw.data.materials.append(brass)

    out_path = os.path.join(out_dir, "faceplate.png")
    render_rgba(scene, out_path, feather=False)
    print(f"[built] faceplate -> {out_path}")

def main():
    args = parse_args()
    here = os.path.dirname(os.path.abspath(__file__))
    theme = json.load(open(os.path.join(here, "theme.json")))
    comps = json.load(open(os.path.join(here, "components.json")))
    out_dir = args.out
    cache_dir = os.path.join(here, ".cache")
    os.makedirs(out_dir, exist_ok=True)
    os.makedirs(cache_dir, exist_ok=True)

    scene = bpy.context.scene
    configure_cycles(scene, theme)

    selected = [c for c in comps["components"] if not args.only or c["id"] == args.only]
    for comp in selected:
        render_component(scene, comp, theme, out_dir, cache_dir, args.force)
    strips = {comp["id"]: {"file": f"{comp['id']}_strip.png", "type": comp["type"],
                           "frames": comp["frames"], "tile": comp["tile"]}
              for comp in comps["components"]}

    if not args.only:
        render_faceplate(scene, theme, comps["faceplate"], out_dir)

    manifest = {
        "theme": theme["name"],
        "canvas": comps["canvas"],
        "faceplate": "faceplate.png",
        "strips": strips
    }
    with open(os.path.join(out_dir, "layout.json"), "w") as f:
        json.dump(manifest, f, indent=2)
    print(f"Wrote {out_dir}/layout.json")

if __name__ == "__main__":
    main()
