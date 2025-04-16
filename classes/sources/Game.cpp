#include "Game.hpp"

Game::Game(){
    _sdlWrapper = std::make_unique<SdlWrapper>(1024,728);
    _sdlWrapper->init_window();   
}


void Game::compute_centroid(vecShrTile& t, int nbCol, int nbLines){
    int16_t rayHexagone = _sdlWrapper->get_ray_hexa();
    uint screenWidth = _sdlWrapper->get_screen_width();
    uint screenHeight = _sdlWrapper->get_screen_height();

    int16_t xDisplacement = rayHexagone*cos(M_PI/6);
    int16_t yTopVertex = rayHexagone*sqrt(3)/2;
    int16_t ySideVertex = rayHexagone*sin(M_PI/6)*sqrt(3)/2;
    int16_t yDisplacementHexa = yTopVertex + ySideVertex;

    int16_t maxTerrainWidth = nbCol * (xDisplacement*2) + xDisplacement;
    int16_t maxTerrainHeight = nbLines * yDisplacementHexa + (yTopVertex-ySideVertex);

    i16Point offsetCenterWindow = {static_cast<int16_t>((screenWidth-maxTerrainWidth)/2),static_cast<int16_t>((screenHeight-maxTerrainHeight)/2)};

    // Draw the terrain in argument
    int col = 0;
    int lines = 0;
    std::for_each(t.begin(),t.end(),
        [this, &col, &lines, nbLines, nbCol, xDisplacement, yTopVertex, yDisplacementHexa, offsetCenterWindow](shrTile t){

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


shrTile Game::make_tile(ColorEnum color, i16Point numGrid){
    return std::make_shared<Tile>(color, numGrid);
}

void Game::get_terrain(vecShrTile& t){
    t = {
        make_tile(EMPTY, {0,0}),
        make_tile(EMPTY, {1,0}),
        make_tile(EMPTY, {2,0}),
        make_tile(EMPTY, {3,0}),
        make_tile(EMPTY, {4,0}),
        make_tile(EMPTY, {5,0}),
        make_tile(EMPTY, {6,0}),
        
        make_tile(EMPTY, {0,1}),
        make_tile(PLAYER_NO_CONNECTED, {1,1}),
        make_tile(PLAYER_NO_CONNECTED, {2,1}),
        make_tile(PLAYER_CONNECTED, {3,1}),
        make_tile(PLAYER_CONNECTED, {4,1}),
        make_tile(PLAYER_CONNECTED, {5,1}),
        make_tile(EMPTY, {6,1}),
    
        make_tile(EMPTY, {0,2}),
        make_tile(PLAYER_NO_CONNECTED, {1,2}),
        make_tile(EMPTY, {2,2}),
        make_tile(EMPTY, {3,2}),
        make_tile(PLAYER_CONNECTED, {4,2}),
        make_tile(PLAYER_CONNECTED, {5,2}),
        make_tile(EMPTY, {6,2}),
    
        make_tile(EMPTY, {0,3}),
        make_tile(PLAYER_CONNECTED, {1,3}),
        make_tile(PLAYER_CONNECTED, {2,3}),
        make_tile(EMPTY, {3,3}),
        make_tile(PLAYER_CONNECTED, {4,3}),
        make_tile(PLAYER_CONNECTED, {5,3}),
        make_tile(EMPTY, {6,3}),
    
        make_tile(EMPTY, {0,4}),
        make_tile(EMPTY, {1,4}),
        make_tile(PLAYER_CONNECTED, {2,4}),
        make_tile(PLAYER_CONNECTED, {3,4}),
        make_tile(PLAYER_CONNECTED, {4,4}),
        make_tile(PLAYER_CONNECTED, {5,4}),
        make_tile(EMPTY, {6,4}),
    
        make_tile(EMPTY, {0,5}),
        make_tile(EMPTY, {1,5}),
        make_tile(EMPTY, {2,5}),
        make_tile(EMPTY, {3,5}),
        make_tile(EMPTY, {4,5}),
        make_tile(EMPTY, {5,5}),
        make_tile(EMPTY, {6,5})
    };
    
    _widthGrid = 7;
    _heightGrid = 6;
}


int Game::get_index_click(vecShrTile& terrain, iPoint click, int nbCol, int nbLines){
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

        i16Point offsetCenterWindow = {static_cast<int16_t>((screenWidth-maxTerrainWidth)/2),static_cast<int16_t>((screenHeight-maxTerrainHeight)/2)};
        i16Point clickWorldSpace = {static_cast<int16_t>(click.x + -1 * offsetCenterWindow.x), static_cast<int16_t>(click.y + -1 * offsetCenterWindow.y)};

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
        vecShrTile neighbors = get_6_neighbours(terrain, qDivX, qDivY);

        i16Point centroid = terrain[qDivX + qDivY * nbCol]->get_centroid();
        float nearestCentroid = std::sqrt(std::pow(click.x-centroid.x,2)+std::pow(click.y - centroid.y,2));
        i16Point nearestIndex = terrain[qDivX + qDivY * nbCol]->get_index_grid();

        for(vecShrTile::iterator it = neighbors.begin(); it!=neighbors.end(); ++it){
            i16Point centroid = (*it)->get_centroid();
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

    return NO_CLICK;
}


vecShrTile Game::get_6_neighbours(vecShrTile& terrain, int numCol, int numLines){
    vecShrTile neighbours; // Start the one at South East then anti clockwise
    neighbours.reserve(6);
    shrTile emptyTile = make_tile(EMPTY, {-1,-1});

    if(numLines%2 == 1){
        neighbours.push_back((numCol >= _widthGrid-1 || numLines >= _heightGrid-1)?emptyTile:(terrain[numCol+1 + (numLines+1)*_widthGrid]));
        neighbours.push_back((numCol >= _widthGrid-1)?emptyTile:(terrain[numCol+1 + numLines*_widthGrid]));
        neighbours.push_back((numCol >= _widthGrid-1 || numLines <= 0)?emptyTile:(terrain[numCol+1 + (numLines-1)*_widthGrid]));
        neighbours.push_back((numLines <= 0)?emptyTile:(terrain[numCol + (numLines-1)*_widthGrid]));
        neighbours.push_back((numCol <= 0)?emptyTile:(terrain[numCol-1 + numLines*_widthGrid]));
        neighbours.push_back((numLines >= _heightGrid-1)?emptyTile:(terrain[numCol + (numLines+1)*_widthGrid]));
    } else {
        neighbours.push_back((numLines >= _heightGrid-1)?emptyTile:(terrain[numCol + (numLines+1)*_widthGrid]));
        neighbours.push_back((numCol >= _widthGrid-1)?emptyTile:(terrain[numCol+1 + numLines*_widthGrid]));
        neighbours.push_back((numLines <= 0)?emptyTile:(terrain[numCol + (numLines-1)*_widthGrid]));
        neighbours.push_back((numCol <= 0 || numLines <= 0)?emptyTile:(terrain[numCol-1 + (numLines-1)*_widthGrid]));
        neighbours.push_back((numCol <= 0)?emptyTile:(terrain[numCol-1 + numLines*_widthGrid]));
        neighbours.push_back((numLines >= _heightGrid-1 || numCol <= 0)?emptyTile:(terrain[numCol-1 + (numLines+1)*_widthGrid]));
    }

    if(neighbours.size() != 6)
        std::cerr << "SdlWrapper::get_6_neighbours : The number of neighbours isn't equal to 6" << std::endl;
    
    return neighbours;
}


void Game::draw_terrain(vecShrTile& terrain, int nbCol, int nbLines, bool drawBackground){
    // Draw the terrain in argument
    int ite = -1;

    std::for_each(terrain.begin(), terrain.end(),
        [this, nbLines, nbCol, &terrain, drawBackground, &ite](shrTile tile){
            ++ite;
            if(tile->get_color() != EMPTY){
                // Check 6-neighbours
                vecShrTile neighbours = get_6_neighbours(terrain, tile->get_num_col(), tile->get_num_lines());
                
                i16Point centroid = tile->get_centroid();
                ColorEnum color = (drawBackground)?MUD:tile->get_color();

                // If tile clicked -> highlight
                bool tileClicked = tile->get_highlight();
                if(tileClicked && !drawBackground){
                    _sdlWrapper->draw_poly(
                        centroid,
                        color, 255,
                        neighbours,
                        TILE_HIGHLIGHT
                    );

                    tile->set_highlight(false);
                }
                
                // Clear click memory for the next game loop occurrence
                tile->set_already_seen_gl(false);
                
                // Draw the tile
                _sdlWrapper->draw_poly(
                    centroid,
                    color, 255,
                    neighbours,
                    drawBackground?TILE_BACKGROUND:(tileClicked?TILE_SHRINK:TILE_NORMAL)
                );
            }
        }
    );
}


vecShrTile Game::compute_related_neighbours(vecShrTile& terrain, int target){
    vecShrTile candidates;
    vecShrTile related;
    vecShrTile validated;

    validated.push_back(terrain[target]);
    ColorEnum targetColor = terrain[target]->get_color();
    terrain[target]->set_already_seen_gl(true);

    while(validated.size() != 0){
        while(validated.size() != 0){
            shrTile relatedTile = validated.back();
            validated.pop_back();
            
            i16Point vIndex = relatedTile->get_index_grid();
            vecShrTile neighbours = get_6_neighbours(terrain, vIndex.x, vIndex.y);

            if(neighbours.size() != 0){
                for(vecShrTile::iterator it = neighbours.begin(); it != neighbours.end(); ++it){
                    shrTile neighbour = *it;
                    
                    if(!neighbour->get_already_seen_gl()){
                        neighbour->set_already_seen_gl(true);
                        candidates.push_back(neighbour);
                    }
                }
            }

            related.push_back(relatedTile);
        }

        while(candidates.size() != 0){
            shrTile candidatesTile = candidates.back();
            candidates.pop_back();

            if(candidatesTile->get_color() == targetColor){
                validated.push_back(candidatesTile);
            }
        }
    }

    return related;
}


void Game::make_highlight(vecShrTile relatedNeighbours){
    std::for_each(relatedNeighbours.begin(), relatedNeighbours.end(),
        [](shrTile tile){
            tile->set_highlight(true);
        }
    );
}


void Game::run_game_loop(){
    // Get the terrain from the map loader
    shrTerrain terrain;
    // get_terrain(terrain);
    terrain = MapLoader::load_map("./maps/test_map_0.txt");
    // TOD think about changing the way this is done
    _widthGrid = terrain->front()->get_num_col();
    _heightGrid = terrain->front()->get_num_lines();

    while(_gameLoop){
        // Compute the centroid (dependency of the zoom from the SdlWrapper)
        compute_centroid(*terrain, _widthGrid, _heightGrid);
            
        // Process the inputs with the SDL wrapper
        RtnInputs rtn = _sdlWrapper->process_input();
        _gameLoop = rtn.gameLoopRun;

        // Process the click from a mouse
        int index = get_index_click(*terrain, rtn.click, _widthGrid, _heightGrid);

        // If a click has happend => update click memory
        if(index != NO_CLICK)
            _indexClicked = index;

        // Launch the compute of related neighbours on the clicked tile
        if(_indexClicked >= 0 && (*terrain)[_indexClicked]->get_color() != EMPTY){
            vecShrTile relatedNeighbours = compute_related_neighbours(*terrain, _indexClicked);
            make_highlight(relatedNeighbours);
        }

        // Clear the renderer with the color of the ocean
        _sdlWrapper->clear_renderer(EMPTY);

        // Draw the terrain
        //draw_terrain(terrain, _widthGrid, _heightGrid, true);  // Background (Mud)
        draw_terrain(*terrain, _widthGrid, _heightGrid, false); // Foreground (with colors)
        
        // Update the renderer
        _sdlWrapper->update_renderer();
    }
}

Game::~Game(){}