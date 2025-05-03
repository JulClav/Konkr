# Dev documentation

1. Include headers need only the filename and not the full path because of a command in [CMakeLists.txt](./../CMakeLists.txt) has already defined the path to `classes/headers/`.

    Example in [konkr.cpp](./../konkr.cpp) :

    ``` cpp
    #include "Game.hpp"
    ```

2. You need to create absolutly a header file for cmake to work and need to register it in [CMakeLists.txt](./../CMakeLists.txt).
