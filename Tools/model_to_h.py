# Converts a model (.obj, .fbx, .gltf, .glb or .blend) to a C++ header with vertices for glDrawArrays(GL_TRIANGLES).
# Every vertex: x, y, z, nx, ny, nz, u, v  ->  new Model(name, sizeof(name), { 3, 3, 2 })
#
# Runs inside Blender (no window):
#   blender -b --python Tools/model_to_h.py -- <input> <output.h> [array_name] [--normalize] [--atlas <texture.png>]
#
#   --normalize       fits the model into [-1, 1] on every axis (otherwise original coordinates are kept)
#   --atlas <file>    saves the colors of all materials into one texture and moves the UV coordinates to it
#                     (one DrawableObject uses one texture, so a model with more materials needs this)

import bpy
import math
import numpy as np
import os
import sys
from mathutils import Matrix, Vector

ATLAS_SIZE = 2048
ATLAS_PADDING = 8  # pixels repeated around every texture, so filtering does not mix neighbouring textures

# =====================================================================
# Arguments (everything after "--")
# =====================================================================

args = sys.argv[sys.argv.index("--") + 1:] if "--" in sys.argv else []
normalize = "--normalize" in args
args = [a for a in args if a != "--normalize"]

atlas_file = None
if "--atlas" in args:
    position = args.index("--atlas")
    atlas_file = os.path.abspath(args[position + 1])
    del args[position:position + 2]

if len(args) < 2:
    print("Usage: blender -b --python model_to_h.py -- <input> <output.h> [array_name] [--normalize] [--atlas <texture.png>]")
    sys.exit(1)

input_file = os.path.abspath(args[0])
output_file = os.path.abspath(args[1])
array_name = args[2] if len(args) > 2 else os.path.splitext(os.path.basename(output_file))[0]

if not os.path.isfile(input_file):
    print(f"Input file not found: {input_file}")
    sys.exit(1)

# Blender is Z-up, OpenGL is Y-up: (x, y, z) -> (x, z, -y), a rotation by -90 degrees around x.
# The importers do the opposite conversion, so the coordinates of the source file stay unchanged.
AXIS_CONVERSION = Matrix.Rotation(math.radians(-90.0), 4, 'X')

# =====================================================================
# 1. Loading the model
# =====================================================================

extension = os.path.splitext(input_file)[1].lower()
if extension == ".blend":
    bpy.ops.wm.open_mainfile(filepath=input_file)
elif extension in (".obj", ".fbx", ".gltf", ".glb"):
    bpy.ops.wm.read_factory_settings(use_empty=True)
    if extension == ".obj":
        bpy.ops.wm.obj_import(filepath=input_file)
    elif extension == ".fbx":
        bpy.ops.import_scene.fbx(filepath=input_file)
    else:
        bpy.ops.import_scene.gltf(filepath=input_file)
else:
    print(f"Unsupported file type: {extension}")
    sys.exit(1)

# =====================================================================
# 2. All mesh objects -> triangles (position, normal, uv)
# =====================================================================


def corner_normals(mesh):
    # Normal of every face corner, respects smooth and sharp shading of the model.
    if hasattr(mesh, "corner_normals"):
        return [value.vector.copy() for value in mesh.corner_normals]
    mesh.calc_normals_split()
    return [loop.normal.copy() for loop in mesh.loops]


def texture_names(obj):
    # Image textures used by the materials (only for information in the header).
    names = []
    for slot in obj.material_slots:
        material = slot.material
        if material and material.node_tree:
            for node in material.node_tree.nodes:
                if node.type == 'TEX_IMAGE' and node.image:
                    names.append(bpy.path.basename(node.image.filepath) or node.image.name)
    return names


def principled_nodes(material):
    if material is None or material.node_tree is None:
        return []
    return [node for node in material.node_tree.nodes if node.type == 'BSDF_PRINCIPLED']


def base_color_image(material):
    # Image connected to Base Color of the material, also through other nodes.
    for node in principled_nodes(material):
        stack = [link.from_node for link in node.inputs['Base Color'].links]
        while stack:
            current = stack.pop()
            if current.type == 'TEX_IMAGE' and current.image and current.image.size[0] > 0:
                return current.image
            for socket in current.inputs:
                stack += [link.from_node for link in socket.links]
    return None


def linear_to_srgb(value):
    # Colors of materials are linear, pixels of the texture are sRGB.
    return 12.92 * value if value <= 0.0031308 else 1.055 * value ** (1.0 / 2.4) - 0.055


def base_color(material):
    color = (0.8, 0.8, 0.8) if material is None else material.diffuse_color[:3]
    for node in principled_nodes(material):
        color = node.inputs['Base Color'].default_value[:3]
    return tuple(round(linear_to_srgb(value), 3) for value in color)


def tile_of(material):
    # What the material looks like in the atlas: name of an image, or one color.
    image = base_color_image(material)
    return image.name if image else base_color(material)


depsgraph = bpy.context.evaluated_depsgraph_get()
vertices = []
tiles = []  # one per triangle
materials = {}
textures = []

for obj in bpy.context.scene.objects:
    if obj.type != 'MESH':
        continue

    evaluated = obj.evaluated_get(depsgraph)
    mesh = evaluated.to_mesh()
    mesh.calc_loop_triangles()
    normals = corner_normals(mesh)
    uv_layer = mesh.uv_layers.active

    if uv_layer is None:
        print(f"Warning: object '{obj.name}' has no UV coordinates, using (0, 0)")

    matrix = AXIS_CONVERSION @ obj.matrix_world
    normal_matrix = matrix.to_3x3().inverted().transposed()
    slots = obj.material_slots

    for triangle in mesh.loop_triangles:
        material = slots[triangle.material_index].material if triangle.material_index < len(slots) else None
        tile = tile_of(material)
        tiles.append(tile)

        name = material.name if material else "(none)"
        materials.setdefault(name, [tile, 0])[1] += 1

        for loop_index in triangle.loops:
            vertex = mesh.vertices[mesh.loops[loop_index].vertex_index]
            position = matrix @ vertex.co
            normal = (normal_matrix @ normals[loop_index]).normalized()
            uv = uv_layer.data[loop_index].uv if uv_layer else (0.0, 0.0)
            vertices.append((position, normal, (uv[0], uv[1])))

    textures += [name for name in texture_names(obj) if name not in textures]
    print(f"Object '{obj.name}': {len(mesh.loop_triangles)} triangles")
    evaluated.to_mesh_clear()

if not vertices:
    print("No mesh objects found.")
    sys.exit(1)

for name, (tile, triangles) in materials.items():
    look = f"texture '{tile}'" if isinstance(tile, str) else f"color {tile}"
    print(f"Material '{name}': {triangles} triangles, {look}")

if len(materials) > 1 and atlas_file is None:
    print(f"Note: the model has {len(materials)} materials, --atlas <texture.png> puts them into one texture")

# =====================================================================
# 3. Optional atlas: colors of all materials in one texture
# =====================================================================


def save_image(pixels, width, height, path):
    image = bpy.data.images.new("atlas", width, height, alpha=True)
    image.pixels.foreach_set(pixels)
    image.filepath_raw = path
    image.file_format = 'PNG'
    image.save()


def read_pixels(image):
    pixels = np.empty(image.size[0] * image.size[1] * 4, dtype=np.float32)
    image.pixels.foreach_get(pixels)
    return pixels


def build_atlas(keys, path):
    # A regular grid of tiles, returns the usable part of every tile as {key: (x, y, size)} in pixels.
    columns = math.ceil(math.sqrt(len(keys)))
    tile_size = ATLAS_SIZE // columns
    inner = tile_size - 2 * ATLAS_PADDING
    padding = ((ATLAS_PADDING, ATLAS_PADDING), (ATLAS_PADDING, ATLAS_PADDING), (0, 0))
    atlas = np.zeros((ATLAS_SIZE, ATLAS_SIZE, 4), dtype=np.float32)
    rects = {}

    for index, key in enumerate(keys):
        x = index % columns * tile_size
        y = index // columns * tile_size
        if isinstance(key, str):
            image = bpy.data.images[key]
            image.scale(inner, inner)
            block = np.pad(read_pixels(image).reshape(inner, inner, 4), padding, mode='edge')
        else:
            block = np.full((tile_size, tile_size, 4), (key[0], key[1], key[2], 1.0), dtype=np.float32)
        atlas[y:y + tile_size, x:x + tile_size] = block
        rects[key] = (x + ATLAS_PADDING, y + ATLAS_PADDING, inner)

    atlas[:, :, 3] = 1.0
    save_image(atlas.ravel(), ATLAS_SIZE, ATLAS_SIZE, path)
    return rects


def move_to_atlas(triangle_vertices, triangle_tiles, rects):
    moved = []
    outside = 0
    for index, tile in enumerate(triangle_tiles):
        triangle = triangle_vertices[index * 3:index * 3 + 3]
        uvs = [(0.5, 0.5)] * 3
        if isinstance(tile, str):
            # Repeated textures: move the triangle back to 0..1, it must stay inside its tile.
            shift_u = math.floor(min(v[2][0] for v in triangle))
            shift_v = math.floor(min(v[2][1] for v in triangle))
            uvs = [(v[2][0] - shift_u, v[2][1] - shift_v) for v in triangle]
            if any(max(uv) > 1.0 for uv in uvs):
                outside += 1
            uvs = [(min(uv[0], 1.0), min(uv[1], 1.0)) for uv in uvs]

        x, y, size = rects[tile]
        for vertex, uv in zip(triangle, uvs):
            moved.append((vertex[0], vertex[1], ((x + uv[0] * size) / ATLAS_SIZE, (y + uv[1] * size) / ATLAS_SIZE)))

    if outside:
        print(f"Warning: {outside} triangles repeat their texture, their UV coordinates were clamped")
    return moved


if atlas_file:
    keys = list(dict.fromkeys(tiles))
    if len(keys) == 1 and isinstance(keys[0], str):
        # One texture is enough, it is saved unchanged and the UV coordinates stay (GL_REPEAT still works).
        image = bpy.data.images[keys[0]]
        save_image(read_pixels(image), image.size[0], image.size[1], atlas_file)
    else:
        vertices = move_to_atlas(vertices, tiles, build_atlas(keys, atlas_file))
    textures = [os.path.basename(atlas_file)]
    print(f"Saved texture with {len(keys)} materials/textures to {atlas_file}")

# =====================================================================
# 4. Optional normalization to [-1, 1] (uniform scale, so the model is not deformed)
# =====================================================================

low = Vector((min(v[0].x for v in vertices), min(v[0].y for v in vertices), min(v[0].z for v in vertices)))
high = Vector((max(v[0].x for v in vertices), max(v[0].y for v in vertices), max(v[0].z for v in vertices)))

center = Vector((0.0, 0.0, 0.0))
scale = 1.0
if normalize:
    center = (low + high) / 2.0
    scale = 1.0 / (max(high - low) / 2.0)

# =====================================================================
# 5. Header file
# =====================================================================

with open(output_file, "w") as file:
    file.write("#pragma once\n\n")
    file.write(f"// Converted from {os.path.basename(input_file)} by Tools/model_to_h.py\n")
    if textures:
        file.write(f"// Texture: {', '.join(textures)}\n")
    file.write("// Every vertex: x, y, z, nx, ny, nz, u, v\n")
    file.write(f"// Vertex count: {len(vertices)}\n")
    file.write(f"const float {array_name}[] = {{\n")
    for position, normal, uv in vertices:
        p = (position - center) * scale
        file.write(f"\t{p.x:.6f}f, {p.y:.6f}f, {p.z:.6f}f, "
                   f"{normal.x:.6f}f, {normal.y:.6f}f, {normal.z:.6f}f, "
                   f"{uv[0]:.6f}f, {uv[1]:.6f}f,\n")
    file.write("};\n")

size = (high - low) * scale
print(f"Saved {len(vertices)} vertices ({len(vertices) // 3} triangles) to {output_file}")
print(f"Model size: {size.x:.3f} x {size.y:.3f} x {size.z:.3f}")
bottom = (low - center) * scale
top = (high - center) * scale
print(f"Model bounds: x {bottom.x:.3f}..{top.x:.3f}, y {bottom.y:.3f}..{top.y:.3f}, z {bottom.z:.3f}..{top.z:.3f}")
