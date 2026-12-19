# Renders a pedal's name burnt into a wooden plaque. The look is in nameplate.json. From the top
# of the repo:
#
#   blender --background --python-exit-code 1 --python source/library/rumination-lab/blender/nameplate.py -- --text "Canon" --out source/capsules/<name>/ui/assets/nameplate.png
#
# It is apart from build_library.py because that re-renders every picture when its script or
# theme.json changes. Sizes in nameplate.json are page pixels; one unit here is 100 of them.
import argparse, json, math, os, sys
import bpy
import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.dont_write_bytecode = True
import build_library as lib

MARGIN = 0.02        # clear space round the plaque
NAIL_INSET = 0.11    # from each end to its nail
TEXT_INSET = 0.25    # from each end to the name
MAP_SCALE, PICTURE_SCALE = 12, 4   # picture pixels to a page pixel


def parse_args():
    p = argparse.ArgumentParser()
    p.add_argument("--text", required=True)
    p.add_argument("--out", required=True)
    return p.parse_args(sys.argv[sys.argv.index("--") + 1:] if "--" in sys.argv else [])


def frame(scene, width, height, scale):
    scene.render.resolution_x, scene.render.resolution_y = round(width * 100 * scale), round(height * 100 * scale)
    scene.camera.data.ortho_scale = max(width, height)


def letters(look, words):
    # The name, flat, centred on 0, 0. Returns its width.
    bpy.ops.object.text_add(location=(0, 0, 0))
    obj = bpy.context.active_object
    path = next((f for f in look["fonts"] if os.path.exists(f)), None)
    print("[font]", path or "Blender's own: none of those in nameplate.json is here")
    if path:
        obj.data.font = bpy.data.fonts.load(path)
    obj.data.body = "H"
    obj.data.size = 1.0
    bpy.context.view_layer.update()
    capital = look["letter_height"] / 100
    obj.data.size = capital / obj.dimensions.y
    obj.data.space_character = look["letter_spacing"]
    obj.data.body = words.upper()
    bpy.context.view_layer.update()
    xs = [corner[0] for corner in obj.bound_box]
    obj.location = (-(min(xs) + max(xs)) / 2, -capital / 2, 0)
    return max(xs) - min(xs)


def blurred(values, radius):
    # Gaussian, radius in units.
    sigma = radius * 100 * MAP_SCALE
    down, across = np.fft.fftfreq(values.shape[0])[:, None], np.fft.rfftfreq(values.shape[1])[None, :]
    soft = np.exp(-2 * (math.pi * sigma) ** 2 * (down ** 2 + across ** 2))
    return np.clip(np.fft.irfft2(np.fft.rfft2(values) * soft, s=values.shape), 0, 1)


def burn_map(scene, look, words, path):
    # Red is where the iron touched, green the scorch round it, blue the plaque's singed edge.
    lib.new_scene(scene, 1.0, fill=False)
    width = math.ceil((letters(look, words) + 2 * TEXT_INSET) * 100) / 100
    height = look["height"] / 100
    full, tall = width + 2 * MARGIN, height + 2 * MARGIN
    frame(scene, full, tall, MAP_SCALE)
    scene.render.filepath = path
    bpy.ops.render.render(write_still=True)
    name = lib.read_rgba(path)[:, :, 3]

    rows, columns = name.shape
    x = np.abs((np.arange(columns) + 0.5) / columns - 0.5) * full
    y = np.abs((np.arange(rows) + 0.5) / rows - 0.5) * tall
    to_edge = np.maximum(np.minimum(width / 2 - x[None, :], height / 2 - y[:, None]), 0)
    pixels = np.ones((rows, columns, 4), dtype=np.float32)
    pixels[:, :, 0] = blurred(name, 0.0022)
    pixels[:, :, 1] = np.clip(blurred(name, 0.010) * 1.1 + blurred(name, 0.030) * 0.55, 0, 1)
    pixels[:, :, 2] = np.exp(-to_edge / 0.018)
    lib.write_rgba(path, pixels)
    return width, height


def burnt_wood(look, path, full, tall):
    # The library's wood in this plaque's colours, with the burn laid over it.
    mat = lib.walnut(look["wood"])
    n = lib.Nodes.__new__(lib.Nodes)
    n.mat, n.tree = mat, mat.node_tree
    shader = next(node for node in n.tree.nodes if node.type == "BSDF_PRINCIPLED")
    wood, rough, normal = (shader.inputs[k].links[0].from_socket for k in ("Base Color", "Roughness", "Normal"))

    place = n.add("ShaderNodeNewGeometry").outputs["Position"]
    spot = n.add("ShaderNodeMapping", {"Vector": place, "Scale": (1 / full, 1 / tall, 1), "Location": (0.5, 0.5, 0)}).outputs["Vector"]
    picture = bpy.data.images.load(path, check_existing=False)
    picture.colorspace_settings.name = "Non-Color"
    texture = n.add("ShaderNodeTexImage", {"Vector": spot}, image=picture, interpolation="Cubic", extension="EXTEND")
    burn = n.add("ShaderNodeSeparateColor", {"Color": texture.outputs["Color"]}).outputs

    # Heat doesn't spread evenly, and runs a little along the grain.
    uneven = n.span(n.noise(n.stretch(place, (14, 34, 1)), 1.0, 5.0, 0.65), 0.32, 0.68, 0.45, 1.15)
    crust = n.noise(place, 70.0, 4.0, 0.7)
    scorch, char = lib.srgb(look["scorch"]), lib.srgb(look["char"])
    colour = n.blend(n.maths("MULTIPLY", n.maths("MULTIPLY", burn["Blue"], uneven), look["edge_scorch"]), wood, scorch)
    colour = n.blend(n.maths("MULTIPLY", n.maths("MULTIPLY", burn["Green"], uneven), look["scorch_amount"]), colour, scorch)
    colour = n.blend(burn["Red"], colour, n.blend(n.span(crust, 0.45, 0.75), char, [c * 2.2 for c in char[:3]] + [1]))

    sunk = n.maths("MULTIPLY", burn["Red"], n.span(crust, 0.2, 0.8, -1.1, -0.8))
    n.tree.links.new(colour, shader.inputs["Base Color"])
    n.tree.links.new(n.maths("ADD", rough, n.maths("MULTIPLY", burn["Red"], 0.35)), shader.inputs["Roughness"])
    n.tree.links.new(n.bump(sunk, 1.0, look["burn_depth"], normal), shader.inputs["Normal"])
    return mat


def main():
    args = parse_args()
    look = json.load(open(os.path.join(HERE, "nameplate.json")))
    render = json.load(open(os.path.join(HERE, "theme.json")))["render"]
    os.makedirs(os.path.join(HERE, ".cache"), exist_ok=True)
    out = os.path.abspath(args.out)
    os.makedirs(os.path.dirname(out), exist_ok=True)
    scene = bpy.context.scene

    lib.configure(scene, {**render, "samples": 32, "denoise": False})
    burn = os.path.join(HERE, ".cache", "nameplate_burn.png")
    width, height = burn_map(scene, look, args.text, burn)

    lib.configure(scene, render)
    full, tall = width + 2 * MARGIN, height + 2 * MARGIN
    lib.new_scene(scene, 1.0, sun=2.75, sky=0.55, fill=False)
    frame(scene, full, tall, PICTURE_SCALE)
    lib.slab(0, 0, width, height, 0, 0.08, burnt_wood(look, burn, full, tall), 0.035, 0.014)
    nail = lib.metal(look["nail"], 0.42, aged=0.5)
    for side in (-1, 1):
        lib.disc(0.026, 0.07, 0.096, nail, 0.008, top_radius=0.018, sides=48, at=(side * (width / 2 - NAIL_INSET), 0))
    scene.render.filepath = out
    bpy.ops.render.render(write_still=True)
    print("[built]", out)


if __name__ == "__main__":
    main()
