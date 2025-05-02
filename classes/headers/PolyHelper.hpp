#ifndef POLY_HELPER_HPP
#define POLY_HELPER_HPP

#include <SDL.h>
#include <SDL2_gfxPrimitives.h>
#include <SDL2/SDL_image.h>

#include "globalInclude.hpp"
#include "Tile.hpp"
#include "HudHelper.hpp"

#define __ANIM_UNITS_MAX_OFFSET_GENTLE 10
#define __ANIM_UNITS_MAX_OFFSET 6
#define __ANIM_UNITS_STEP 3
#define __ANIM_UNITS_STEP_GENTLE 1
#define __ANIM_UNITS_CLOCK_UPDATE 6

/// @brief Enumeration of the different type of drawing we can use to draw a tile
enum DrawType{
    DRAW_BACK,
    DRAW_NORMAL,
    DRAW_BORDER_W,
    DRAW_BORDER_B,
    DRAW_HIGHLIGHT
};

/// @brief Enumeration of the depth of a tile
enum DrawTypeLocation{
    DRAW_FLAT,
    DRAW_PERSPECTIVE
};

/// @brief Class that help the SdlWrapper to draw all needed polygon shape with SDL2 library
class PolyHelper{
    public:
        PolyHelper(
            std::shared_ptr<SDL_Renderer> renderer, std::shared_ptr<int> animClock, 
            std::shared_ptr<TextureHelper> texHelper,  std::shared_ptr<int16_t> rayHexagon,
            std::shared_ptr<std::map<enum ColorEnum,std::vector<uint8_t>>> colorsUtils)
        : _renderer(renderer), _rayHexagon(rayHexagon), _animClock(animClock), _texHelper(texHelper), _colorsUtils(colorsUtils){}

        ~PolyHelper() = default;

        /// @brief Draw a tile
        /// @param tile Tile we want to draw
        /// @param drawType Type of the drawing
        /// @param location Type of depth in the drawing
        /// @param neighbours Neighbours of the tile
        /// @param strongholdNeighbour If the tile is a stronghold
        /// @param dragDropUnitStrength Strength of the unit drag drop unit
        /// @param strongestNeighbourStrength Strength of the strongest neighbour around the tile
        void draw_poly(shrTile tile, DrawType drawType, DrawTypeLocation location,
            std::unique_ptr<vecShrTile> neighbours, bool strongholdNeighbour,
            int8_t dragDropUnitStrength, int8_t strongestNeighbourStrength
        );

    private:
        /// @brief So SdlWrapper documentation
        std::shared_ptr<SDL_Renderer> _renderer;
        /// @brief Clock for the animation
        std::shared_ptr<int> _animClock;
        std::shared_ptr<TextureHelper> _texHelper;
        /// @brief So SdlWrapper documentation
        std::shared_ptr<std::map<enum ColorEnum,std::vector<uint8_t>>> _colorsUtils;
        /// @brief So SdlWrapper documentation
        std::shared_ptr<int16_t> _rayHexagon;

        /// @brief Radius of the arc between the 6 points of a hexagon (tile)
        float _radiusHalfCircle = 0.35f;

        /// @brief Compute all vertices for a good rounded hexagone
        /// @param neighbours Neighbours of the tile we want to draw
        /// @param drawBackground if we want to draw a Mud background color
        /// @param color Color of the tile
        /// @param centroid Centroid of the tile we want to draw
        /// @param verticesConstruct Constructions points
        /// @return A pair of the computed vertices and neighbours tile
        std::pair<std::unique_ptr<i16PointVector>, std::unique_ptr<vecShrTile>> compute_vertices(
            std::unique_ptr<vecShrTile> neighbours, bool drawBackground, ColorEnum color,
            i16Point centroid, std::unique_ptr<i16PointVector> verticesConstruct
        );

        /// @brief Construct an interpolation from two points p1 p2 and a third between each with a displacement orthogonal at the vector from p1 to p2
        /// @param p1 i16Point, origin
        /// @param p2 i16Point, final
        /// @param vertices The interpolated vertices are push back in this vector of i16Point.
        /// @param factorVect Factor of the displacement of the half vertex computed between p1 and p2
        void construct_interpolation(i16Point p1, i16Point p2, std::unique_ptr<i16PointVector>& vertices, float factorVect);

        /// @brief Draw a hexagone from a vector of vertex
        /// @param vertices A vector of vertex, shape of the hexagon
        /// @param color Color RGB [0,255]
        /// @param alpha Alpha [0,255]
        void draw_poly_vertices(std::unique_ptr<i16PointVector> vertices, std::vector<uint8_t> color, uint8_t alpha);

        /// @brief Draw a unit
        /// @param unit Unit we want to draw
        /// @param centroid Centroid of owner tile
        /// @param turnBandit If next turn, the unit will turn into a bandit
        void draw_units(std::shared_ptr<Unit> unit, i16Point centroid, bool turnBandit);

        /// @brief Draw shield to represent a stronghold
        /// @param centroid Centroid of where we want to draw
        /// @param color Color of the shield
        void draw_shield(i16Point centroid, ColorEnum color);        
};

#endif