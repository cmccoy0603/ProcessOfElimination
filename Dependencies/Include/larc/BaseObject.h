/// \file BaseObject.h
/// \brief Interface for the basic game object class LBaseObject.

#ifndef __L4RC_ENGINE_BASEOBJECT_H__
#define __L4RC_ENGINE_BASEOBJECT_H__

#include "Component.h"
#include "SpriteDesc.h"
#include "BaseObjectManager.h"

/// \brief The basic game object. 
///
/// `LBaseObject` is a basic object containing the necessary functions and
/// data for managing the object list, plus virtual function stubs for moving
/// and drawing during animation. You should derive the object classes in your
/// game from this class. It is designed for use with an object manager derived
/// from `LBaseObjectManager`. Simply set `m_bDead` to true when the object
/// is dead so that it can be cleaned up and deleted from the object list
/// automatically in the next frame.

class LBaseObject:
  public LComponent,
  public LSpriteDesc2D
{
  protected:
    bool m_bDead = false; ///< Is ready to delete from object list.

  public:
    template<class t> LBaseObject(t, const Vector2&); ///< Constructor.

    virtual void move(); ///< Move object stub.
    virtual void draw(); ///< Draw object stub.
    const bool IsReadyToDelete() const; ///< Is ready to be deleted from object list.
}; //LBaseObject

///////////////////////////////////////////////////////////////////////////////

/// \tparam t Sprite enumerated type.
/// \param e Sprite type.
/// \param p Initial position of object.

template<class t> LBaseObject::LBaseObject(t e, const Vector2& p){ 
  m_nSpriteIndex = (UINT)e;
  m_vPos = p; 
} //constructor

#endif //__L4RC_ENGINE_BASEOBJECT_H__
