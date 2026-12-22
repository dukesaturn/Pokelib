from pathlib import Path

import pokelib

EXAMPLE_WORLD = Path(__file__).resolve().parents[3] / "tests" / "data"


def create_game(**options):
    if options.get("data_override_directory") is None:
        options["data_override_directory"] = EXAMPLE_WORLD
    return pokelib.create_game_context(**options)
