/// \file BaseObjectManager.h
/// \brief Interface for the baseobject manager LBaseObjectManager.

#ifndef __L4RC_ENGINE_BASEOBJECTMANAGER_H__
#define __L4RC_ENGINE_BASEOBJECTMANAGER_H__

#include <list>

#include "Component.h"
#include "Settings.h"

/// \brief The base object manager.
///
/// A list of game objects with some basic management functions and broad
/// phase collision detection and response. This class is templated so that
/// it can be used to manage game objects declared in individual games. Your
/// game should instantiate it with your game object class, which must be
/// derived from LBaseGameObject.
/// \tparam obj Object class.

template <class obj>
class LBaseObjectManager: 
  public LComponent,
  public LSettings{

  protected:
    std::list<obj*> m_stdObjectList; ///< The object list.

    virtual void BroadPhase(); ///< Broad phase.
    virtual void NarrowPhase(obj*, obj*); ///< Narrow phase.
    virtual void CullDeadObjects(); ///< Cull dead objects.

  public:
    LBaseObjectManager(); ///< Constructor.
    ~LBaseObjectManager(); ///< Destructor.

    virtual void clear(); ///< Reset to empty and delete all objects.
    virtual void move(); ///< Move all objects.
    virtual void draw(); ///< Draw all objects.
}; //LBaseObjectManager

///////////////////////////////////////////////////////////////////////////////
//LBaseObjectManager code

/// Default constructor, which does nothing.
/// \tparam obj Object class.

template<class obj>
LBaseObjectManager<obj>::LBaseObjectManager(){
} //constructor

/// Destructor deletes all of the objects in the object list.
/// \tparam obj Object class.

template<class obj>
LBaseObjectManager<obj>::~LBaseObjectManager(){
  for(auto const& p: m_stdObjectList) //for each object
    delete p; //delete object
} //destructor

/// Delete all of the object instances pointed to by the object list, then
/// clear the object list of all pointers so that the object list is empty.
/// \tparam obj Object class.

template<class obj>
void LBaseObjectManager<obj>::clear(){
  for(auto const& p: m_stdObjectList)delete p; //delete all objects
  m_stdObjectList.clear(); //clear the object list
} //clear

/// Move all objects by iterating through all objects in the object list and
/// calling their draw functions.
/// \tparam obj Object class.

template<class obj>
void LBaseObjectManager<obj>::draw(){
  for(auto const& p: m_stdObjectList) //for each object
    p->draw(); //draw it
} //draw

/// Move all objects by iterating through all objects in the object list and
/// calling their move functions. Perform broad phase collision detection
/// and response, then delete any dead objects from the object list.
/// \tparam obj Object class.

template<class obj>
void LBaseObjectManager<obj>::move(){
  for(auto const& p: m_stdObjectList) //for each object
    p->move(); //move it

  BroadPhase(); //broad phase collision detection and response
  CullDeadObjects(); //remove dead objects from object list
} //move

/// Iterate through the objects and check whether each one is ready to delete.
/// If so, then delete it and remove its pointer from the object list.
/// \tparam obj Object class.

template<class obj>
void LBaseObjectManager<obj>::CullDeadObjects(){
  for(auto i=m_stdObjectList.begin(); i!=m_stdObjectList.end();){
    if((*i)->IsReadyToDelete()){ //object is ready to delete
      delete *i; //delete object
      i = m_stdObjectList.erase(i); //remove from object list and advance
    } //if
      
    else ++i; //not dead, so advance 
  } //for
} //CullDeadObjects

/// Perform collision detection and response for all objects with another
/// object, making sure that each pair of objects is processed only once.
/// \tparam obj Object class.

template<class obj>
void LBaseObjectManager<obj>::BroadPhase(){
  for(auto i=m_stdObjectList.begin(); i!=m_stdObjectList.end(); i++) //for each object
    for(auto j=next(i); j!=m_stdObjectList.end(); j++) //for each later object
      NarrowPhase(*i, *j); //do narrow phase collision detection and response
} //BroadPhase

/// Perform collision detection and response for a pair of objects. This function
/// is a stub.
/// \param p0 Pointer to the first object.
/// \param p1 Pointer to the second object.
/// \tparam obj Object class.

template<class obj>
void LBaseObjectManager<obj>::NarrowPhase(obj* p0, obj* p1){
  //stub
} //NarrowPhase

#endif //__L4RC_ENGINE_BASEOBJECTMANAGER_H__
