/*
  ui_main.h
  main UI header for missile_cmd

  developer  tiny@solidice.com
  date       11 august 2026
  copyright  (c) 2026 solidice.com
*/
#pragma once

#include "ui_object.h"

class UI_Main 
{
  protected:
    UI_Object_Map   _objects ;
    uint32_t        _next_id = 100 ;
    double          _next_spawn_time = 0.0 ;

    void bring_out_yer_dead() ;

    void draw_background() ;
    void draw_cities() ;
    void draw_hud() ;
    void draw_objects() ;
    void spawn( UI_Object *obj ) ; // newly created object
    void spawn_cycle() ;

  public    :
    UI_Main() {}
    ~UI_Main() {}

    bool    check_collision( UI_Object *obj ) ;
    int16_t init() ;
    void    render() ;
    void    tick( double dtime ) ;
    void    shutdown() ;
} ; // class UI_Main