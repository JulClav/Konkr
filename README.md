# KONKR.io in C++

## Members

- Audric Bonneau CMI-IIRVIJ 4eme année
- Julien Clavel M1-SIRIS

## Prerequisites (cmd for ubuntu)

1. SDL2 -> `sudo apt-get install libsdl2-2.0-0`
2. SDL2_gfx -> `sudo apt install libsdl2-gfx-dev`
3. Doxigen -> `sudo apt install doxygen`

## Links

- [SDL2 tutorial by lazyfoo](https://lazyfoo.net/tutorials/SDL/)
- [Doc SDL2](https://wiki.libsdl.org/SDL2/FrontPage)
- [Git](https://gitlab.unistra.fr/audric.bonneau/konkr_cpp)
- [Gdoc](https://docs.google.com/document/d/1MndiDw7qi1q5emS7RRFKY87t4u1-Ko8XP__oSCNcH5I/edit?usp=sharing)
- [Canva](https://www.canva.com/design/DAGhnOtuIFk/-grmCGiyUq3OmkRTTpwwxA/edit)

## How to start the project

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

## Generate the documentation with Doxygen

1. Verify that the option of doxygen documentation at the [25th line of CMakeLists.txt](./CMakeLists.txt) is turn ON (`option(BUILD_DOC "Doxygen documentation" ON)`).
2. Then build the project like usual in the `build/` directory with cmake. [(go here if you forget the commands)](#how-to-start-the-project)
3. Generate the documentation with the following command :

    ``` bash
    cmake --build . --target doc_doxygen
    ```

## Dev

Go see the [dev doc](./docs/dev.md).
