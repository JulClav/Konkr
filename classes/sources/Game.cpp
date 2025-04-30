#include "Game.hpp"


Game::Game(){
    reset_drag_drop();
    srand(time(0));
}

Game::~Game(){}


void Game::compute_centroid(){
    int16_t rayHexagone = _sdlWrapper->get_ray_hexa();
    uint screenWidth = _sdlWrapper->get_screen_width();
    uint screenHeight = _sdlWrapper->get_screen_height();

    int16_t xDisplacement = rayHexagone*cos(M_PI/6);
    int16_t yTopVertex = rayHexagone*sqrt(3)/2;
    int16_t ySideVertex = rayHexagone*sin(M_PI/6)*sqrt(3)/2;
    int16_t yDisplacementHexa = yTopVertex + ySideVertex;

    int16_t maxTerrainWidth = _widthGrid * (xDisplacement*2) + xDisplacement;
    int16_t maxTerrainHeight = _heightGrid * yDisplacementHexa + (yTopVertex-ySideVertex);

    i16Point offsetCenterWindow = {static_cast<int16_t>((screenWidth-maxTerrainWidth)/2),static_cast<int16_t>((screenHeight-maxTerrainHeight)/2)};

    // Draw the terrain in argument
    int col = 0;
    int lines = 0;
    std::for_each(_terrain->begin(),_terrain->end(),
        [this, &col, &lines, xDisplacement, yTopVertex, yDisplacementHexa, offsetCenterWindow](shrTile tile){

            int16_t offset = 0;

            if(lines%2)
                offset = xDisplacement;
            
                tile->set_centroid({
                static_cast<int16_t>(xDisplacement*(1+2*col) + offset + offsetCenterWindow.x),
                static_cast<int16_t>(yTopVertex + yDisplacementHexa*lines + offsetCenterWindow.y)
            });

            tile->set_num_grid(col,lines);

            col++;
            if(col == _widthGrid){
                col = 0;
                lines +=1;
            }
        }
    );
}


shrTile Game::make_tile(ColorEnum color, i16Point numGrid){
    return std::make_shared<Tile>(color, numGrid);
}


template<std::integral T>
int Game::get_index_click(vec2_t<T> click, int nbCol, int nbLines){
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
        std::unique_ptr<vecShrTile> neighbours = get_6_neighbours((*_terrain)[qDivX + qDivY*_widthGrid]);

        i16Point centroid = (*_terrain)[qDivX + qDivY * nbCol]->get_centroid();
        float nearestCentroid = std::sqrt(std::pow(click.x-centroid.x,2)+std::pow(click.y - centroid.y,2));
        i16Point nearestIndex = (*_terrain)[qDivX + qDivY * nbCol]->get_index_grid();

        for(vecShrTile::iterator it = neighbours->begin(); it!=neighbours->end(); ++it){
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
        return static_cast<int>(nearestIndex.x + nearestIndex.y * nbCol);
    }

    return NO_CLICK;
}

template int Game::get_index_click<int>(vec2_t<int>, int, int);
template int Game::get_index_click<int16_t>(vec2_t<int16_t>, int, int);


std::unique_ptr<vecShrTile> Game::get_6_neighbours(const shrTile& currTile){
    i16Point index = currTile->get_index_grid();
    int numCol = index.x;
    int numLines = index.y;
    std::unique_ptr<vecShrTile> neighbours = std::make_unique<vecShrTile>(); // Start the one at South East then anti clockwise
    neighbours->reserve(6);
    shrTile emptyTile = TFactory::create_tile(TileEnum::T_OCEAN,UnitEnum::U_EMPTY,-1,_playerHelper->get_nb_players());
    TFactory::set_tile_pos(emptyTile,-1,-1,0,0);

    if(numLines%2 == 1){
        neighbours->push_back((numCol >= _widthGrid-1 || numLines >= _heightGrid-1)  ? emptyTile : ((*_terrain)[numCol+1 + (numLines+1)*_widthGrid]));
        neighbours->push_back((numCol >= _widthGrid-1)                               ? emptyTile : ((*_terrain)[numCol+1 + numLines*_widthGrid]));
        neighbours->push_back((numCol >= _widthGrid-1 || numLines <= 0)              ? emptyTile : ((*_terrain)[numCol+1 + (numLines-1)*_widthGrid]));
        neighbours->push_back((numLines <= 0)                                        ? emptyTile : ((*_terrain)[numCol + (numLines-1)*_widthGrid]));
        neighbours->push_back((numCol <= 0)                                          ? emptyTile : ((*_terrain)[numCol-1 + numLines*_widthGrid]));
        neighbours->push_back((numLines >= _heightGrid-1)                            ? emptyTile : ((*_terrain)[numCol + (numLines+1)*_widthGrid]));
    } else {
        neighbours->push_back((numLines >= _heightGrid-1)                            ? emptyTile : ((*_terrain)[numCol + (numLines+1)*_widthGrid]));
        neighbours->push_back((numCol >= _widthGrid-1)                               ? emptyTile : ((*_terrain)[numCol+1 + numLines*_widthGrid]));
        neighbours->push_back((numLines <= 0)                                        ? emptyTile : ((*_terrain)[numCol + (numLines-1)*_widthGrid]));
        neighbours->push_back((numCol <= 0 || numLines <= 0)                         ? emptyTile : ((*_terrain)[numCol-1 + (numLines-1)*_widthGrid]));
        neighbours->push_back((numCol <= 0)                                          ? emptyTile : ((*_terrain)[numCol-1 + numLines*_widthGrid]));
        neighbours->push_back((numLines >= _heightGrid-1 || numCol <= 0)             ? emptyTile : ((*_terrain)[numCol-1 + (numLines+1)*_widthGrid]));
    }

    if(neighbours->size() != 6)
        std::cerr << "SdlWrapper::get_6_neighbours : The number of neighbours isn't equal to 6" << std::endl;
    
    return std::move(neighbours);
}


void Game::draw_terrain(const std::shared_ptr<vecShrTile>& terrainToDraw, DrawType typeOfDrawingTile, DrawTypeLocation location){
    // Draw the terrain in argument
    std::for_each(terrainToDraw->begin(), terrainToDraw->end(),
        [this, typeOfDrawingTile, location](shrTile tile){
            if(tile->get_color() != EMPTY){

                if(!(typeOfDrawingTile == DRAW_HIGHLIGHT) || tile->get_highlight() == HIGHLIGHT_VALUE)
                    _sdlWrapper->draw_poly(
                        tile,
                        typeOfDrawingTile,
                        location,
                        std::move(get_6_neighbours(tile)),
                        std::move(stronghold_neighbours(tile))
                    );
            }
        }
    );
}


void Game::compute_related_neighbours(const std::shared_ptr<vecShrTile>& relatedNeighbours, const std::shared_ptr<vecShrTile>& frontier,const shrTile& target){
    std::unique_ptr<vecShrTile> candidates = std::make_unique<vecShrTile>();
    std::unique_ptr<vecShrTile> validated = std::make_unique<vecShrTile>();

    validated->push_back(target);
    ColorEnum targetColor = target->get_color();
    target->set_already_seen_gl(true);

    reset_coin_stock();
    reset_nb_bandits();
    reset_total_upkeep();

    while(validated->size() != 0){
        while(validated->size() != 0){
            shrTile relatedTile = validated->back();
            validated->pop_back();
            
            std::unique_ptr<vecShrTile> neighbours = get_6_neighbours(relatedTile);

            if(neighbours->size() != 0){
                for(vecShrTile::iterator it = neighbours->begin(); it != neighbours->end(); ++it){
                    shrTile neighbour = *it;
                    
                    if(!neighbour->get_already_seen_gl()){
                        neighbour->set_already_seen_gl(true);
                        candidates->push_back(neighbour);
                    }
                }
            }
            /// based on the UT on the till we update info on the whole connexe territory
            UT utType = relatedTile->get_unit_type();
            if( utType == UT::BANDIT) {
                increase_nb_bandits();
                /// if not used anywhere else juste increase the total upkeep by 1 unit
            } else if (utType == UT::TOWER || utType == UT::SUBJECTS) {
                increase_total_upkeep(relatedTile->get_unit()->get_upkeep());
            } else if (utType == UT::CITY) {
                increase_coin_stock(relatedTile->get_unit()->get_gold());
            }

            relatedNeighbours->push_back(relatedTile);
            relatedTile->set_connected(true);
        }

        while(candidates->size() != 0){
            shrTile candidatesTile = candidates->back();
            candidates->pop_back();

            if(candidatesTile->get_color() == targetColor){
                validated->push_back(candidatesTile);
            } else if (candidatesTile->get_type() != TT::SCENERY) { // if error arise at some point add TT::EMPTY but should never be met normally   
                frontier->push_back(candidatesTile);
            }
        }
    }

    bool rebelling = (get_coin_stock() + relatedNeighbours->size() - get_nb_bandits()) < get_total_upkeep() ;

    std::for_each(relatedNeighbours->begin(),relatedNeighbours->end(), [rebelling](const shrTile& tile){
        tile->set_already_seen_gl(false);
        if(tile->get_unit_type() == UT::SUBJECTS)
        {
            tile->get_unit()->set_rebelling(rebelling);
        }
    });
    std::for_each(frontier->begin(),frontier->end(), [](const shrTile& tile){
        tile->set_already_seen_gl(false);
    });

}

std::shared_ptr<Tile> Game::closest_city(const std::shared_ptr<vecShrTile>& compoConnexe) {
    auto tile_c = std::find_if(compoConnexe->begin(), compoConnexe->end(),
            [](const std::shared_ptr<Tile>& tile_ptr) {
                return tile_ptr && tile_ptr->get_unit_type() == UT::CITY;
            });

    if(tile_c != compoConnexe->end())
        return *tile_c;
    return nullptr;
}


void Game::make_highlight(const std::shared_ptr<vecShrTile>& vectorOfTiles, HighlightEnum value){
    std::for_each(vectorOfTiles->begin(), vectorOfTiles->end(),
        [value](shrTile tile){
            tile->set_highlight(value);
        }
    );
}

int8_t Game::strongest_neighbour(const shrTile& currTile)
{
    // if npc tile we don't use the strongest neighbour only the current tile
    if(currTile->get_type() == TT::NPC)
        return currTile->get_strength();

    auto neighboursPtr = get_6_neighbours(currTile);
    auto neighbours = *neighboursPtr;
    neighbours.insert(neighbours.begin(),currTile);

    auto strongestTileIt = 
        std::max_element(neighbours.begin(), neighbours.end(),
            [](const shrTile a, const shrTile b) {
                return (b->get_player() == a->get_player()) && a->get_strength() < b->get_strength();
            }
        );

    int8_t strongestNeighbour = (*strongestTileIt)->get_strength();
    #ifdef DEBUG
    std::cout << " tile strength : " << std::to_string(currTile->get_strength()) << " strongest neighbour : " << std::to_string(strongestNeighbour) << std::endl;
    #endif
    return strongestNeighbour;
}

bool Game::stronghold_neighbour(const shrTile& currTile){
    auto neighboursPtr = get_6_neighbours(currTile);
    auto neighbours = *neighboursPtr;
    neighbours.push_back(currTile);
    Players currPlayer = currTile->get_player();

    auto isStrongholdIt = 
        std::find_if(neighbours.begin(), neighbours.end(),
            [currPlayer](const shrTile tile) {
                return (tile->get_player() == currPlayer) &&  (tile->get_unit_type() == UT::CITY || tile->get_unit_type() == UT::TOWER);
            }
        );

    if(isStrongholdIt == neighbours.end())
    {
        #ifdef DEBUG
        std::cout << "no wall tile" << std::endl;
        #endif
        return false;
    }
    #ifdef DEBUG
    std::cout << "walled tile" << std::endl;
    #endif
    return true;
}

bool Game::move_unit(const shrTile& src, int destIndex, const std::shared_ptr<vecShrTile>& connectedTerritory, const std::shared_ptr<vecShrTile>& frontier) {
    shrUnit movingUnit = src->get_unit();
    shrTile dest = (*_terrain)[destIndex];
    bool moveUnit = false;

    //maybe check this before calling the method too ?
    if(!movingUnit->get_move())
        return false;

    //movingUnit->set_visibility(true);

    Players srcPlayer = src->get_player();
    Players destPlayer = dest->get_player();
    // moving on a tile of your territory
    if( srcPlayer == destPlayer)
    {
        auto it = std::find((*connectedTerritory).begin(),(*connectedTerritory).end(),dest);

        // if true tile isn't in this territory the Unit can't move to it
        if(it == (*connectedTerritory).end())
            return false;

        UT destUT = dest->get_unit_type();
        shrUnit destUnit = dest->get_unit();

        // No unit on the destination tile -> we can move to it without disabling move
        if(destUT == UT::EMPTY) {
            dest->set_unit(movingUnit);
            src->set_unit(nullptr);
            return true;
        } else if (destUT == UT::SUBJECTS && destUnit->get_strength() == movingUnit->get_strength()) { // a subject of the same strength is here we can fuse the units
            if(TFactory::upgrade_subject(dest->get_unit())){
                src -> set_unit(nullptr);
                return true;
            }
        } else if (destUT == UT::BANDIT){
            dest->set_unit(movingUnit);
            src->set_unit(nullptr);
            movingUnit->set_move(0);
            return true;
        }
    } else { // trying to prey on ennemy territory
        auto it = std::find((*frontier).begin(),(*frontier).end(),dest);
        // if dest tile isn't in frontiere we can't move to it
        if(it == (*frontier).end())
        {
            return false;
        }
        
        if (movingUnit->get_strength() <= strongest_neighbour(dest) && movingUnit->get_strength() != 4)
        {
            return false;
        }
        overtake(src,destIndex);
        return true;
    }

    return false;
}

void Game::bandit_move(const shrTile& banditTile){
    
    std::unique_ptr<vecShrTile> neighbours = get_6_neighbours(banditTile);
    neighbours->push_back(banditTile);
    std::unique_ptr<vecShrTile> bestTiles = std::make_unique<vecShrTile>();
    std::unique_ptr<vecShrTile> possibleTiles = std::make_unique<vecShrTile>();
    bool isInWalls = stronghold_neighbour(banditTile);
    for(const shrTile& tile : *neighbours) {
        if( tile->get_type()!= TT::SCENERY && (tile->get_unit_type() == UT::EMPTY || tile == banditTile ))
        {
            if( (isInWalls && stronghold_neighbour(tile) && tile->get_player() == banditTile->get_player()) || !isInWalls && !stronghold_neighbour(tile)) {
                if(tile->get_connected()) {
                    bestTiles->push_back(tile);
                } else {
                    possibleTiles->push_back(tile);
                }
            }
        }
    }

    shrTile destTile = nullptr;
    // we strongly encourage bandit to go to a BestTiles but let the opportunity to go to a 
    int weightedChoice = rand() % (4*bestTiles->size() + possibleTiles->size());
    if(weightedChoice < 4*bestTiles->size()){
        destTile = (*bestTiles)[weightedChoice/4];
    } else if (weightedChoice >= 4*bestTiles->size() && possibleTiles->size() > 0) {
        destTile = (*possibleTiles)[weightedChoice - 4*bestTiles->size()];
    }

    if(destTile != nullptr) {
        const shrUnit& ut = banditTile->get_unit();
        banditTile->set_unit(nullptr);
        destTile->set_unit(ut);
    }
}

void Game::temp_init(){
    std::for_each((*_terrain).begin(),(*_terrain).end(),
                [](shrTile tile){
                if(tile->get_unit_type() != UT::EMPTY)
                    tile->get_unit()->set_move(1);
            }
        );  
}

void Game::overtake(const shrTile& taking, int takenIndex) {
    shrTile targetTile = (*_terrain)[takenIndex];
    int stolenCoins = 0;
    if(targetTile->get_player() == Players::NPC) {
        shrUnit ut = taking->get_unit();
        if(targetTile->get_unit_type() == UT::CAMP)
            stolenCoins = targetTile->get_unit()->get_gold();
        
        (*_terrain)[takenIndex].reset(new TilePlayer(taking->get_player(),ut,targetTile->get_index_grid()));

        taking->set_unit(nullptr);
        ut->set_move(0);
    } else {
        if (targetTile->get_unit_type() == UT::CITY)
        {
            _playerHelper->get_player(targetTile->get_player())->remove_city(targetTile);
        }
            
        Players ruling = taking->get_player();

        // case where unit is in fortified tile and can retreat
        if(targetTile->get_unit_type() == UT::SUBJECTS && stronghold_neighbour(targetTile))
        {
            auto neighboursPtr = get_6_neighbours(targetTile);
            auto neighbours = *neighboursPtr;
            std::unique_ptr<vecShrTile> validNeighbours = std::make_unique<vecShrTile>();

            for(auto tile : neighbours) {
                if(tile->get_player() == targetTile->get_player() && tile->get_unit_type() == UT::EMPTY)
                    validNeighbours->push_back(tile);
            }

            if(validNeighbours->size() > 0)
            {
                int randomTile = rand() % validNeighbours->size();
                shrTile retreatTile = (*validNeighbours)[randomTile];
                retreatTile->set_unit(targetTile->get_unit());
            }
        }
        
        targetTile->set_player(ruling);
        targetTile->set_color(taking->get_color());
    
        shrUnit ut = taking->get_unit();
        targetTile->set_unit(ut);
        taking->set_unit(nullptr);
        ut->set_move(0);
    }
    (*_terrain)[takenIndex]->set_connected(true);

    // add the stolen coins to the closest city
    if(stolenCoins !=  0){

        shrTile closestCity = closest_city((*_terrain)[takenIndex]);
        if(closestCity != nullptr){
            shrUnit ut = closestCity->get_unit();
            ut->set_gold(ut->get_gold()+stolenCoins);
        }
    }

}

void Game::game_update_connections(bool init){
    // remove all connections
    for(auto tile : *_terrain)
    {
        tile->set_connected(false);
    }

    std::shared_ptr<vecShrTile> allPlayerTerritories = std::make_shared<vecShrTile>();
    std::shared_ptr<vecShrTile> allPlayerfrontier = std::make_shared<vecShrTile>();

    // compute connected territory of each players
    for(const auto& player: *(_playerHelper->get_players()))
    {
        allPlayerTerritories->clear();
        allPlayerfrontier->clear();
        // this part must be updated with a compute related_neighbours removing encountered cities from the list 
        for(const auto& city : *(player->get_cities()))
        {
            get_neighbouring_map(city, allPlayerTerritories, allPlayerfrontier);
        }
        

        if(init && player->get_id() == _playerHelper->get_current_player())
        {
            for(auto tile : *allPlayerTerritories){
                if(tile->get_unit_type() == UT::SUBJECTS){
                    tile->get_unit()->set_move(1);
                }
            }
        }
            
    }
}


std::unique_ptr<std::vector<float>> Game::get_pourcentage_color(){
    std::unique_ptr<std::vector<float>> ptrMapPColor = std::make_unique<std::vector<float>>();
    int totalTile = 0;
    
    for(int i=0; i<_playerHelper->get_nb_players(); ++i)
        ptrMapPColor->push_back(0.f);

    std::for_each(_terrain->begin(), _terrain->end(), 
        [&totalTile, &ptrMapPColor](shrTile t){
            ColorEnum color = t->get_color();
            if((color == COLOR1_UNCONNECTED || color == COLOR2_UNCONNECTED || color == COLOR3_UNCONNECTED || color == COLOR4_UNCONNECTED) 
                && t->get_connected())
            {
                ++totalTile;
                ++(*ptrMapPColor)[static_cast<int>((color+1-COLOR1)/GAP_COLOR_PLAYER)];
            }
        }
    );

    for(int i=0; i<ptrMapPColor->size(); ++i)
        (*ptrMapPColor)[i] /= totalTile;

    if(ptrMapPColor->size() > 4){
        std::cerr << "Game::get_pourcentage_color : When the pourcentage for each player is computed, the total of players is greater than 4." << std::endl;
        exit(1);
    }

    return std::move(ptrMapPColor);
}

void Game::init_turn() {
    for(const auto& tile : *_terrain)
    {
        if( _playerHelper->get_current_player() == 0  && tile->get_unit_type() == UT::BANDIT && tile->get_unit()->get_move() != _playerHelper->get_num_turn() )
        {
            tile->get_unit()->set_move(_playerHelper->get_num_turn());
            bandit_move(tile);
        }
    }

    game_update_connections(true);
    update_money();
    // remove all stray units
    for(const auto& tile : *_terrain)
    {
        // bandit moving
        if(!(tile->get_connected()))
        {
            // turn unconnected tile with bandit on it into bandit
            if (tile->get_unit_type() == UT::BANDIT && tile->get_player() ==  _playerHelper->get_current_player() )
            {
                i16Point indx = tile->get_index_grid();
                (*_terrain)[indx.x+indx.y*_widthGrid].reset(new TileUnowned(tile->get_unit(),indx));
            // errand subject, we turn it into bandit
            } else if(tile->get_unit_type() == UT::SUBJECTS) {
                tile->set_unit(std::make_shared<UnitBandit>());
            // turn disconnected towers into bandit camp
            } else if (tile->get_unit_type() == UT::TOWER) {
                i16Point indx = tile->get_index_grid();
                (*_terrain)[indx.x+indx.y*_widthGrid].reset(new TileUnowned(std::make_shared<UnitCamp>(1),indx));
            }
        }
    }
}


void Game::end_turn() {
    std::shared_ptr<vecShrTile> citiesList = _playerHelper->get_player(_playerHelper->get_current_player())->get_cities();
    
    std::shared_ptr<vecShrTile> territory = std::make_shared<vecShrTile>();
    std::shared_ptr<vecShrTile> frontiereDump = std::make_shared<vecShrTile>();

    for(auto cities : *citiesList)
    {
        get_neighbouring_map( cities,territory, frontiereDump);
    }

    for(auto tile : *territory){
        if(tile->get_unit_type() != UT::EMPTY)
            tile->get_unit()->set_move(0);
    }

    _playerHelper->new_turn();
}

std::unique_ptr<vecShrTile> Game::get_neighbours(const shrTile& currTile){
    i16Point index = currTile->get_index_grid();
    int numCol = index.x;
    int numLines = index.y;
    std::vector<i16Point> neighboursCoord;
    neighboursCoord.reserve(6);
    if(numLines%2==1) {
        neighboursCoord.push_back(index + i16Point{1, 1});
        neighboursCoord.push_back(index + i16Point{1, 0});
        neighboursCoord.push_back(index + i16Point{1, -1});
        neighboursCoord.push_back(index + i16Point{0, -1});
        neighboursCoord.push_back(index + i16Point{-1, 0});
        neighboursCoord.push_back(index + i16Point{0, 1});
    } else {
        neighboursCoord.push_back(index + i16Point{0, 1});
        neighboursCoord.push_back(index + i16Point{1, 0});
        neighboursCoord.push_back(index + i16Point{0, -1});
        neighboursCoord.push_back(index + i16Point{-1, -1});
        neighboursCoord.push_back(index + i16Point{-1, 0});
        neighboursCoord.push_back(index + i16Point{-1, 1});
    }

    std::unique_ptr<vecShrTile> neighbours = std::make_unique<vecShrTile>(); // Start the one at South East then anti clockwise
    for( const auto& coord :  neighboursCoord)
    {
        if(coord_in_map(coord) && (*_terrain)[coord_to_index(coord)]->get_type()!=TT::SCENERY)
            neighbours->push_back( (*_terrain)[coord_to_index(coord)]);
    }
    return std::move(neighbours);
}

bool Game::coord_in_map(i16Point coord) {
    if( coord.x > _widthGrid-1 || coord.x < 1 || coord.y > _heightGrid-1 || coord.y < 1 ) { return false;}
    return true;
}

shrTile Game::closest_city(shrTile tile){
    std::shared_ptr<vecShrTile> neighbouring = std::make_shared<vecShrTile>();
    std::shared_ptr<vecShrTile> dump = std::make_shared<vecShrTile>();
    shrTerrain cityIndex = get_neighbouring_map(tile,neighbouring,dump,0,isCity,true);

    if(!cityIndex->empty())
        return (*cityIndex)[0];
    return nullptr;
}

shrTile Game::closest_camp(shrTile tile){
    std::shared_ptr<vecShrTile> neighbouring = std::make_shared<vecShrTile>();
    shrTerrain campIndex = get_neighbouring_map(tile,neighbouring,nullptr,0,isCamp,true);

    if(!campIndex->empty())
        return (*campIndex)[0];
    return nullptr;
}

shrTerrain Game::get_neighbouring_map(
    shrTile origin, shrTerrain neighbouring, shrTerrain frontier, 
    int range, std::function<bool(const shrTile&)> searchCondition, 
    bool stopOnFind, std::optional<int8_t> strengthThreshold
){
    // if range is 0 we go over the whole map
    if(range == 0)
        range = _widthGrid*_heightGrid;
    
    int indexNextRange = 1;
    int actualRange = 0;
    int actualIndex = 0;
    shrTerrain tilesList = std::make_shared<vecShrTile>();

    shrTerrain dump = frontier;
    bool playerSpecific = true;
    if(frontier == nullptr){
        playerSpecific = false;
        dump = std::make_shared<vecShrTile>();
    }

    std::unique_ptr<vecShrTile> neighbours;
    Players originPlayer = origin->get_player();

    if(playerSpecific) {
        reset_coin_stock();
        reset_nb_bandits();
        reset_total_upkeep();
        update_territory_infos(origin);
        origin->set_connected(true);
        origin->set_already_seen_gl(true);
        if(searchCondition(origin))
            tilesList->push_back(origin);
    }
    
    neighbouring->push_back(origin);

    while(actualRange < range && actualIndex < neighbouring->size() && (tilesList->empty() || !stopOnFind)){
        neighbours = get_neighbours((*neighbouring)[actualIndex]);
        // all tiles in the vector are valid map tiles no need to check
        for(const shrTile& tile : *neighbours)
        {
            if(!tile->get_already_seen_gl()) {
                tile->set_already_seen_gl(true);
                if(playerSpecific) {
                    if(tile->get_player() == originPlayer){
                        tile->set_connected(true);
                        update_territory_infos(tile);
                        neighbouring->push_back(tile);
                        if( searchCondition(tile)){
                            tilesList->push_back(tile);
                        }
                    } else 
                        dump->push_back(tile);

                } else {
                    if( searchCondition(tile)){
                        tilesList->push_back(tile);
                    }
                    neighbouring->push_back(tile);
                }
            }
        }

        actualIndex++;
        // all tiles in the neighbouring list from this one to the last added are from the same generation of neighbouring
        if(actualIndex == indexNextRange){
            indexNextRange = neighbouring->size();
            actualRange ++;
        }
    }

    bool rebelling = rebelling_condition_met(get_coin_stock(),neighbouring->size(),get_nb_bandits(),get_total_upkeep());
    if(rebelling){
        std::cout << " player rebelling : " << (*neighbouring->begin())->get_player() << std::endl; 
    }
    for(const shrTile& tile : *neighbouring) {
        tile->set_already_seen_gl(false);
        if(tile->get_unit_type() == UT::SUBJECTS)
        {
            tile->get_unit()->set_rebelling(rebelling);
        }
    }
    for(const shrTile& tile : *dump){
        tile->set_already_seen_gl(false);
    }

    return tilesList;
}

void Game::update_territory_infos(const shrTile& tile) {
    UT utType = tile->get_unit_type();
    if( utType == UT::BANDIT) {
        increase_nb_bandits();
        /// if not used anywhere else juste increase the total upkeep by 1 unit
    } else if (utType == UT::TOWER || utType == UT::SUBJECTS) {
        increase_total_upkeep(tile->get_unit()->get_upkeep());
    } else if (utType == UT::CITY) {
        increase_coin_stock(tile->get_unit()->get_gold());
    }
}

void Game::update_money() {
    const std::shared_ptr<Player>& player =_playerHelper->get_player(static_cast<int8_t>(_playerHelper->get_current_player()));
    vecShrTile cities = *(player->get_cities());
    shrTerrain unitsWUpkeep = std::make_shared<vecShrTile>();
    shrTerrain citiesTerritory = std::make_shared<vecShrTile>();
    shrTerrain territory = std::make_shared<vecShrTile>();
    shrTerrain frontiers = std::make_shared<vecShrTile>();
    Players originPlayer = static_cast<Players>(_playerHelper->get_current_player());

    int crasher = 0;

    while(!cities.empty()){
        const shrTile& currCity = cities.back();
        int tilesTaken = 0;
        cities.pop_back();
        // compute the territory and put the index of all units, towers and cities
        shrTerrain citiesAndUKUnits = get_neighbouring_map(currCity,territory,frontiers,0,[](const shrTile& tile){ UT uType = tile->get_unit_type(); return uType == UT::CITY || uType == UT::SUBJECTS || uType == UT::TOWER; });
        
        // separate cities from units and towers
        for(const shrTile& tile : *citiesAndUKUnits){
            if(tile->get_unit_type() == UT::CITY){
                citiesTerritory->push_back(tile);
            } else {
                tile->get_unit()->set_salary(tile->get_unit()->get_upkeep()-1);
                // std::cout << "salary set : " << tile->get_unit()->get_salary() << std::endl;
                tile->set_coin_taken(true);
                tilesTaken++;
                //std::cout << "starting tiles tilesTaken :" <<  tilesTaken << "/" << std::min(_totalUpkeep, static_cast<int>(territory->size())) << std::endl;
                unitsWUpkeep->push_back(tile);
            }
        }

        // handle case where territory can't afford the units
        if( rebelling_condition_met(get_coin_stock(),territory->size(),get_nb_bandits(),get_total_upkeep())) {
            // drain all golds from the cities
            std::for_each(citiesTerritory->begin(),citiesTerritory->end(),[](const shrTile& tile){tile->get_unit()->set_gold(0);});
            // turn all units into bandits (ignore towers)
            std::for_each(unitsWUpkeep->begin(),unitsWUpkeep->end(),[](const shrTile& tile){
                if(tile->get_unit_type() == UT::SUBJECTS) {
                    tile->set_unit(std::make_shared<UnitBandit>());
                }
            });
        
        } else { // handle case where there is enough money on territory to pay all salaries
            bool noTerritoryLeft = false;
            std::vector<int> rangeIndexes(unitsWUpkeep->size(), 0);
            std::vector<vecShrTile> explorationTiles;
            std::unique_ptr<vecShrTile> neighbours;
            int startingIndex;

            // init expoloration tiles with the tile holding the unit
            for (const shrTile&  tile : *unitsWUpkeep) {
                explorationTiles.push_back(vecShrTile{tile});
            }

            // we either go till all territory tiles coins are distributed among units or all units salaries are paid
            while(tilesTaken < std::min(_totalUpkeep, static_cast<int>(territory->size())-get_nb_bandits())) {
                if( crasher++ > 24700) {
                    std::cout << "too much iterations in while ditribute tiles" << std::endl;
                    exit(-1);
                }
                
                // explore the next range
                for(int i = 0; i < unitsWUpkeep->size(); i++ ) {
                
                    shrUnit currUnit = (*unitsWUpkeep)[i]->get_unit();
                    Players unitPlayer = (*unitsWUpkeep)[i]->get_player();
                    //std::cout << "currSalary : " << currUnit->get_salary() << std::endl;
                    if(currUnit->get_salary() != 0)
                    {
                        std::for_each(explorationTiles[i].begin(),explorationTiles[i].end(),[](const shrTile& tile){tile->set_already_seen_gl(true);});
                        
                        startingIndex = rangeIndexes[i];
                        // set the starting index of the new range
                        rangeIndexes[i] = explorationTiles[i].size();

                        for(int j = startingIndex; j < rangeIndexes[i]; j++)
                        {
                            neighbours = get_neighbours(explorationTiles[i][j]);
                            //std::cout << neighbours->size() << std::endl;
                            //std::cout  << "start : " << startingIndex << " end : " << explorationTiles[i].size() << std::endl;
                            //std::cout << "totalUpkeep : " << _totalUpkeep << " territory size : " << +territory->size() << " tileTaken : " << tilesTaken << std::endl;
                            while(currUnit->get_salary() != 0 && !neighbours->empty()) {
                                if( crasher++ > 24700) {
                                    std::cout << "too much iterations in while to pay units with tiles" << std::endl;
                                    exit(-1);
                                }
                                shrTile tile = neighbours->back();
                                neighbours->pop_back();
                                //std::cout << "neighbour tile : " << +tile->get_index_grid().x << ":" << +tile->get_index_grid().y;
                                if(tile->get_player() == originPlayer){
                                    if(!tile->get_already_seen_gl() ) 
                                    {
                                        tile->set_already_seen_gl(true);
                                        explorationTiles[i].push_back(tile);
                                    }
                                    if(!tile->get_coin_taken()){
                                        if(tile->get_unit_type() != UT::BANDIT){
                                            currUnit->pay_coins();
                                            tilesTaken++;
                                        }
                                        else if(tile->get_unit_type() == UT::BANDIT)
                                            std::cout << "detected when feeding unit" << std::endl;
                                        tile->set_coin_taken(true);
                                        
                                    }
                                }
                            }
                        }
                        std::for_each(explorationTiles[i].begin(),explorationTiles[i].end(),[](const shrTile& tile){tile->set_already_seen_gl(false);});
                    }
                }
            }

            

            // finished giving tile to the units
            // if there are still tiles whose coins weren't distributed distribute over cities
            //std::cout << "finished giving tile to the units" << std::endl;
            if(tilesTaken < territory->size()-get_nb_bandits()){
                // init the cities list to 
                explorationTiles.clear();
                rangeIndexes.clear();

                for (const shrTile& tile : *citiesTerritory) {
                    explorationTiles.push_back(vecShrTile{tile});
                    if(!tile->get_coin_taken())
                    {
                        tile->get_unit()->pay_coins();
                        tile->set_coin_taken(true);  
                        tilesTaken++;
                    }
                    rangeIndexes.push_back(0);
                }

                //std::cout << "tiles still moneyable" << std::endl;
                while(tilesTaken < territory->size()-get_nb_bandits()) {
                    if( crasher++ > 24700) {
                        std::cout << "too much iterations in while city feeding" << std::endl;
                        exit(-1);
                    }
                    // explore the next range
                    for(int i = 0; i < citiesTerritory->size(); i++ ) {
                        shrUnit currCity = (*citiesTerritory)[i]->get_unit();
                        originPlayer = (*citiesTerritory)[i]->get_player();

                        std::for_each(explorationTiles[i].begin(),explorationTiles[i].end(),[](const shrTile& tile){tile->set_already_seen_gl(true);});
                        startingIndex = rangeIndexes[i];

                        // set the starting index of the new range
                        rangeIndexes[i] = explorationTiles[i].size();

                        for(int j = startingIndex; j < rangeIndexes[i]; j++)
                        {
                            neighbours = get_neighbours(explorationTiles[i][j]);
                            
                            while(tilesTaken < (territory->size()-get_nb_bandits()) && !neighbours->empty()) {
                                //std::cout << "exploring for a city" << std::endl;
                                if( crasher++ > 24700) {
                                    std::cout << "too much iterations in while" << std::endl;
                                    exit(-1);
                                }
                                const shrTile& tile = neighbours->back();
                                neighbours->pop_back();
                                if(tile->get_player() == originPlayer){
                                    if(!tile->get_already_seen_gl() ) 
                                    {
                                        tile->set_already_seen_gl(true);
                                        explorationTiles[i].push_back(tile);
                                    }
                                    if(!tile->get_coin_taken()){
                                        if(tile->get_unit_type() != UT::BANDIT){
                                            currCity->pay_coins();
                                            tilesTaken++;
                                        }
                                        std::cout << "detected when feeding city" << std::endl;
                                        tile->set_coin_taken(true);
                                        //std::cout << "tilesTaken" <<  tilesTaken << "/" << std::min(_totalUpkeep, static_cast<int>(territory->size())) << "neighb size : " << neighbours->size()  << std::endl;
                                    }
                                }
                            }
                        }
                        std::for_each(explorationTiles[i].begin(),explorationTiles[i].end(),[](const shrTile& tile){tile->set_already_seen_gl(false);});
                    }
                }
            } else {
                //std::cout << "units still need to be paid" << std::endl;
                // give money from closest city all to each unit lacking salary
                for( const shrTile& tileUnit: *unitsWUpkeep)
                {
                    shrUnit ut = tileUnit->get_unit();
                    if(ut->get_salary() != 0) {
                        frontiers->clear();
                        territory->clear();
                        shrTerrain citiesWithCoins = get_neighbouring_map(tileUnit,territory,frontiers,0,[](const shrTile& tile){return tile->get_unit_type() == UT::CITY && tile->get_unit()->get_gold() != 0; });
                        
                        //std::cout << "finding city to pay unit" << std::endl;
                        while(ut->get_salary() != 0){
                            if( crasher++ > 24700) {
                                std::cout << "too much iterations in while paying uni with city coins" << std::endl;
                                exit(-1);
                            }
                            for(const shrTile& city : *citiesWithCoins)
                            {
                                shrUnit cityUt = city->get_unit();
                                int maxWithdrawal = std::min(ut->get_salary(),cityUt->get_gold());
                                cityUt->set_gold(cityUt->get_gold()-maxWithdrawal);
                                ut->set_salary(ut->get_salary()-maxWithdrawal);
                            }
                        }
                    }
                }
            }
        }

        // remove found cities from the cities list since they are already handled
        cities.erase(
            std::remove_if(cities.begin(), cities.end(), [&citiesTerritory](const shrTile& tileCity) {
                    return std::find(citiesTerritory->begin() + 1, citiesTerritory->end(), tileCity) != citiesTerritory->end();
                }),
            cities.end()
        );

        // empty all the vectors
        frontiers->clear();
        std::for_each(territory->begin(),territory->end(),[](const shrTile& tile){tile->set_coin_taken(false);});
        territory->clear();
        citiesTerritory->clear();
        unitsWUpkeep->clear();
    }
}


void Game::drag_drop_handle_and_promotion(int index, shrUnit unitClicked, shrTerrain relatedNeighbours, shrTerrain frontier, const shrTile& clickedTile){
    if(_dragDropUnit->cost){
        // Promotion of a unit
        if(_dragDropUnit->texName != "tower"){
            std::cout << "Shopping unit promotion?" << std::endl; 

            if (clickedTile->get_strength() == name_to_strength(_dragDropUnit->texName))
                TFactory::upgrade_subject(clickedTile->get_unit());
            
            reset_drag_drop();
            reset_related_terrain(relatedNeighbours, frontier);
            compute_highlight_related_money(index, relatedNeighbours, frontier);
        }
    } 
    else if(unitClicked->get_move()){
        // Drag and drop a unit
        unitClicked->set_visibility(false);
        _dragDropUnit->tile = clickedTile;
        
        switch(clickedTile->get_strength()){
            case 1:
                _dragDropUnit->texName = "villager";
                break;
            case 2:
                _dragDropUnit->texName = "pikemen";
                break;
            case 3:
                _dragDropUnit->texName = "knight";
                break;
            case 4:
                _dragDropUnit->texName = "hero";
                break;
            default:
                reset_drag_drop();
                break;
        }
    }
}


void Game::drag_drop_handle_purchasing(int index, shrTerrain relatedNeighbours, shrTerrain frontier, shrTerrain citiesHall){
    // New unit for a kingdom
    int rest = _dragDropUnit->cost;
    for(const auto& cityHallTile : *citiesHall){

        shrUnit cityHall = cityHallTile->get_unit();
        rest = cityHall->pay_coins(-rest);

        if(rest == 0){
            break;
        }
    }

    if(rest != 0){
        std::cerr << "Game::drag_drop_handle_purchasing : We have accept a purchase without the good amount in cities hall" << std::endl;
        exit(1);
    }

    shrUnit newUnit;

    if(_dragDropUnit->texName == "villager")
        newUnit = std::make_shared<UnitSubjects>(1, 2);
    else if(_dragDropUnit->texName == "pikemen")
        newUnit = std::make_shared<UnitSubjects>(2, 6);
    else if(_dragDropUnit->texName == "knight")
        newUnit = std::make_shared<UnitSubjects>(3, 18);
    else if(_dragDropUnit->texName == "hero")
        newUnit = std::make_shared<UnitSubjects>(4, 54);
    else if(_dragDropUnit->texName == "tower")
        newUnit = std::make_shared<UnitTower>();

    // We are not in the bordeland so we don't have used the movement yet
    if(std::find(frontier->begin(), frontier->end(), (*_terrain)[index]) == frontier->end())
        newUnit->set_move(true);

    // We desactivate the movement
    else
        newUnit->set_move(false);
    
    (*_terrain)[index]->set_unit(newUnit);
    reset_drag_drop();
    reset_related_terrain(relatedNeighbours, frontier);
    compute_highlight_related_money(index, relatedNeighbours, frontier);
}


void Game::click_computing(int index, shrTerrain relatedNeighbours, shrTerrain frontier){
    // Test if there is a new click
    if(index != NO_CLICK){

        // Test if we have a unit to move (so we have a previous click on a unit)
        bool haveWeMoveAUnit = false;
        if(index >= VALID_CLICK_LOWER && _dragDropUnit->tile != nullptr){

            shrTile previousTile = _dragDropUnit->tile;
            shrTile currentTile = (*_terrain)[index];
            reset_drag_drop();
            haveWeMoveAUnit = previousTile->get_centroid() == currentTile->get_centroid();
            if(!haveWeMoveAUnit)
                haveWeMoveAUnit = move_unit(previousTile, index, relatedNeighbours, frontier);
            
            // whether it was successfull or not we don't want to repeat this action on the next gameloop
            game_update_connections(false);
        }

        // We continue by handle a normal click behaviour here without a unit to move
        if(index >= VALID_CLICK_LOWER && ((*_terrain)[index]->get_connected() || (*_terrain)[index]->get_color() == NO_LAND)){
                   
            shrTile clickedTile = (*_terrain)[index];
            // Test if we are in a tile of the current player -> useful because get connected is true only if we are in a tile for this turn ?
            if (clickedTile->get_player() == _playerHelper->get_current_player()){

                reset_related_terrain(relatedNeighbours, frontier);

                shrTerrain citiesHall = ((_dragDropUnit->texName != "") ?
                    compute_highlight_related_money(index, relatedNeighbours, frontier, name_to_strength(_dragDropUnit->texName)) 
                    : compute_highlight_related_money(index, relatedNeighbours, frontier)
                );
                shrUnit unitClicked = clickedTile->get_unit();   

                if(unitClicked != nullptr && !haveWeMoveAUnit){
                    if(unitClicked->get_type() == UT::SUBJECTS)
                        drag_drop_handle_and_promotion(index, unitClicked, relatedNeighbours, frontier, clickedTile);
                }
                // Shopping unit
                else if(_dragDropUnit->cost && !citiesHall->empty()){
                    drag_drop_handle_purchasing(index, relatedNeighbours, frontier, citiesHall);
                }
            } 
            // If we are outside the land of the current player, test if need to clear a shopping unit 
            else if(_dragDropUnit->cost){
                shrTile currTile = (*_terrain)[index];

                if((std::find(frontier->begin(), frontier->end(), currTile) == frontier->end())){
                    reset_drag_drop();
                } 

                // We are in the border land and we have a unit to purchase
                else{
                    if(strongest_neighbour(currTile) < name_to_strength(_dragDropUnit->texName)){
                        reset_related_terrain(relatedNeighbours, frontier);
                        std::unique_ptr<vecShrTile> neighbours = get_6_neighbours(currTile); // we need to find a neighbour that belongs to the current player
                        
                        shrTile validNeighbour = nullptr;
                        for(shrTile neighbour : *neighbours){
                            if(static_cast<ColorEnum>(neighbour->get_color()+1) == _playerHelper->get_current_player_color()){
                                validNeighbour = neighbour;
                                break;
                            }
                        }

                        if(validNeighbour == nullptr){
                            std::cerr << "Game::click_computing : None of the current borderland tile neighbours is a tile that belongs to the current player" << std::endl;
                            exit(1);
                        }

                        i16Point indexGrid2D = validNeighbour->get_index_grid();
                        int correctIndex = indexGrid2D.x + indexGrid2D.y * _widthGrid;

                        shrTerrain citiesHall = compute_highlight_related_money(correctIndex, relatedNeighbours, frontier);
                        drag_drop_handle_purchasing(correctIndex, relatedNeighbours, frontier, citiesHall);
                        overtake((*_terrain)[correctIndex], index);
                        reset_related_terrain(relatedNeighbours, frontier);
                        compute_highlight_related_money(correctIndex, relatedNeighbours, frontier);
                    }

                    // The wanted unit isn't powerful enough
                    else
                        reset_drag_drop();        
                }
            }
        } 

        // In this case, we aren't a click behaviour useful/we want for this turn
        else{
            reset_related_terrain(relatedNeighbours, frontier);
            reset_drag_drop();
        }
    }
}


shrTerrain Game::compute_highlight_related_money(int index, const shrTerrain& relatedNeighbours, const shrTerrain& frontier, std::optional<int8_t> strengthThreshold){
    shrTerrain cityIndex;
    if(strengthThreshold.has_value())
        cityIndex = get_neighbouring_map((*_terrain)[index], relatedNeighbours, frontier, 0, isCity, strengthThreshold.value());
    else
        cityIndex = get_neighbouring_map((*_terrain)[index], relatedNeighbours, frontier, 0, isCity);

    if(!cityIndex->empty())
    {
        make_highlight(relatedNeighbours, HIGHLIGHT_VALUE);
        make_highlight(frontier, MARKER_VALUE); // TODO CHANGE THAT TO PROPERLY HANDLE THE HIGHLIGHT OF THE frontier
    }
    return cityIndex;
}


void Game::run_game_loop(){
    // Get the terrain from the map loader
    std::string mapName = "./maps/test_bandit_bug.txt";
    // scope so loaded_terrain and map_nfos are automatically dismissed after being used ( juste make a function later)
    {
        std::cout << "Loading the map...";
        auto [loaded_terrain,map_infos] = MapLoader::load_map(mapName);
        _terrain = loaded_terrain;
        std::cout << "OK" << std::endl;
        
    // TODO think about changing the way this is done
        std::cout << "Initialization of classes...";
        _widthGrid = std::get<0>(map_infos)+2;
        _heightGrid = std::get<1>(map_infos)+2;
        
        _playerHelper = std::make_shared<PlayerHelper>(std::get<2>(map_infos),_terrain);
        std::cout << "OK" << std::endl;
        
        std::cout << "Initialization of the SDL2 window...{" << std::endl;
        _sdlWrapper = std::make_unique<SdlWrapper>(1024, 728);
        _sdlWrapper->init_window(std::get<2>(map_infos));
        init_turn();
        std::cout << "}OK" << std::endl;
    }
    
    
    std::shared_ptr<vecShrTile> relatedNeighbours = std::make_shared<vecShrTile>();
    std::shared_ptr<vecShrTile> frontier = std::make_shared<vecShrTile>();

    while(_gameLoop){
        // Get vector from the previous loop, save on another vector to process it in this loop and clear it for the next one
        std::unique_ptr<std::vector<std::unique_ptr<Box>>> boxDetection = std::make_unique<std::vector<std::unique_ptr<Box>>>();
        for(std::vector<std::unique_ptr<Box>>::iterator it = _boxToDetect->begin(); it != _boxToDetect->end(); ++it){
            boxDetection->push_back(std::move(*it));
        };
        _boxToDetect->clear();

        // Process the inputs with the SDL wrapper
        auto [gameLoopRun, click, mousePos, newTurn, rewind] = _sdlWrapper->process_input(std::move(boxDetection), _dragDropUnit, _coinStock);
        _gameLoop = gameLoopRun;

        if(newTurn){
            reset_drag_drop();
            reset_related_terrain(relatedNeighbours, frontier);
            do  {
                end_turn();
                init_turn();
            } while(_playerHelper->get_player(_playerHelper->get_current_player())->get_is_conquered());
        }

        if(rewind)
            std::cout << "Rewind click" << std::endl;

        // Process the click from a mouse
        int index = get_index_click(click, _widthGrid, _heightGrid);
        // If a click has happened => update click memory

        click_computing(index, relatedNeighbours, frontier);
        if(index >= VALID_CLICK_LOWER && ((*_terrain)[index]->get_unit_type() == UT::CITY || (*_terrain)[index]->get_unit_type() == UT::CAMP) ) {
            std::cout << " gold in stock : " << +(*_terrain)[index]->get_unit()->get_gold() << std::endl;
            std::cout << "territory infos, coin stock :" << _coinStock << "nb_tiles : " << relatedNeighbours->size() << " nb bandits :" << _nbBandits << " total upkeep : " << _totalUpkeep << std::endl; 
        }
        // Compute the centroid (dependency of the zoom from the SdlWrapper)
        compute_centroid();
        // Clear the renderer with the color of the ocean
        _sdlWrapper->clear_renderer(EMPTY);
        // Draw the terrain
        draw_terrain(_terrain, DRAW_BORDER_W, DRAW_PERSPECTIVE);  // Border (White)
        draw_terrain(_terrain, DRAW_BACK, DRAW_PERSPECTIVE);  // Background (Mud)
        draw_terrain(_terrain, DRAW_BORDER_B, DRAW_FLAT);   // Border background (Black)
        if(relatedNeighbours->size() != 0){
            draw_terrain(relatedNeighbours, DRAW_HIGHLIGHT, DRAW_FLAT); // Highlight (with highlight color)
            _sdlWrapper->set_city_stat_open();
        }
        else
            _sdlWrapper->set_city_stat_close();
        draw_terrain(_terrain, DRAW_NORMAL, DRAW_FLAT); // Foreground (with colors)
        
        // Draw HUDs
        std::unique_ptr<std::vector<float>> colorPourcentage = get_pourcentage_color();
        _boxToDetect = _sdlWrapper->draw_huds(
            _playerHelper, std::move(colorPourcentage), mapName, (relatedNeighbours->size() != 0), 
            _coinStock, relatedNeighbours->size()-get_nb_bandits()-_totalUpkeep
        );

        int cost = _sdlWrapper->draw_drag_drop_unit(_dragDropUnit, mousePos);
        /*if(cost){
            std::cout << "Enleves cost " << cost << std::endl;
        }*/

        // Update the renderer
        _sdlWrapper->update_renderer();
    }
}