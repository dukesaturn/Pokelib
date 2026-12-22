#!/usr/bin/env python3
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]

OPTIONAL_REFS = {
    "MapData": {
        "building_covering": "BuildingPlacement", "building_with_door_at": "BuildingPlacement",
        "event_at": "EventPlacement", "exit_at": "MapExit", "find_trainer": "TrainerPlacement",
        "pickup_at": "PickupPlacement", "talker_at": "TalkerPlacement", "trainer_at": "TrainerPlacement",
    },
    "WorldConfig": {"find_fly_point": "FlyPoint", "find_period": "TimePeriod", "find_tile": "TileData"},
    "BattleConfig": {"find_terrain": "TerrainData", "find_weather": "WeatherData"},
    "DataRepository": {
        "find_ability": "AbilityData", "find_building": "BuildingData", "find_growth_rate": "GrowthRate",
        "find_item": "ItemData", "find_map": "MapData", "find_move": "MoveData", "find_nature": "Nature",
        "find_quest": "QuestData", "find_shop": "ShopData", "find_species": "SpeciesData",
        "find_species_by_dex": "SpeciesData", "find_trainer": "TrainerData",
    },
    "Pokemon": {"transform_state": "TransformState"},
    "PcStorage": {"at": "Pokemon", "withdraw": "Pokemon"},
    "DayCare": {"egg": "Pokemon"},
    "EncounterService": {"fish": "Pokemon", "on_step": "Pokemon", "roll": "Pokemon"},
    "ShopService": {"shop_here": "ShopData"},
    "WorldService": {"current_building": "BuildingData"},
}

PLAIN = {
    "Pokemon": {"base_species": "SpeciesData", "nature": "Nature", "species": "SpeciesData"},
    "Battle": {"player": "Player"},
    "EventContext": {"game": "GameContext", "player": "Player"},
    "DescriptiveContext": {"events": "DescriptiveEventService", "game": "GameContext", "player": "Player"},
    "BattleAIRegistry": {"create": "NativeBattleAI", "create_controller": "NativeBattleController"},
}


def patch(text):
    out = []
    current = None
    pending_property = False
    for line in text.splitlines():
        match = re.match(r"class (\w+)", line)
        if match:
            current = match.group(1)
        stripped = line.strip()
        fn = re.match(r"\s+def (\w+)\(.*\) -> typing\.Any:$", line)
        if fn and current:
            name = fn.group(1)
            if name in OPTIONAL_REFS.get(current, {}):
                line = line.replace("-> typing.Any:", f"-> {OPTIONAL_REFS[current][name]} | None:")
            elif name in PLAIN.get(current, {}):
                line = line.replace("-> typing.Any:", f"-> {PLAIN[current][name]}:")
        out.append(line)
    return "\n".join(out) + "\n"


def main():
    python = os.environ.get("PYTHON", str(ROOT / "porting/Python/.venv/bin/python"))
    package = os.environ.get("PYTHON_PACKAGE_DIR", str(ROOT / "porting/Python/build/Release/python"))
    with tempfile.TemporaryDirectory() as out:
        env = dict(os.environ, PYTHONPATH=package)
        subprocess.run([python, "-m", "pybind11_stubgen", "pokelib._native", "-o", out], check=True, env=env)
        stub = Path(out) / "pokelib" / "_native.pyi"
        target = ROOT / "porting/Python/pokelib/_native.pyi"
        target.write_text(patch(stub.read_text(encoding="utf-8")), encoding="utf-8")
    print(f"updated {target.relative_to(ROOT)}")


if __name__ == "__main__":
    sys.exit(main())
