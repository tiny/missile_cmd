/*
  centralcore.cpp
  central core implementation for missile_cmd

  developer  tiny@solidice.com
  date       11 august 2026
  copyright  (c) 2026 solidice.com
*/
#include "centralcore.h"
#include <thread>
#include <chrono>
#include <algorithm>

double __now = 0.0 ;

CentralCore::CentralCore() 
{
} // CentralCore [ctor]

CentralCore::~CentralCore() 
{
} // CentralCore [dtor]

int16_t CentralCore::process_args( int argc, char *argv[] ) 
{
    return 0 ;
} // CentralCore::process_args

int16_t CentralCore::init() 
{
    __now = GetTime() ;
    if (_ui.init() != 0) return -1 ;
    _running = true ;
    return 0 ;
} // CentralCore::init

void CentralCore::run_loop() 
{
    double  last, dt ;

    last = GetTime() ;
    while (_running && !WindowShouldClose()) {
        __now = GetTime() ;
        dt = __now - last ;
        last = __now ;

        _ui.tick(dt);
        _ui.render();

        // Handle input and events (not implemented in this snippet)

        // wait 1ms
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }    
} // CentralCore::run_loop

void CentralCore::shutdown() 
{
    _ui.shutdown() ;
} // CentralCore::shutdown
