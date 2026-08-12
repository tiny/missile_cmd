/*
  main.cpp
  main source file for missile_cmd

  developer  tiny@solidice.com
  date       11 august 2026
  copyright  (c) 2026 solidice.com
*/
#include <stdio.h>
#include <stdint.h>
#include "centralcore.h"

int main(int argc, char *argv[])
{
    CentralCore &core = CentralCore::instance() ;

    if (core.process_args( argc, argv ) != 0) { return -1 ; }
    if (core.init() != 0) { return -1 ; }
    core.run_loop() ;
    core.shutdown() ;
    return 0;
} // :: main

