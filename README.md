# KONKR.io in C++

## Members

- Audric Bonneau CMI-IIRVIJ 4eme année
- Julien Clavel M1-SIRIS

## Prerequisites (cmd for ubuntu)

1. SDL2 -> `sudo apt-get install libsdl2-2.0-0`
2. SDL2_gfx -> `sudo apt install libsdl2-gfx-dev`
3. SDL2_image -> `sudo apt-get install libsdl2-image-dev`
4. Doxigen -> `sudo apt install doxygen`

## Links

- [SDL2 tutorial by lazyfoo](https://lazyfoo.net/tutorials/SDL/)
- [Doc SDL2](https://wiki.libsdl.org/SDL2/FrontPage)
- [Git](https://gitlab.unistra.fr/audric.bonneau/konkr_cpp)
- [Gdoc](https://docs.google.com/document/d/1MndiDw7qi1q5emS7RRFKY87t4u1-Ko8XP__oSCNcH5I/edit?usp=sharing)
- [Canva](https://www.canva.com/design/DAGhnOtuIFk/-grmCGiyUq3OmkRTTpwwxA/edit)

## How to start the project

### Makefile

1. If you are on a system supporting apt-get Make will install SDL2 and necessary modules and build the project

    ```bash
    make
    ```

2. "make install" install project's prerequisites

3. "make build" build the project

4. "make doc" create the project's documentation

5. "make laun.hpp" launch the game

6. "make clean" delete doc, build and executable

### by hand

1. Create a build directory in the root of the project and enter in it :

    ``` bash
    mkdir build
    cd build
    ```

2. Run cmake to create a `Makefile` for build the sources :

    ``` bash
    cmake ..
    ```

3. Build the sources and execute :

    ``` bash
    make -j8
    ./konkr_cpp
    ```

4. Alternative way

    ```bash
    ./install.sh
    ./konkr_cpp
    ```

## Create your own map

The map encoding was made in order to be easy to understand and to support writer as much as possible with detailed errors. It could largely be compressed to be more compact. But this compression would largely complicate the map creation by hand, hence it won't be done unless a map editor is made.

### cookie

the first line of the file should be "3?08d:%2@U0~%M["

it's a small verification to ensure the file you try to load is a map file

it let us have specifics error report and help user understand what's wrong when bugs arise

### init infos

each info here should be writen one line after another

1. Enter the x_size of the map, valid entries : 4 to 256
2. Enter the y_size of the map, valid entries : 4 to 256
3. Enter the number of player of the map, valid entries : 2 to 4

### Grid

to write the grid you have to follow this convention:

1. on each line the number of Tiles indicated must be the same as x_size entered in init infos

2. There must be y_size lines following the first rule

3. any lines after these y_size lines will be ignored
(may be put an END_COOKIE for same reason as the starting one)

4. you can put any number of spaces on each line they'll be ignored,
practical to have a clear sight of the map you create

5. each Tile should be encoded as indicated in the Tile encoding part

### Tile Encoding

1. First a character to indicate the tile type, here is the list of tile types :

    OCEAN = 'o'
    FOREST = 'f'
    COLORLESS = 'n'
    P1 = 'a'
    P2 = 'b'
    P3 = 'c'
    P4 = 'd'

    COLORLESS is a tile with no color, corresponding to the tiles owned by no players in which bandit camp can settle.

    Notice that a tile type is systematically a lowercase character, lower case characters are reserved for tile type to help map visualisation.

2. If the tile is OCEAN or FOREST you don't need to go further the Tile is encoding is over as these tiles can't host units.

3. For any other type you should use one of the following characters to indicate which unit, or if no unit stand on the Tile:

    EMPTY = 'E',
    PEASANT = 'F',
    PIKEMAN = 'P',
    KNIGHT = 'K',
    HERO = 'H',
    CITY = 'C',
    TOWER = 'T',
    BANDIT = 'B'

    units are encoded  with upper case letters, Only 'G' is used for another purpose so you should keep in mind that encoding a tile require:
    - a lower case character to indicate tile type
    - an upper case character to indicate unit on tile if the tile can host a unit

4. Finally if the unit is a CITY you have to indicate how much coins the city hold.
    to do so you have to put the number of coins followed by a 'G'.
    for example if you want player a to have a tile with a city holding 65 coins,
    the corresponding tile should be encoded as aC65G.
    You can put spaces at your heart content

### Example and recommandations

here is an example of map file

3?08d:%2@U0~%M[
4
5
3
o     o     o     o
   a     f     b     o
o     aC65G bH    bC4G
   cC72G cT    bE    o
o     o     o     o

this map is a 4x5 map made for 3 players the weird grid following is the encoding of the Tile's grid.

The map would successfully load even without those spaces but here are a few explanations on why you should do so:

1. Separating each tile by an even number of spaces big enough for Tile encoding to be separated ensure a better vision of each Tile as single entities

2. an even number is necessary so each odd lines, once written, can be spaced with half this number at the start. this help in seeing how the heaxgonal layout will render

3. if all city start with less than 3 digits coins using an indentation of 6 spaces is enough to ensure the aboves instructions,
    if at least one city hall hold 4 digits coins you should use 8 spaces

4. To motivate you writing the map as indicated here is how this little 4x5 map would look like without any spaces :

    oooo
    afBo
    oaC65GbHo
    cPcTbEo
    oooo

5. Notice that this example is not a proper map as player 2 and 3 have no city halls

## Generate the documentation with Doxygen

1. Verify that the option of doxygen documentation at the [25th line of CMakeLists.txt](./CMakeLists.txt) is turn ON (`option(BUILD_DOC "Doxygen documentation" ON)`).
2. Then build the project like usual in the `build/` directory with cmake. [(go here if you forget the commands)](#how-to-start-the-project)
3. Generate the documentation with the following command :

    ``` bash
    cmake --build . --target doc_doxygen
    ```

## Dev

Go see the [dev doc](./docs/dev.md).
