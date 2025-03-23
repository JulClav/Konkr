# KONKR.io in C++

## Members

- Audric Bonneau CMI-IIRVIJ 4eme année
- Julien Clavel M1-SIRIS

## Prerequisites (cmd for ubuntu)

1. SDL2 -> `sudo apt-get install libsdl2-2.0-0`
2. SDL2_gfx -> `sudo apt install libsdl2-gfx-dev`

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

## Dev

Go see the [dev doc](./docs/dev.md).
