import pokelib
from example_world import create_game

game = create_game(language="en")
text = game.localization
for language in text.languages():
    text.language = language
    print(language, text.language_name(language), text.text("species.pikachu"), text.text("move.thunderbolt"))
print(text.text("no.such.key"))
