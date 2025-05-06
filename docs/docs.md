@mainpage

# Projet KONKR structure

## Architecture

The following part will enunciate the main structure of the project and implementation choice. The project is a replication in C++ of the web game `konkr` (that you can visit [on this page](https://www.konkr.io/)) and takes place within the module of [Advanced programing](https://mathinfo.unistra.fr/formations/master/master-informatique/odf-parcours-sciences-des-donnees-et-systemes-complexes-sdsc-PR896-18105/odf-cours-EN1110-18105-PR896/), at the university of Strasbourg for the first year of master degree in computer sciences.

All methods and variables are in different classes that are made for different purposes. The main class of the project is `Game`. An object of this class is instantiated in the main function in `konkr.cpp`.

`Game` handles all the logic of the game loop and makes calls to other classes to help her to render and to make the project work. For instance, we have the `SdlWrapper` class that encapsulate all SDL2 calls and the SDL2 renderer. This wrapper depends in 4 classes that have the role of Helper, which are :

- `TextureHelper`, help to load and render all png images in the `assets/` directory.
- `PolyHelper` for all drawing and rendering for the hexagonal landscape.
- `HudHelper` that renders and maintains all HUDs of the game. HUDs are defined in `Hud`.hpp file, based on the `FakeHud` class.
- `FontHelper` inspired by the Hershey font that helps to display text messages.
Some of the classes above may depend on another class of the same list like `HudHelper` that uses `FontHelper`.

`Game` also needs to manage the state of the landscape and tiles it contains. A tile is defined by the `Tile class` and may have a unit on it. The logic behind the system of units is thanks to the `Unit` class. She implements the general behaviour of a unit. Other classes like `UnitCity` or `UnitSubjects` derive from `Unit` and each one has different specificities, based on the unit behaviour they implement. Is strictly the same logic behind `Tile` and all classes that depend on it. They are defined in `Tiles`.

For the creation of a game terrain, the game loads an ASCII file containing all the information we need. This part is entrusted to the `MapLoader` class and `TFactory` class (stands for Tile Factory). The first load the ASCII file and use the second one to create all tiles.

## What we have implemented

- Turn by turn gameplay with a button to pass a turn. Each player has a color. The current player can be seen in the status drawer hud.
- A multiplayer version with at least 2 players and all bandits' behaviours are handled with aleatory.
- All money system : income at the beginning of each turn ; pay to each unit on a land if connected to a city hall ; revolt of a unit if he doesn't receive his pay ; upkeep of each unit subtracting at the income of a city ; two or more cities can be link ; revolt of a unit if his path to any city is cut.
- Tiles can be connected or unconnected to a territory and so may not count in the income of a city.
- The defense, attack and promotion system. Strongholds are marked with a shield on the tile.
- SDL2 rendering.
- Drag and drop deplacement and shopping.
- Basic animation of troops.
- Visual feedback for the player.

## What we didn't have implemented

- Rewind system

## What we would like to add

- Map editor
- Menu
- More visual feedback for strongholds
- Sound feedback

## Credits

- Allen Vincent Hershey for the font.
- Sprites by Michal Bureš on [konkr.io](https://www.konkr.io/), inspired by (Sean O’Connor’s `Slay`)[https://www.windowsgames.co.uk/slay.html] game.
- All source code has been written [Julien Clavel](https://git.unistra.fr/j.clavel) and [Audric Bonneau](https://gitlab.unistra.fr/audric.bonneau).
