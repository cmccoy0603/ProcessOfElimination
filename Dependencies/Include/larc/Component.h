/// \file Component.h
/// \brief Interface for the component class LComponent.

#ifndef __L4RC_ENGINE_COMPONENT_H__
#define __L4RC_ENGINE_COMPONENT_H__

//some forward declarations to make the compiler less stroppy

class LTimer;
class LRandom;
class LKeyboard;
class LXBoxController;
class LSound;

/// \brief The component accessor.
///
/// This singleton class encapsulates the components commonly needed to create
/// a game: A timer, a PRNG, an audio player, a keyboard handler, and a
/// controller handler. Classes that need these pointers simply need to be
/// derived from LComponent. 

class LComponent{
  protected:
    static LTimer* m_pTimer; ///< Pointer to a timer.
    static LRandom* m_pRandom; ///< Pointer to a PRNG.
    static LKeyboard* m_pKeyboard; ///< Pointer to a keyboard handler.
    static LXBoxController* m_pController; ///< Pointer to a XBox controller.
    static LSound* m_pAudio; ///< Pointer to an audio player.
}; //LComponent

#endif //__L4RC_ENGINE_COMPONENT_H__