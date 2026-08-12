/*
  ui_main.cpp
  main UI implementation for missile_cmd

  developer  tiny@solidice.com
  date       11 august 2026
  copyright  (c) 2026 solidice.com
*/
#include <cstdlib>
#include "ui_main.h"
#include <algorithm>
#include "centralcore.h" // definition of __now

void UI_Main::bring_out_yer_dead() 
{
  std::erase_if(
      _objects,
      [](const UI_Object_Map_pair &pair) {
          return (pair.second == nullptr) || (pair.second->is_dead());
      }
  );
} // UI_Main::bring_out_yer_dead

void UI_Main::draw_background() 
{
    DrawText("Loop is running!", 50, 100, 22, GREEN);
} // UI_Main::draw_background

void UI_Main::draw_cities() 
{
    // draw cities (not implemented in this snippet)
} // UI_Main::draw_cities

void UI_Main::draw_hud() 
{
    // draw fps
    DrawText(TextFormat("%i", GetFPS()), 10, 10, 20, GREEN);
    // draw score
} // UI_Main::draw_hud

void UI_Main::draw_objects() 
{
  for (UI_Object_Map_iter iter = _objects.begin(); iter != _objects.end(); ++iter) {
    UI_Object *obj = iter->second ;
    if (obj) {
        obj->render() ;
    }
  }
} // UI_Main::draw_objects

void UI_Main::spawn( UI_Object *obj ) 
{
    if (obj) {
        uint32_t id = _next_id++ ;
        obj->set_id(id) ;
        _objects[id] = obj ;
    }
} // UI_Main::spawn

void UI_Main::spawn_cycle() 
{
    if (__now <= _next_spawn_time) return ;

    // spawn new objects 
    for (int i = 0; i < 8; ++i) {
        UI_Missile *obj = new UI_Missile() ;
        double x = rand() % (1280 - 50) + 25 ;
        double y = 20 ;
        obj->set_pos({static_cast<float>(x), static_cast<float>(y)}) ;

        double x2 = rand() % (1280 -  50) + 25 ;
        double y2 = rand() % (1024 - 750) + 125 ;
        obj->set_target({static_cast<float>(x2), static_cast<float>(y2)}) ;

        spawn(obj) ;
    }

    // next cycle
    _next_spawn_time = __now + 4.0 ;
} // UI_Main::spawn_cycle

bool UI_Main::check_collision( UI_Object *obj ) 
{
    // check for collision with other objects 
    for (UI_Object_Map_iter iter = _objects.begin(); iter != _objects.end(); ++iter) {
        UI_Object *other = iter->second ;
        if (other && (other != obj) && other->is_within(obj->pos())) {
            // collision detected
            return true ;            
        }
    }
    return false ;
} // UI_Main::check_collision

int16_t UI_Main::init() 
{
    // initialize raylib
    InitWindow(1280, 1024, "missile_cmd");
    SetTargetFPS(60); 
    _next_spawn_time = __now + 1.0 ; // spawn first object after 3 second
    return 0 ;
} // UI_Main::init

void UI_Main::render() 
{
  BeginDrawing();
    ClearBackground(BLACK);

    draw_background() ;
    draw_cities() ;
    draw_objects() ;
    draw_hud() ;

  EndDrawing();
} // UI_Main::render

void UI_Main::tick( double dtime ) 
{
    spawn_cycle() ;

    for (UI_Object_Map_iter iter = _objects.begin(); iter != _objects.end(); ++iter) {
        UI_Object *obj = iter->second ;
        if (obj) {
            obj->tick( dtime ) ;
        }
    }
} // UI_Main::tick

void UI_Main::shutdown() 
{
    // clean up all objects
    for (UI_Object_Map_iter iter = _objects.begin(); iter != _objects.end(); ++iter) {
        UI_Object *obj = iter->second ;
        if (obj) {
            delete obj ;
            obj = nullptr ;            
        }
    }
    _objects.clear() ;
} // UI_Main::shutdown
