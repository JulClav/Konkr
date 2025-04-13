#include "Game.hpp"

Game::Game(){
    _sdlWrapper = std::make_unique<SdlWrapper>(1024,728);
    _sdlWrapper->init_window();   
}


void Game::compute_centroid(std::vector<std::shared_ptr<Tile>>& t, int nbCol, int nbLines){
    int16_t rayHexagone = _sdlWrapper->get_ray_hexa();
    uint screenWidth = _sdlWrapper->get_screen_width();
    uint screenHeight = _sdlWrapper->get_screen_height();

    int16_t xDisplacement = rayHexagone*cos(M_PI/6);
    int16_t yTopVertex = rayHexagone*sqrt(3)/2;
    int16_t ySideVertex = rayHexagone*sin(M_PI/6)*sqrt(3)/2;
    int16_t yDisplacementHexa = yTopVertex + ySideVertex;

    int16_t maxTerrainWidth = nbCol * (xDisplacement*2) + xDisplacement;
    int16_t maxTerrainHeight = nbLines * yDisplacementHexa + (yTopVertex-ySideVertex);

    Point<int16_t> offsetCenterWindow = {static_cast<int16_t>((screenWidth-maxTerrainWidth)/2),static_cast<int16_t>((screenHeight-maxTerrainHeight)/2)};

    // Draw the terrain in argument
    int col = 0;
    int lines = 0;
    std::for_each(t.begin(),t.end(),
        [this, &col, &lines, nbLines, nbCol, xDisplacement, yTopVertex, yDisplacementHexa, offsetCenterWindow](std::shared_ptr<Tile> t){

            int16_t offset = 0;

            if(lines%2)
                offset = xDisplacement;
            
            t->set_centroid({
                static_cast<int16_t>(xDisplacement*(1+2*col) + offset + offsetCenterWindow.x),
                static_cast<int16_t>(yTopVertex + yDisplacementHexa*lines + offsetCenterWindow.y)
            });

            t->set_num_grid(col,lines);

            col++;
            if(col == nbCol){
                col = 0;
                lines +=1;
            }
        }
    );
}


std::shared_ptr<Tile> Game::make_tile(Point<int16_t> centroid, ColorEnum color, int8_t strenght, Point<int16_t> numGrid){
    return std::make_shared<Tile>(centroid, color, strenght, numGrid);
}


void Game::get_terrain(std::vector<std::shared_ptr<Tile>>& t, int* width, int* height){
    t = {
        make_tile({0,0}, EMPTY, -1, {0,0}),
        make_tile({0,0}, EMPTY, -1, {1,0}),
        make_tile({0,0}, EMPTY, -1, {2,0}),
        make_tile({0,0}, EMPTY, -1, {3,0}),
        make_tile({0,0}, EMPTY, -1, {4,0}),
        make_tile({0,0}, EMPTY, -1, {5,0}),
        make_tile({0,0}, EMPTY, -1, {6,0}),
        
        make_tile({0,0}, EMPTY, -1, {0,1}),
        make_tile({0,0}, PLAYER_NO_CONNECTED, -1, {1,1}),
        make_tile({0,0}, PLAYER_NO_CONNECTED, -1, {2,1}),
        make_tile({0,0}, PLAYER_CONNECTED, -1, {3,1}),
        make_tile({0,0}, PLAYER_CONNECTED, -1, {4,1}),
        make_tile({0,0}, PLAYER_CONNECTED, -1, {5,1}),
        make_tile({0,0}, EMPTY, -1, {6,1}),
    
        make_tile({0,0}, EMPTY, -1, {0,2}),
        make_tile({0,0}, PLAYER_NO_CONNECTED, -1, {1,2}),
        make_tile({0,0}, EMPTY, -1, {2,2}),
        make_tile({0,0}, EMPTY, -1, {3,2}),
        make_tile({0,0}, PLAYER_CONNECTED, -1, {4,2}),
        make_tile({0,0}, PLAYER_CONNECTED, -1, {5,2}),
        make_tile({0,0}, EMPTY, -1, {6,2}),
    
        make_tile({0,0}, EMPTY, -1, {0,3}),
        make_tile({0,0}, PLAYER_CONNECTED, -1, {1,3}),
        make_tile({0,0}, PLAYER_CONNECTED, -1, {2,3}),
        make_tile({0,0}, EMPTY, -1, {3,3}),
        make_tile({0,0}, PLAYER_CONNECTED, -1, {4,3}),
        make_tile({0,0}, PLAYER_CONNECTED, -1, {5,3}),
        make_tile({0,0}, EMPTY, -1, {6,3}),
    
        make_tile({0,0}, EMPTY, -1, {0,4}),
        make_tile({0,0}, EMPTY, -1, {1,4}),
        make_tile({0,0}, PLAYER_CONNECTED, -1, {2,4}),
        make_tile({0,0}, PLAYER_CONNECTED, -1, {3,4}),
        make_tile({0,0}, PLAYER_CONNECTED, -1, {4,4}),
        make_tile({0,0}, PLAYER_CONNECTED, -1, {5,4}),
        make_tile({0,0}, EMPTY, -1, {6,4}),
    
        make_tile({0,0}, EMPTY, -1, {0,5}),
        make_tile({0,0}, EMPTY, -1, {1,5}),
        make_tile({0,0}, EMPTY, -1, {2,5}),
        make_tile({0,0}, EMPTY, -1, {3,5}),
        make_tile({0,0}, EMPTY, -1, {4,5}),
        make_tile({0,0}, EMPTY, -1, {5,5}),
        make_tile({0,0}, EMPTY, -1, {6,5})
    };
    
    *width = 7;
    *height = 6;
}


int Game::get_index_click(std::vector<std::shared_ptr<Tile>>& terrain, Point<int> click, int nbCol, int nbLines){
    if(!(click.x == click.y && click.x == -1)){ // Test if the user has maded a click
        int16_t rayHexagone = _sdlWrapper->get_ray_hexa();

        uint screenWidth = _sdlWrapper->get_screen_width();
        uint screenHeight = _sdlWrapper->get_screen_height();

        int16_t xDisplacement = rayHexagone*cos(M_PI/6);
        int16_t yTopVertex = rayHexagone*sqrt(3)/2;
        int16_t ySideVertex = rayHexagone*sin(M_PI/6)*sqrt(3)/2;
        int16_t yDisplacementHexa = yTopVertex + ySideVertex;

        int16_t maxTerrainWidth = nbCol * (xDisplacement*2) + xDisplacement;
        int16_t maxTerrainHeight = nbLines * yDisplacementHexa + (yTopVertex-ySideVertex);

        Point<int16_t> offsetCenterWindow = {static_cast<int16_t>((screenWidth-maxTerrainWidth)/2),static_cast<int16_t>((screenHeight-maxTerrainHeight)/2)};
        Point<int16_t> clickWorldSpace = {static_cast<int16_t>(click.x + -1 * offsetCenterWindow.x), static_cast<int16_t>(click.y + -1 * offsetCenterWindow.y)};

        int16_t diameterHexa = xDisplacement * 2;
        int qDivY = clickWorldSpace.y / yDisplacementHexa;
        
        
        // Test if we are outside the board in the y coordinate
        if((clickWorldSpace.y < 0) || (clickWorldSpace.y > maxTerrainHeight))
            return EMPTY_CLICK;

        // Test if we are inside the board but detect outside because of the unalignement of the hexagons
        if(clickWorldSpace.y <= maxTerrainHeight && clickWorldSpace.y >= maxTerrainHeight-(yTopVertex-ySideVertex))
            qDivY -=1;

        int offset = 0;
        if(qDivY%2)
            offset = xDisplacement;

        int qDivX = (clickWorldSpace.x - offset)/ diameterHexa;

        // Test if we are outside the board in the x coordinate
        if((clickWorldSpace.x < offset) || (clickWorldSpace.x > maxTerrainWidth-(xDisplacement-offset)))
            return EMPTY_CLICK;

        // Test what is the nearest centroid of the 6 neighbours and the one computed
        std::vector<std::shared_ptr<Tile>> neighbors = get_6_neighbours(terrain,nbCol,nbLines,qDivX,qDivY);

        Point<int16_t> centroid = terrain[qDivX + qDivY * nbCol]->get_centroid();
        float nearestCentroid = std::sqrt(std::pow(click.x-centroid.x,2)+std::pow(click.y - centroid.y,2));
        Point<int16_t> nearestIndex = terrain[qDivX + qDivY * nbCol]->get_index_grid();

        for(std::vector<std::shared_ptr<Tile>>::iterator it = neighbors.begin(); it!=neighbors.end(); ++it){
            Point<int16_t> centroid = (*it)->get_centroid();
            if(centroid.x != -1 && centroid.y != -1){
                int16_t xCentroid = click.x-centroid.x;
                int16_t yCentroid = click.y-centroid.y;
                float lengthNeighbour = std::sqrt(std::pow(xCentroid,2)+std::pow(yCentroid,2));
                if(lengthNeighbour < nearestCentroid){
                    nearestCentroid = lengthNeighbour;
                    nearestIndex = (*it)->get_index_grid();
                }
            }
        }

        // Test if we are in the surrounding empty tile of the grid
        if(nearestIndex.x == 0 || nearestIndex.x == nbCol-1 || nearestIndex.y == 0 || nearestIndex.y == nbLines-1)
            return EMPTY_CLICK;
        
        // Return the index of the hexagon clicked for the 1D vector
        return nearestIndex.x + nearestIndex.y * nbCol;
    }

    return INT_MIN;
}


std::vector<std::shared_ptr<Tile>> Game::get_6_neighbours(std::vector<std::shared_ptr<Tile>>& terrain, int nbColGrid, int nbLinesGrid, int numCol, int numLines){
    std::vector<std::shared_ptr<Tile>> neighbours; // Start the one at South East then anti clockwise
    neighbours.reserve(6);
    std::shared_ptr<Tile> emptyTile = make_tile({-1,-1},EMPTY,-1,{-1,-1});

    if(numLines%2 == 1){
        neighbours.push_back((numCol >= nbColGrid-1 || numLines >= nbLinesGrid-1)?emptyTile:(terrain[numCol+1 + (numLines+1)*nbColGrid]));
        neighbours.push_back((numCol >= nbColGrid-1)?emptyTile:(terrain[numCol+1 + numLines*nbColGrid]));
        neighbours.push_back((numCol >= nbColGrid-1 || numLines <= 0)?emptyTile:(terrain[numCol+1 + (numLines-1)*nbColGrid]));
        neighbours.push_back((numLines <= 0)?emptyTile:(terrain[numCol + (numLines-1)*nbColGrid]));
        neighbours.push_back((numCol <= 0)?emptyTile:(terrain[numCol-1 + numLines*nbColGrid]));
        neighbours.push_back((numLines >= nbLinesGrid-1)?emptyTile:(terrain[numCol + (numLines+1)*nbColGrid]));
    } else {
        neighbours.push_back((numLines >= nbLinesGrid-1)?emptyTile:(terrain[numCol + (numLines+1)*nbColGrid]));
        neighbours.push_back((numCol >= nbColGrid-1)?emptyTile:(terrain[numCol+1 + numLines*nbColGrid]));
        neighbours.push_back((numLines <= 0)?emptyTile:(terrain[numCol + (numLines-1)*nbColGrid]));
        neighbours.push_back((numCol <= 0 || numLines <= 0)?emptyTile:(terrain[numCol-1 + (numLines-1)*nbColGrid]));
        neighbours.push_back((numCol <= 0)?emptyTile:(terrain[numCol-1 + numLines*nbColGrid]));
        neighbours.push_back((numLines >= nbLinesGrid-1 || numCol <= 0)?emptyTile:(terrain[numCol-1 + (numLines+1)*nbColGrid]));
    }

    if(neighbours.size() != 6)
        std::cerr<< "SdlWrapper::get_6_neighbours : The number of neighbours isn't equal to 6" << std::endl;
    
    return neighbours;
}


void Game::draw_terrain(std::vector<std::shared_ptr<Tile>>& terrain, int nbCol, int nbLines, bool drawBackground, int clickIndex){
    // Draw the terrain in argument
    int ite = -1;

    std::for_each(terrain.begin(),terrain.end(),
        [this, nbLines, nbCol, &terrain, drawBackground, &ite, clickIndex](std::shared_ptr<Tile> t){
            ++ite;
            if(t->get_color() != EMPTY){
                // Check 6-neighbours
                std::vector<std::shared_ptr<Tile>> neighbours = get_6_neighbours(terrain, nbCol, nbLines, t->get_num_col(), t->get_num_lines());
                
                Point<int16_t> centroid = t->get_centroid();
                ColorEnum color = (drawBackground)?MUD:t->get_color();
                
                bool tileClicked = false;
                if(clickIndex > -1 && ite == clickIndex){
                    tileClicked = true;
                }

                // If tile clicked -> highlight
                if(tileClicked && !drawBackground)
                    _sdlWrapper->draw_poly(
                        centroid.x,
                        centroid.y,
                        HIGHLIGHT, 255,
                        neighbours,
                        drawBackground,
                        false
                    );
                
                // Draw the tile
                _sdlWrapper->draw_poly(
                    centroid.x,
                    centroid.y,
                    color, 255,
                    neighbours,
                    drawBackground,
                    tileClicked && !drawBackground
                );
            }
        }
    );
}


void Game::run_game_loop(){
    // Get the terrain from the map loader
    int width, height;
    std::vector<std::shared_ptr<Tile>> terrain;
    get_terrain(terrain, &width, &height);

    while(_gameLoop){
        // Compute the centroid (dependency of the zoom from the SdlWrapper)
        compute_centroid(terrain,width,height);
            
        // Process the inputs with the SDL wrapper
        RtnInputs rtn = _sdlWrapper->process_input();
        _gameLoop = rtn.gameLoopRun;

        // Process the click from a mouse
        int index = get_index_click(terrain, rtn.click, width, height);
        if(index != NO_CLICK){
            _indexClicked = index;
        }

        // Clear the renderer with the color of the ocean
        _sdlWrapper->clear_renderer(EMPTY);

        // Draw the terrain
        draw_terrain(terrain, width, height, true, _indexClicked);  // Background (Mud)
        draw_terrain(terrain, width, height, false, _indexClicked); // Foreground (with colors from the players)
        
        // Update the renderer
        _sdlWrapper->update_renderer();
    }
}