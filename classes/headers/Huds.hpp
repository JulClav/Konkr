#ifndef HUDS_HPP
#define HUDS_HPP

#include "globalInclude.hpp"

#define __ANIM_SPEED 8

/// @brief Name of the HUDs
enum BoxName{
    STATUS_BAR,
    TURN_BUTTON,
    REWIND_BUTTON,
    CITY_STAT,
    POURCENTAGE_BAR,
    END_GAME,
    QUIT_BUTTON,
    CITY_SHOP,
    SHOP_VILLAGER,
    SHOP_PIKEMEN,
    SHOP_KNIGHT,
    SHOP_HERO,
    SHOP_TOWER,
    IGNORE
};

typedef struct rtn_box{
    i16PointVector coords;
    BoxName name;
} Box;

/// @brief Anim axis
enum Axis{
    X,
    Y
};


/// @brief Represent a inexistent hud (a mock)
class FakeHud{
    public:
        FakeHud(){};
        ~FakeHud() = default;

        virtual i16Point get_current_pos(){return {0,0};}
        virtual bool get_status_anim(){return false;}
        virtual bool get_status(){return false;}
        virtual void change_status(){}
        virtual void change_status_true(){}
};


/// @brief Represent a static hud
class Hud : public FakeHud{
    public:
        Hud(bool statusOpenClose, i16Point topLeftPos)
        : _statusOpenClose(statusOpenClose),
        _topLeftPos(topLeftPos),
        FakeHud()
        {}
        ~Hud() = default;

        virtual i16Point get_current_pos() override {return _topLeftPos;}
        virtual bool get_status_anim() override {return false;}
        virtual bool get_status() override {return _statusOpenClose;}
        virtual void change_status() override {_statusOpenClose = !_statusOpenClose;}
        virtual void change_status_true() override {_statusOpenClose = true;}

    protected:
        bool _statusOpenClose; // false -> close | true -> open
        i16Point _topLeftPos = {0,0};
};


/// @brief Represent a hud that can move
class HudMoving : public Hud{
    public:
        HudMoving(bool statusOpenClose, bool statusAnimation, Axis axis, i16Point topLeftPosClose, i16Point size)
        : _size(size),
        _animAxis(axis),
        _statusAnim(statusAnimation),
        Hud(statusOpenClose, topLeftPosClose)
        {   
            if(_statusOpenClose)
                _currentPosMovingAxis = {_topLeftPos.x, _topLeftPos.y};
            else{
                switch(_animAxis){
                    case X:
                        _currentPosMovingAxis = {static_cast<int16_t>(_topLeftPos.x - _size.x), _topLeftPos.y};
                        break;
                    case Y:
                        _currentPosMovingAxis = {_topLeftPos.x, static_cast<int16_t>(_topLeftPos.y + _size.y)};
                        break;
                }
            }                
        }

        virtual i16Point get_current_pos() override {
            if(_statusAnim){
                int16_t stopValue = 0;
                int16_t newValue = 0;
        
                if(_statusOpenClose){ // Open
                    switch(_animAxis){
                        case X:
                            stopValue = _topLeftPos.x;
                            newValue = std::min(static_cast<int16_t>(_currentPosMovingAxis.x+__ANIM_SPEED), stopValue);
                            _currentPosMovingAxis.x = newValue;
                            break;
                        case Y:
                            stopValue = _topLeftPos.y;
                            newValue = std::min(static_cast<int16_t>(_currentPosMovingAxis.y+__ANIM_SPEED), stopValue);
                            _currentPosMovingAxis.y = newValue;
                            break;
                    }
                }
                else{ // Close
                    switch(_animAxis){
                        case X:
                            stopValue = _topLeftPos.x - _size.x;
                            newValue = std::max(static_cast<int16_t>(_currentPosMovingAxis.x-__ANIM_SPEED), stopValue);
                            _currentPosMovingAxis.x = newValue;
                            break;
                        case Y:
                            stopValue = _topLeftPos.y - _size.y;
                            newValue = std::max(static_cast<int16_t>(_currentPosMovingAxis.y-__ANIM_SPEED), stopValue);
                            _currentPosMovingAxis.y = newValue;
                            break;
                    }
                }
        
                if(stopValue == newValue)
                    _statusAnim = false;
            }
        
            return _currentPosMovingAxis;
        }

        virtual bool get_status_anim() override {return _statusAnim;}
        virtual void change_status() override {
            _statusOpenClose = !_statusOpenClose;
            _statusAnim = true;
        }

        virtual void change_status_true(){_statusOpenClose = true; _statusAnim = true;}

    private:
        i16Point _size;
        Axis _animAxis;
        bool _statusAnim;
        i16Point _currentPosMovingAxis;
};


#endif