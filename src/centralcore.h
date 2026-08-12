/*
  centralcore.h
  central core header for missile_cmd

  developer  tiny@solidice.com
  date       11 august 2026
  copyright  (c) 2026 solidice.com
*/
#pragma once

#include "ui_main.h"

// singleton class for central core of missile_cmd
// this class is responsible for managing the main game loop and coordinating the various subsystems of the game
//
class CentralCore
{
  protected :
    UI_Main         _ui ;
    bool            _running = false ;

    CentralCore() ;

  public    :
    ~CentralCore() ;

    int16_t process_args( int argc, char *argv[] ) ;
    int16_t init() ;
    void    run_loop() ;
    void    shutdown() ;

    UI_Main &ui() { return _ui ; }

    static CentralCore &instance() {
        static CentralCore instance ;
        return instance ;
    }
} ; // class CentralCore

extern double __now ; // global variable holding 'now'
