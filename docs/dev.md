# Dev documentation

## Few words

1. Include headers need only the filename and not the full path because a path to command in [CMakeLists.txt](./../CMakeLists.txt) has already defined the path to `classes/headers/`.

    Example in [konkr.cpp](./../konkr.cpp) :

    ``` cpp
    #include "Game.hpp"
    ```

2. You need to create absolutly a header file for cmake to work.

