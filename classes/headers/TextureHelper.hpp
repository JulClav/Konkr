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
        
        void load_all();
        void free_all(){
            for(auto [id, tex] : _texturesLoader){
                SDL_DestroyTexture(tex);
            }
        }
        
        void display_texture(std::string tex_key, 
            i16Point center, vec2_t<float> offset, float wFactor, float hFactor, 
            bool affectedByZoom, float zoomFactor, std::optional<Uint8> alpha = std::nullopt
        );
        void increase_zoom(int16_t step){_zoom += step;}
        void decrease_zoom(int16_t step){_zoom -= step;}

        i16Point get_size_texture(std::string tex_key);

        void display_coin_stack(i16Point pos, bool posIsCenter, 
            int number, float wFactor, float hFactor, 
            bool affectedByZoom, std::optional<float> zoomFactor = std::nullopt, std::optional<float> yZoomFactor = std::nullopt
        );

    private:
        std::shared_ptr<SDL_Renderer> _renderer;
        std::string _assetsPath = "assets/";
        std::unordered_map<std::string, SDL_Texture*> _texturesLoader;
        int16_t _zoom = 0;

        void load_texture(std::string id, std::string filename);
        SDL_Texture* get_texture(std::string id);
};

#endif