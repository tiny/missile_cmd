/*
  ui_object.cpp
  user interface object for missile_cmd

  developer  tiny@solidice.com
  date       11 august 2026
  copyright  (c) 2026 solidice.com
*/
#include "ui_object.h"
#include "centralcore.h"

bool UI_Object::hit_something() 
{
    CentralCore &core = CentralCore::instance() ;

    core.ui().check_collision( this ) ;
    return false ;
} // UI_Object::hit_something


void UI_Missile::render() 
{
    if (_is_detonating) {
        DrawCircleV(_pos, _radius, WHITE) ;
    } else {
        DrawLineEx(_origin, _pos, 2.0f, RED) ;
    }
} // UI_Missile::render

bool UI_Missile::hit_something() {
    CentralCore &core = CentralCore::instance() ;

    if (Vector2Distance(_target, _pos) < 5.0f) {
        _is_detonating = true ;
    }

    core.ui().check_collision( this ) ;
    return false ;
} // UI_Missile::hit_something


