#include "TextureHelper.hpp"

void TextureHelper::load_all(SDL_Renderer* renderer){
    std::cout << "  -> Loading textures...";

    for (const auto & entry : std::filesystem::directory_iterator("assets/")){
        std::string path = entry.path();

        std::size_t lengthDir = _assetsPath.length();
        std::size_t lengthFormat = 4;

        std::string filename = path.substr(lengthDir,path.length()-lengthDir);
        std::string filenameWithoutFormat = filename.substr(0,filename.length()-lengthFormat);
        load_texture(renderer, filenameWithoutFormat, filename);
    }

    std::cout << "OK" << std::endl ;
}


void TextureHelper::load_texture(SDL_Renderer* renderer, std::string id, std::string filename){
    SDL_Surface* surface = IMG_Load((_assetsPath + filename).c_str());
    if(!surface){
        std::cerr << "SdlWrapper::load_texture : Failed to load texture: " << filename << "." << std::endl;
        exit(1);
    }

    SDL_Texture* tex = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_FreeSurface(surface);

    if(!tex){
        std::cerr << "SdlWrapper::load_texture : Failed to create texture for " << filename << " | " << SDL_GetError() << std::endl;
        exit(1);
    }
        
    _texturesLoader.insert({id, tex});
}


SDL_Texture* TextureHelper::get_texture(std::string id){
    SDL_Texture* tex = _texturesLoader[id];
    if(tex == nullptr){
        std::cerr << "TextureHelper::load_texture : The given texture id \"" << id << "\" don't exist." << std::endl;
        exit(1);
    }
    return tex;
}


i16Point TextureHelper::get_size_texture(std::string tex_key){
    SDL_Texture* tex = get_texture(tex_key);

    int width, height;
    SDL_QueryTexture(tex, nullptr, nullptr, &width, &height);
    return {static_cast<int16_t>(width),static_cast<int16_t>(height)};
}


void TextureHelper::display_texture(SDL_Renderer* renderer, 
    std::string tex_key, i16Point center, vec2_t<float> offset, float wFactor, float hFactor,
    bool affectedByZoom, float zoomFactor,  std::optional<Uint8> alpha
){
    SDL_Texture* tex = get_texture(tex_key);
    i16Point dim = get_size_texture(tex_key);

    SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_BLEND);
    SDL_SetTextureAlphaMod(tex, alpha.value_or(255));

    int width = dim.x; int height = dim.y;

    i16Point size = {static_cast<int16_t>(width*wFactor), static_cast<int16_t>(height*hFactor)};
    if(affectedByZoom)
        size = {static_cast<int16_t>((size.x*(size.y+_zoom*zoomFactor))/(size.y)),static_cast<int16_t>(size.y+_zoom*zoomFactor)};
    
    i16Point topLeft = center - (size/2);

    SDL_Rect pos = {
        static_cast<int16_t>(topLeft.x+(size.x*offset.x)),
        static_cast<int16_t>(topLeft.y+(size.y*offset.y)),
        size.x,
        size.y
    };
    SDL_RenderCopy(renderer, tex, nullptr, &pos);

    SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_NONE);
}


void TextureHelper::display_coin_stack(SDL_Renderer* renderer, i16Point pos, bool posIsCenter, 
    int number, float wFactor, float hFactor, 
    bool affectedByZoom, float zoomFactor
){
    i16Point bottomCenterStack;
    i16Point sizeTex = get_size_texture("coin");
    sizeTex = {static_cast<int16_t>(sizeTex.x*wFactor), static_cast<int16_t>(sizeTex.y*hFactor)};
    i16Point sizeStack = sizeTex * (i16Point){1, static_cast<int16_t>((number==1)?number:((number/2)+1))};

    if(posIsCenter)
        bottomCenterStack = pos + (i16Point){0,static_cast<int16_t>(sizeStack.y/2)};
    else{
        bottomCenterStack = pos + (i16Point){static_cast<int16_t>(sizeStack.x/2),sizeStack.y};
    }

    for(int i=1; i<=number;i++){
        display_texture(
            renderer, "coin", 
            bottomCenterStack - (i16Point){0,static_cast<int16_t>(sizeTex.y/2*i)}, 
            {0.f,0.f}, wFactor, hFactor,
            affectedByZoom, zoomFactor
        );
    }

    // display_texture(
    //     renderer, "coin", 
    //     pos, 
    //     {0.f,0.f}, wFactor, hFactor,
    //     affectedByZoom, zoomFactor
    // );
}