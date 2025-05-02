#include "PolyHelper.hpp"


void PolyHelper::draw_poly_vertices(std::unique_ptr<i16PointVector> vertices, std::vector<uint8_t> color, uint8_t alpha){
    std::vector<int16_t> vx;
    std::vector<int16_t> vy;

    std::for_each(vertices->begin(),vertices->end(),[&vx, &vy](i16Point p){
        //std::cout<<"(x,y) -> ("<<p.x<<","<<p.y<<")"<<std::endl;
        vx.push_back(p.x);
        vy.push_back(p.y);
    });

    filledPolygonRGBA(_renderer.get(),vx.data(),vy.data(),vx.size(),color[0],color[1],color[2],alpha);
}


void PolyHelper::construct_interpolation(i16Point p1, i16Point p2, std::unique_ptr<i16PointVector>& vertices, float factorVect){
    vect vectHalfP1P3 = {static_cast<int16_t>((p2.x-p1.x)*factorVect),static_cast<int16_t>((p2.y-p1.y)*factorVect)};
    i16Point pHalf = {static_cast<int16_t>(vectHalfP1P3.x + p1.x),static_cast<int16_t>(vectHalfP1P3.y + p1.y)}; // Center of the edge between p1 and p3
    
    vect vectOrtho = {static_cast<int16_t>(-vectHalfP1P3.y),vectHalfP1P3.x}; // vect orthogonal of the factorVect*vector p1p3
    // Displacement of pHalf
    pHalf.x += vectOrtho.x * _radiusHalfCircle;
    pHalf.y += vectOrtho.y * _radiusHalfCircle;

    for(double t=0.f;t<=1.f;t+=0.2f){
        i16Point p12 = {static_cast<int16_t>((1-t)*p1.x + t*pHalf.x) , static_cast<int16_t>((1-t)*p1.y + t*pHalf.y)};
        i16Point p23 = {static_cast<int16_t>((1-t)*pHalf.x + t*p2.x) , static_cast<int16_t>((1-t)*pHalf.y + t*p2.y)};
        i16Point p123 = {static_cast<int16_t>((1-t)*p12.x + t*p23.x) , static_cast<int16_t>((1-t)*p12.y + t*p23.y)};
        vertices->push_back(p123);
    }
}


void PolyHelper::draw_units(std::shared_ptr<Unit> unit, i16Point centroid, bool turnBandit){
    if(!unit->get_visibility())
        return;

    UT object = unit->get_type();

    switch(object){
        case UT::EMPTY:
            break;
        case UT::ERR:
            break;
        case UT::BANDIT:
            _texHelper->display_texture("bandit", centroid, {0.f,-0.25f}, 0.9f, 0.9f, true, 0.5f);
            break;
        case UT::CAMP:
            _texHelper->display_texture("bandit_camp", centroid, {0,-0.15f}, 0.8f, 0.8f, true, 0.55f);
            break;
        case UT::CITY:{
            uint8_t lvlCityHall = 1;
            uint16_t treasury = std::dynamic_pointer_cast<UnitVault>(unit)->get_gold();
            float sizeCityHall = 0.8;
            
            int rest = treasury;

            auto lambda_draw_stack_coin = [this, &rest, centroid](int threshold, i16Point offset){
                if(rest > 0){
                    int coinToDraw;

                    coinToDraw = std::min(threshold, rest);
                    rest -= coinToDraw;
    
                    _texHelper->display_coin_stack(centroid + offset, false, coinToDraw, 0.7f, 0.7f, true, 0.f, 0.2f);
                }
            };

            int16_t base = +(*_rayHexagon)*0.1f;
            int16_t offset1 = (*_rayHexagon)*0.2f;
            int16_t offset2 = (*_rayHexagon)*0.3f;
            int16_t offset3 = (*_rayHexagon)*0.4f;
            
            if(treasury > 3+8+17+10)
                lambda_draw_stack_coin(23, {0, base-offset2});
            if(treasury > 3+8+17)
                lambda_draw_stack_coin(17, {offset1, base-offset3});
            if(treasury > 3+8)
                lambda_draw_stack_coin(10, {-offset1-base, base-offset1});
            if(treasury > 3)
                lambda_draw_stack_coin(8, {offset2, base-offset2});
            lambda_draw_stack_coin(3, {-offset3-base, base-offset1/2});         

            if(treasury >= __UNIT_PIKEMEN_COST){
                lvlCityHall += 1; 
                sizeCityHall -= 0.08;
            }
            if(treasury >= __UNIT_KNIGHT_COST){
                lvlCityHall += 1; 
                sizeCityHall -= 0.08;
            }
            if(treasury >= __UNIT_HERO_COST){
                lvlCityHall += 1; 
                sizeCityHall -= 0.08;
            }
            
            _texHelper->display_texture("city_hall_lvl"+std::to_string(lvlCityHall), centroid, {0,-0.15f}, sizeCityHall, sizeCityHall, true, 0.55f);
            break;
        }
        
        case UT::TOWER:
            _texHelper->display_texture("tower", centroid, {0,-0.15f}, 0.8f, 0.8f, true, 1.f);
            break;
        case UT::SUBJECTS: {
            int16_t strength = unit->get_strength();
            int16_t yAnimOffset = 0;

            // Animation if the unit didn't already move
            if(unit->get_move()){
                std::shared_ptr<UnitSubjects> unitSubject = std::dynamic_pointer_cast<UnitSubjects>(unit);
                yAnimOffset = unitSubject->get_anim_pos();

                if(!(*_animClock)){
                    int8_t dir = unitSubject->get_anim_dir();

                    int16_t step = (yAnimOffset >= __ANIM_UNITS_MAX_OFFSET)?__ANIM_UNITS_STEP_GENTLE:__ANIM_UNITS_STEP;

                    if(dir)
                        yAnimOffset += step;
                    else
                        yAnimOffset -= step;

                    if(yAnimOffset >= __ANIM_UNITS_MAX_OFFSET_GENTLE || yAnimOffset <= 0)
                        unitSubject->change_anim_dir();
                    
                    unitSubject->set_anim_pos(yAnimOffset);
                }
            } 

            switch(strength){
                case 1:
                    _texHelper->display_texture("villager", {centroid.x,static_cast<int16_t>(centroid.y-yAnimOffset)}, {0.f,-0.25f}, 0.85f, 0.85f, true, 0.65f);
                    break;
                case 2:
                    _texHelper->display_texture("pikemen", {centroid.x,static_cast<int16_t>(centroid.y-yAnimOffset)}, {0.f,-0.25f}, 0.80f, 0.80f, true, 0.68f);
                    break;
                case 3:
                    _texHelper->display_texture("knight", {centroid.x,static_cast<int16_t>(centroid.y-yAnimOffset)}, {0.f,-0.25f}, 0.80f, 0.80f, true, 0.68f);
                    break;
                case 4:
                    _texHelper->display_texture("hero", {centroid.x,static_cast<int16_t>(centroid.y-yAnimOffset)}, {0.f,-0.25f}, 0.80f, 0.80f, true, 0.68f);
                    break;
                default:
                    std::cerr << "SdlWrapper::draw_units -> Try to display a unit with a strength not in [1,4]." << std::endl;
                    break;
            }

            // Icon wtf if the unit will insurgents next turn
            if(turnBandit)
                _texHelper->display_texture("wtf", {centroid.x,static_cast<int16_t>(centroid.y-yAnimOffset)}, {0.8f,-1.3f}, 0.70f, 0.70f, true, 0.375f);
            break;
        }
        default:
            break;
    };
}


std::pair<std::unique_ptr<i16PointVector>, std::unique_ptr<vecShrTile>> PolyHelper::compute_vertices(
    std::unique_ptr<vecShrTile> neighbours, bool drawBackground, ColorEnum color,
    i16Point centroid, std::unique_ptr<i16PointVector> verticesConstruct
)
{
    // Compute vertices for the half sphere shape on the edges of the hexagon (to make look it rounder)
    std::unique_ptr<i16PointVector> verticesHalfSphere = std::make_unique<i16PointVector>();

    int i=0;
    for(i16PointVector::iterator it = verticesConstruct->begin(); it!=verticesConstruct->end(); ++it,i++){
        i16Point p1 = *it; i16Point p2 = *(std::next(it) == verticesConstruct->end() ? verticesConstruct->begin() : std::next(it));

        i16Point centroidNeighbourI = (*neighbours)[i]->get_centroid();
        ColorEnum typeNeighbourI = (*neighbours)[i]->get_color();
        i16Point centroidNeighbourII = (*neighbours)[(i+1)%6]->get_centroid();
        ColorEnum typeNeighbourII = (*neighbours)[(i+1)%6]->get_color();
        
        // Interpolation to make borders more round if the neighbour next to the edge p1p2 is transparent
        if(typeNeighbourI == EMPTY || (typeNeighbourI != color && !drawBackground)){
            construct_interpolation(p1, p2, verticesHalfSphere, 0.5f);
            verticesHalfSphere->push_back(p2);
        }

        // Need to connect the vertex to the neighbours if same colors
        if(typeNeighbourII == color || (drawBackground && typeNeighbourII != EMPTY)){

            // The vertex is surrounded by related neighbours
            if(typeNeighbourI == color || (drawBackground && typeNeighbourI != EMPTY)){
                vect vectToCentroidI = (centroidNeighbourI - centroid)/5;
                vect vectToCentroidII = (centroidNeighbourII - centroid)/5;

                i16Point p = p2 + vectToCentroidI + vectToCentroidII;
                verticesHalfSphere->push_back(p);
            } 

            // The vertex is surrounded by a unrelated neighhbour and a related neighbour (anticlockwise)
            else{
                vect vectToCentroidII = (centroidNeighbourII - p2)/3;

                i16Point p = p2 + vectToCentroidII;
                verticesHalfSphere->push_back(p);
            }
        }

        // The vertex is surrounded by a related neighhbour and a unrelated neighbour (anticlockwise)
        if((typeNeighbourI == color && typeNeighbourII != color) || (typeNeighbourI != EMPTY && typeNeighbourII == EMPTY && drawBackground)){
            vect vectToCentroidI = (centroidNeighbourI - p2)/3;

            i16Point p = p2 + vectToCentroidI;
            verticesHalfSphere->push_back(p);
            verticesHalfSphere->push_back(p2);
        }
    }

    return {std::move(verticesHalfSphere), std::move(neighbours)};
}


void PolyHelper::draw_palisade(shrTile targetTile, std::unique_ptr<std::vector<bool>> strongholdNeighbours){
    auto lambda_tex_palisade_choice = [](uint8_t index){
        std::string texName;

        switch(index){
            case 0:
                texName = "top_palisade";
                break;
            case 1:
                texName = "bottom_palisade";
                break;
            case 2:
                texName = "LT_corner_palisade";
                break;
            case 3:
                texName = "LB_corner_palisade";
                break;
            case 4:
                texName = "RT_corner_palisade";
                break;
            case 5:
                texName = "RB_corner_palisade";
                break;
        };

        return texName;
    };

    auto lambda_draw_stronghold_tex = [this, lambda_tex_palisade_choice, targetTile](int index){
        _texHelper->display_texture(
            lambda_tex_palisade_choice(index),
            targetTile->get_centroid(),
            {0.f,0.f},
            1.f,
            1.f,
            true,
            1.2f
        );
    };

    // bool strongholfTarget = (*strongholdNeighbours)[6];
    // if(strongholfTarget){
    //     // Both neighbours aren't a stronghold
    //     if(!(*strongholdNeighbours)[0] && !(*strongholdNeighbours)[5]){
    //         lambda_draw_stronghold_tex(1);
    //     }

    //     // First neighbour anticlockwise is a stronghold
    //     else if((*strongholdNeighbours)[5] && !(*strongholdNeighbours)[0]){
    //         lambda_draw_stronghold_tex(5);
    //     }

    //     // Second neighbour anticlockwise is a stronghold
    //     else if((*strongholdNeighbours)[0] && !(*strongholdNeighbours)[5]){
    //         lambda_draw_stronghold_tex(3);
    //     }
    // }
        
        // for(int i=0; !strongholdNeighbours->empty(); i++){
        //     bool strongholdNeighbour = (strongholdNeighbours.get())[i];

        //     if(!i%2)
        //         _texHelper->display_texture(
        //             lambda_tex_palisade_choice(i),
        //             targetTile->get_centroid(),
        //             {0.f,0.f},
        //             1.f,
        //             1.f,
        //             true,
        //             1.f
        //         );
        // }
}


void PolyHelper::draw_poly(shrTile tile, DrawType drawType, DrawTypeLocation location,
    std::unique_ptr<vecShrTile> neighbours, std::unique_ptr<std::vector<bool>> strongholdNeighbours, 
    int8_t dragDropUnitStrength, int8_t strongestNeighbourStrength
){
    bool drawBackground = (location == DRAW_PERSPECTIVE);
    ColorEnum color = tile->get_color();
    ColorEnum colorFinal;

    bool drawUnit = false;
    HighlightEnum highlight = tile->get_highlight();
    bool connectedToCityHall = tile->get_connected();
    bool drawMarker = false;

    int16_t shrinkNb;
    if(highlight == HIGHLIGHT_VALUE && drawType == DRAW_NORMAL)
        shrinkNb = (*_rayHexagon)*0.25f;
    else
        shrinkNb = (*_rayHexagon)*0.10f;
    int16_t adj = (*_rayHexagon) * cos(M_PI/6) - shrinkNb;
    int16_t opp = (*_rayHexagon) * sin(M_PI/6) * sqrt(3)/2.f - shrinkNb;
    int16_t yRay = (*_rayHexagon)*sqrt(3)/2.f - shrinkNb;
    i16Point centroid = tile->get_centroid();
    int16_t yBackgroundOffset = 0;

    switch(location){
        case DRAW_PERSPECTIVE:
            yBackgroundOffset = yRay/5.f;
            break;
        default:
            break;
    }

    switch(drawType){
        case DRAW_BACK:
            colorFinal = MUD;
            yBackgroundOffset = yRay/5.f;
            break;
        case DRAW_NORMAL:{
            colorFinal = color;
            drawUnit = true;
            drawMarker = (highlight == MARKER_VALUE);

            if(connectedToCityHall)
                colorFinal = static_cast<ColorEnum>(color+1);

            break;
        }
        case DRAW_BORDER_W:{
            colorFinal = WAWE_BORDER_TILE;
            yBackgroundOffset += 2;
            break;
        }
        case DRAW_BORDER_B:{
            colorFinal = BLACK_BORDER_TILE;
            yBackgroundOffset += 2;
            break;
        }
        case DRAW_HIGHLIGHT:
            colorFinal = color;
            if(highlight == HIGHLIGHT_VALUE)
                    colorFinal = static_cast<ColorEnum>(color+2);
            break;
    }
    

    // Compute vertices of the hexagon
    int16_t yCenter = centroid.y + yBackgroundOffset;
    std::unique_ptr<i16PointVector> verticesConstruct = std::make_unique<i16PointVector>(
        std::initializer_list<i16Point>{ // Render from the one in the south of the hexagon, then anti-clockwise
            {               /*x*/ centroid.x, /*y*/ static_cast<int16_t>(yCenter+yRay)},
            {static_cast<int16_t>(centroid.x+adj) , static_cast<int16_t>(yCenter+opp)},
            {static_cast<int16_t>(centroid.x+adj) , static_cast<int16_t>(yCenter-opp)},
            {                     centroid.x      , static_cast<int16_t>(yCenter-yRay)},
            {static_cast<int16_t>(centroid.x-adj) , static_cast<int16_t>(yCenter-opp)},
            {static_cast<int16_t>(centroid.x-adj) , static_cast<int16_t>(yCenter+opp)}
        }
    );

    if(neighbours->size() != verticesConstruct->size()){
        std::cerr << "SdlWrapper::draw_poly : The list of neighbours isn't equal to 6 but to "<< neighbours->size() << "." << std::endl;
        exit(1);
    }

    // Draw the hexagon
    auto [newVertices, pNeighbours] = compute_vertices(std::move(neighbours), drawBackground, color, centroid, std::move(verticesConstruct));
    draw_poly_vertices(std::move(newVertices), (*_colorsUtils)[colorFinal], 255);

    // Draw palisade
    draw_palisade(tile, std::move(strongholdNeighbours));

    // Draw marker            
    if(drawMarker && ((strongestNeighbourStrength < dragDropUnitStrength) || dragDropUnitStrength == 4)){
        _texHelper->display_texture(
            "attack_marker",
            tile->get_centroid(),
            {0.f, 0.f},
            0.55f,
            0.55f,
            true,
            0.9f
        );
    }

    // Draw units on the hexagon
    std::shared_ptr<Unit> unit = tile->get_unit();
    if(drawUnit && unit != nullptr)
        draw_units(unit, centroid, tile->turn_bandit());
}