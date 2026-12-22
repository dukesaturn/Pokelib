#!/usr/bin/env python3
import json
import shutil
import struct
import subprocess
import sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

from simplify import simplify

TEXTURE_SIZE = 256

SIZES = {5120: 1, 5121: 1, 5122: 2, 5123: 2, 5125: 4, 5126: 4}
CODES = {5120: "b", 5121: "B", 5122: "h", 5123: "H", 5125: "I", 5126: "f"}
WIDTHS = {"SCALAR": 1, "VEC2": 2, "VEC3": 3, "VEC4": 4, "MAT4": 16}
UNUSED_MAPS = ("normalTexture", "occlusionTexture", "emissiveTexture")


def load(path):
    data = path.read_bytes()
    length = struct.unpack("<I", data[12:16])[0]
    document = json.loads(data[20:20 + length])
    start = 20 + length
    size = struct.unpack("<I", data[start:start + 4])[0]
    return document, data[start + 8:start + 8 + size]


def rows(document, binary, index):
    accessor = document["accessors"][index]
    view = document["bufferViews"][accessor["bufferView"]]
    code = CODES[accessor["componentType"]]
    width = WIDTHS[accessor["type"]]
    packed = SIZES[accessor["componentType"]] * width
    stride = view.get("byteStride", packed)
    offset = view.get("byteOffset", 0) + accessor.get("byteOffset", 0)
    layout = struct.Struct("<" + code * width)
    return [layout.unpack_from(binary, offset + i * stride) for i in range(accessor["count"])]


class Buffer:
    def __init__(self):
        self.data = bytearray()
        self.views = []
        self.accessors = []

    def view(self, payload, target=None, stride=None):
        while len(self.data) % 4:
            self.data.append(0)
        view = {"buffer": 0, "byteOffset": len(self.data), "byteLength": len(payload)}
        if target:
            view["target"] = target
        if stride:
            view["byteStride"] = stride
        self.data += payload
        self.views.append(view)
        return len(self.views) - 1

    def accessor(self, values, component, kind, normalized=False, target=None, bounds=False):
        width = WIDTHS[kind]
        size = SIZES[component] * width
        padded = (size + 3) // 4 * 4 if target == 34962 else size
        layout = struct.Struct("<" + CODES[component] * width + "x" * (padded - size))
        payload = b"".join(layout.pack(*row) for row in values)
        accessor = {
            "bufferView": self.view(payload, target, padded if padded != size else None),
            "componentType": component,
            "count": len(values),
            "type": kind,
        }
        if normalized:
            accessor["normalized"] = True
        if bounds:
            accessor["min"] = [min(column) for column in zip(*values)]
            accessor["max"] = [max(column) for column in zip(*values)]
        self.accessors.append(accessor)
        return len(self.accessors) - 1


def welded(names, columns, indices):
    seen = {}
    remap = []
    keep = []
    for i, key in enumerate(zip(*(columns[name] for name in names))):
        if key not in seen:
            seen[key] = len(keep)
            keep.append(i)
        remap.append(seen[key])
    return {name: [columns[name][i] for i in keep] for name in names}, [remap[i] for i in indices]


def geometry(document, binary, primitive, out, skinned):
    attributes = primitive["attributes"]
    names = ["POSITION", "NORMAL", "TEXCOORD_0", "COLOR_0"]
    if skinned:
        names += ["JOINTS_0", "WEIGHTS_0"]
    names = [name for name in names if name in attributes]
    columns = {name: rows(document, binary, attributes[name]) for name in names}
    if "indices" in primitive:
        indices = [row[0] for row in rows(document, binary, primitive["indices"])]
    else:
        indices = list(range(len(columns["POSITION"])))
    columns, indices = welded(names, columns, indices)
    columns, indices = simplify(columns, indices)
    result = {}
    for name in names:
        source = document["accessors"][attributes[name]]
        component = source["componentType"]
        normalized = source.get("normalized", False)
        values = columns[name]
        if component == 5126 and name in ("TEXCOORD_0", "COLOR_0", "WEIGHTS_0"):
            if all(0.0 <= value <= 1.0 for row in values for value in row):
                component, top = (5123, 65535) if name == "TEXCOORD_0" else (5121, 255)
                values = [tuple(round(value * top) for value in row) for row in values]
                normalized = True
        result[name] = out.accessor(values, component, source["type"], normalized, 34962, name == "POSITION")
    wide = 5123 if len(columns["POSITION"]) < 65535 else 5125
    primitive["attributes"] = result
    primitive["indices"] = out.accessor([(i,) for i in indices], wide, "SCALAR", target=34963)


def ffmpeg(payload, *arguments):
    command = ["ffmpeg", "-v", "error", "-f", "png_pipe", "-i", "pipe:0", *arguments, "pipe:1"]
    return subprocess.run(command, input=payload, capture_output=True, check=True).stdout


def shrunk(payload):
    scale = (f"scale='min({TEXTURE_SIZE},iw)':'min({TEXTURE_SIZE},ih)'"
             ":force_original_aspect_ratio=decrease:flags=lanczos")
    translucent = False
    if payload[25] in (4, 6) or b"tRNS" in payload:
        alpha = ffmpeg(payload, "-vf", "format=rgba,alphaextract", "-f", "rawvideo", "-pix_fmt", "gray")
        translucent = min(alpha) < 255
    if translucent:
        filters = scale
    else:
        filters = (f"{scale},split[a][b];[a]palettegen=reserve_transparent=0[p];"
                   "[b][p]paletteuse=dither=sierra2_4a")
    result = ffmpeg(payload, "-filter_complex", filters, "-frames:v", "1", "-compression_level", "100",
                    "-f", "image2pipe", "-c:v", "png")
    return result if len(result) < len(payload) else payload


def base_textures(document):
    kept = {}
    for material in document.get("materials", []):
        for key in UNUSED_MAPS:
            material.pop(key, None)
        surface = material.get("pbrMetallicRoughness", {})
        surface.pop("metallicRoughnessTexture", None)
        material.get("extensions", {}).pop("KHR_materials_specular", None)
        if not material.get("extensions", True):
            del material["extensions"]
        reference = surface.get("baseColorTexture")
        if reference:
            reference["index"] = kept.setdefault(reference["index"], len(kept))
    return list(kept)


def drop_unused_meshes(document):
    kept = {}
    for node in document.get("nodes", []):
        if "mesh" in node:
            node["mesh"] = kept.setdefault(node["mesh"], len(kept))
    document["meshes"] = [document["meshes"][index] for index in kept]


def compress(path):
    document, binary = load(path)
    out = Buffer()
    skinned = bool(document.get("skins"))
    drop_unused_meshes(document)
    for mesh in document.get("meshes", []):
        for primitive in mesh["primitives"]:
            geometry(document, binary, primitive, out, skinned)

    def carried(index):
        source = document["accessors"][index]
        return out.accessor(rows(document, binary, index), source["componentType"], source["type"],
                            source.get("normalized", False), bounds="min" in source)

    for skin in document.get("skins", []):
        if "inverseBindMatrices" in skin:
            skin["inverseBindMatrices"] = carried(skin["inverseBindMatrices"])
    for animation in document.get("animations", []):
        for sampler in animation["samplers"]:
            sampler["input"] = carried(sampler["input"])
            sampler["output"] = carried(sampler["output"])

    textures = [document["textures"][index] for index in base_textures(document)]
    images = []
    positions = {}
    for texture in textures:
        source = texture["source"]
        if source not in positions:
            image = document["images"][source]
            view = document["bufferViews"][image["bufferView"]]
            start = view.get("byteOffset", 0)
            payload = binary[start:start + view["byteLength"]]
            if image.get("mimeType") == "image/png":
                payload = shrunk(payload)
            positions[source] = len(images)
            images.append({**image, "bufferView": out.view(payload)})
        texture["source"] = positions[source]
    for key, value in (("textures", textures), ("images", images)):
        if value:
            document[key] = value
        else:
            document.pop(key, None)

    for key in ("extensionsUsed", "extensionsRequired"):
        if key in document:
            document[key] = [name for name in document[key] if name != "KHR_materials_specular"]
            if not document[key]:
                del document[key]

    while len(out.data) % 4:
        out.data.append(0)
    document["accessors"] = out.accessors
    document["bufferViews"] = out.views
    document["buffers"] = [{"byteLength": len(out.data)}]
    text = json.dumps(document, separators=(",", ":")).encode()
    text += b" " * (-len(text) % 4)
    total = 12 + 8 + len(text) + 8 + len(out.data)
    result = (struct.pack("<4sII", b"glTF", 2, total) + struct.pack("<I4s", len(text), b"JSON") + text
              + struct.pack("<I4s", len(out.data), b"BIN\0") + bytes(out.data))
    if len(result) < path.stat().st_size:
        path.write_bytes(result)


def attempt(path):
    try:
        compress(path)
    except Exception as error:
        print(f"{path.name}: skipped ({error!r})", file=sys.stderr)


def main():
    root = Path(sys.argv[1] if len(sys.argv) > 1 else Path(__file__).parent.parent / "assets" / "models" / "pokemon")
    files = sorted(file for file in root.rglob("*.glb") if file.is_file())
    before = sum(file.stat().st_size for file in files)
    if not shutil.which("ffmpeg"):
        sys.exit("ffmpeg is required")
    with ProcessPoolExecutor() as pool:
        list(pool.map(attempt, files))
    after = sum(file.stat().st_size for file in files)
    print(f"{len(files)} models: {before / 1e6:.1f} MB -> {after / 1e6:.1f} MB")


if __name__ == "__main__":
    main()
