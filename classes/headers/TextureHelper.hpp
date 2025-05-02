#ifndef TEXTURE_HELPER_HPP
#define TEXTURE_HELPER_HPP

#include <SDL.h>
#include <SDL2_gfxPrimitives.h>
#include <SDL2/SDL_image.h>
#include <unordered_map>
#include <filesystem>

#include "globalInclude.hpp"
#include <optional>

/////////////////////////////////////////////////////////////////////////
///////////////////////       TextureHelper       ///////////////////////
/////////////////////////////////////////////////////////////////////////

/// @brief Helper of the SdlWrapper class to storage and render image assets
class TextureHelper{
    public:
        TextureHelper(std::shared_ptr<SDL_Renderer> renderer): _renderer(renderer){load_all();}
        ~TextureHelper() = default;
        
        /// @brief Load all textures of the png in the _assetsPath directory
        void load_all();
        /// @brief Free the memory of all loaded textures
        void free_all(){
            for(auto [id, tex] : _texturesLoader){
                SDL_DestroyTexture(tex);
            }
        }
        
        /// @brief Display a given texture
        /// @param tex_key Key of the texture
        /// @param center Center position of the texture
        /// @param offset XY offset on the center
        /// @param wFactor Width factor
        /// @param hFactor Height factor
        /// @param affectedByZoom If the textures are affected by the zoom
        /// @param zoomFactor Zoom factor
        /// @param alpha optional transparency 
        void display_texture(std::string tex_key, 
            i16Point center, vec2_t<float> offset, float wFactor, float hFactor, 
            bool affectedByZoom, float zoomFactor, std::optional<Uint8> alpha = std::nullopt
        );

        void increase_zoom(int16_t step){_zoom += step;}
        void decrease_zoom(int16_t step){_zoom -= step;}

        /// @brief Get the size of a texture
        /// @param tex_key Key of the loaded texture
        /// @return width and height of the given texture
        i16Point get_size_texture(std::string tex_key);

        /// @brief Display a stack of coins
        /// @param pos Position of the stack
        /// @param posIsCenter Define if pos is the center, otherwise the bottom of the stack
        /// @param number Number of coins
        /// @param wFactor Factor of the width size
        /// @param hFactor Factor of the height size
        /// @param affectedByZoom If the textures are affected by the zoom
        /// @param zoomFactor Zoom factor
        /// @param yZoomFactor optional Y zoom factor
        void display_coin_stack(i16Point pos, bool posIsCenter, 
            int number, float wFactor, float hFactor, 
            bool affectedByZoom, std::optional<float> zoomFactor = std::nullopt, std::optional<float> yZoomFactor = std::nullopt
        );

    private:
        /// @brief So SdlWrapper documentation
        std::shared_ptr<SDL_Renderer> _renderer;
        std::string _assetsPath = "assets/";
        /// @brief All loaded textures in the _assetsPath directory
        std::unordered_map<std::string, SDL_Texture*> _texturesLoader;
        /// @brief Current zoom
        int16_t _zoom = 0;

        /// @brief Load a texture
        /// @param id Register key of the futur texture
        /// @param filename Name of the texture
        void load_texture(std::string id, std::string filename);

        /// @brief Get a loaded texture
        /// @param id Key of the texture
        /// @return SDL_Texture pointer
        SDL_Texture* get_texture(std::string id);
};

#endif