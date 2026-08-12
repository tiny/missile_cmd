/*
  ui_object.h
  user interface object for missile_cmd

  developer  tiny@solidice.com
  date       11 august 2026
  copyright  (c) 2026 solidice.com
*/
#pragma once

#include <stdint.h>
#include <raylib.h>
#include <raymath.h>
#include <map>

class UI_Object 
{
  protected:
    uint32_t   _id ;
    Vector2    _pos ;
    Vector2    _dir ;
    Vector2    _velocity ;
    bool       _is_dead ;

  public   :
  UI_Object() {
    _is_dead = false ;
  }
  virtual ~UI_Object() {
  }

  virtual void render() {} ;
  virtual void tick( double dtime ) {
    _pos += _dir * _velocity * dtime ;
  }
  void  set_id( uint32_t id ) { _id = id ; }
  virtual void  set_pos( Vector2 pos ) { _pos = pos ; }
  void  set_dir( Vector2 dir ) { _dir = dir ; }
  void  set_velocity( Vector2 velocity ) { _velocity = velocity ; }

  virtual bool  is_within( Vector2 pos ) {
    return (Vector2Distance(pos, _pos) < 2.0f) ;
  }
  virtual bool  hit_something() ;
  virtual bool  is_dead() { return _is_dead ; }
  uint32_t id() { return _id ; }
  Vector2 &pos() { return _pos ; }
} ; // class UI_Object

typedef std::map< uint32_t, UI_Object * > UI_Object_Map ;
typedef std::map< uint32_t, UI_Object * >::iterator UI_Object_Map_iter ;
typedef std::map< uint32_t, UI_Object * >::value_type UI_Object_Map_pair ;

class UI_Missile : public UI_Object
{
  protected:
    Vector2  _origin ;
    Vector2  _target ;
    float    _radius ;
    float    _max_radius ;
    double   _growth_rate ;
    bool     _is_detonating = false ;

  public   :
    UI_Missile() : UI_Object() {
      _radius = 1.0f ;
      _max_radius = 50.0f ;
      _growth_rate = 20.0f ;
    }
    virtual ~UI_Missile() {
    }

    void tick( double dtime ) override {
        if (_is_detonating) {
            _radius += _growth_rate * dtime ;
            if (_radius >= _max_radius) {
            _growth_rate *= -1.0f ;
            }
        }
        else if (hit_something()) {
            _is_detonating = true ;
        }
        else {
            UI_Object::tick(dtime) ;
        }
        if (_radius <= 0.0f) {
          _is_dead = true ;
        }
    }
    virtual void render() ;
    void  set_pos( Vector2 pos ) { _origin = pos ; UI_Object::set_pos(pos) ; }
    void  set_target( Vector2 target ) { _target = target ; 
        // set direction
        Vector2 dir = Vector2Subtract(_target, _origin) ;
        dir = Vector2Normalize(dir) ;
        set_dir(dir) ;
        // set velocity
        set_velocity({200.0f, 200.0f}) ;
    }
    virtual bool  hit_something() ;
    virtual bool  is_within( Vector2 pos ) {
        if (_is_detonating) {
            float dist = Vector2Distance(pos, _pos) ;
            return (dist <= _radius) ;
        }
        return UI_Object::is_within(pos) ;
    }
} ; // class UI_Missile