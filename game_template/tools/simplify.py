import heapq
import math

SCREEN_PIXELS = 300
SEAM_WEIGHT = 8.0


def subtract(a, b):
    return (a[0] - b[0], a[1] - b[1], a[2] - b[2])


def cross(a, b):
    return (a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0])


def dot(a, b):
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]


def unit(a):
    length = math.sqrt(dot(a, a))
    return (a[0] / length, a[1] / length, a[2] / length) if length > 0.0 else None


def plane(normal, point, weight=1.0):
    a, b, c = normal
    d = -dot(normal, point)
    return [weight * value for value in
            (a * a, a * b, a * c, a * d, b * b, b * c, b * d, c * c, c * d, d * d)]


def error(quadric, point):
    x, y, z = point
    q = quadric
    return (q[0] * x * x + 2 * q[1] * x * y + 2 * q[2] * x * z + 2 * q[3] * x + q[4] * y * y
            + 2 * q[5] * y * z + 2 * q[6] * y + q[7] * z * z + 2 * q[8] * z + q[9])


def simplify(columns, indices):
    positions = columns["POSITION"]
    coordinates = columns.get("TEXCOORD_0")
    spots = {}
    spot_of = [spots.setdefault(position, len(spots)) for position in positions]
    points = list(spots)
    if not points:
        return columns, indices
    extent = max(max(axis) - min(axis) for axis in zip(*points))
    limit = (extent / SCREEN_PIXELS) ** 2

    faces = [list(indices[i:i + 3]) for i in range(0, len(indices), 3)]
    around = [set() for _ in points]
    quadrics = [[0.0] * 10 for _ in points]
    sides = {}

    def add(spot, values):
        quadrics[spot] = [a + b for a, b in zip(quadrics[spot], values)]

    for number, face in enumerate(faces):
        corners = [spot_of[vertex] for vertex in face]
        for spot in corners:
            around[spot].add(number)
        normal = unit(cross(subtract(points[corners[1]], points[corners[0]]),
                            subtract(points[corners[2]], points[corners[0]])))
        if normal is None:
            continue
        for spot in corners:
            add(spot, plane(normal, points[corners[0]]))
        for i in range(3):
            a, b = face[i], face[(i + 1) % 3]
            key = tuple(sorted((spot_of[a], spot_of[b])))
            uv = None
            if coordinates:
                uv = frozenset((spot_of[v], coordinates[v]) for v in (a, b))
            sides.setdefault(key, []).append((uv, normal))

    for (first, second), uses in sides.items():
        if len(uses) == 2 and uses[0][0] == uses[1][0]:
            continue
        along = subtract(points[second], points[first])
        for _, normal in uses:
            across = unit(cross(along, normal))
            if across is None:
                continue
            values = plane(across, points[first], SEAM_WEIGHT)
            add(first, values)
            add(second, values)

    version = [0] * len(points)
    queue = []

    def offer(a, b):
        for source, target in ((a, b), (b, a)):
            combined = [x + y for x, y in zip(quadrics[source], quadrics[target])]
            cost = error(combined, points[target])
            if cost <= limit:
                heapq.heappush(queue, (cost, source, target, version[source], version[target]))

    for first, second in sides:
        offer(first, second)

    while queue:
        _, source, target, source_version, target_version = heapq.heappop(queue)
        if version[source] != source_version or version[target] != target_version:
            continue
        removed, moved = [], []
        for number in around[source]:
            corners = [spot_of[vertex] for vertex in faces[number]]
            (removed if target in corners else moved).append(number)
        if not removed:
            continue
        flips = False
        for number in moved:
            corners = [spot_of[vertex] for vertex in faces[number]]
            before = [points[spot] for spot in corners]
            after = [points[target if spot == source else spot] for spot in corners]
            old = unit(cross(subtract(before[1], before[0]), subtract(before[2], before[0])))
            new = unit(cross(subtract(after[1], after[0]), subtract(after[2], after[0])))
            if old is not None and (new is None or dot(old, new) < 0.3):
                flips = True
                break
        if flips:
            continue

        partners = {}
        candidates = set()
        for number in removed:
            face = faces[number]
            ends = [vertex for vertex in face if spot_of[vertex] == target]
            for vertex in face:
                if spot_of[vertex] == source and ends:
                    partners[vertex] = ends[0]
            candidates.update(ends)

        def closest(vertex):
            if not coordinates:
                return min(candidates)
            return min(candidates, key=lambda other: math.dist(coordinates[vertex], coordinates[other]))

        for number in removed:
            for vertex in faces[number]:
                if spot_of[vertex] != source:
                    around[spot_of[vertex]].discard(number)
            faces[number] = None
        for number in moved:
            face = faces[number]
            for i, vertex in enumerate(face):
                if spot_of[vertex] == source:
                    face[i] = partners.get(vertex, None)
                    if face[i] is None:
                        face[i] = closest(vertex)
            around[target].add(number)
        around[source] = set()
        add(target, quadrics[source])
        version[source] += 1
        version[target] += 1
        neighbours = {spot_of[vertex] for number in around[target] for vertex in faces[number]}
        neighbours.discard(target)
        for other in neighbours:
            offer(target, other)

    used = {}
    result = [used.setdefault(vertex, len(used)) for face in faces if face for vertex in face]
    return {name: [values[vertex] for vertex in used] for name, values in columns.items()}, result
