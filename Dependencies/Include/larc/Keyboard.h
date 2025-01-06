/// \file Keyboard.h
/// \brief Interface for the keyboard handler class LKeyboard.

#ifndef __L4RC_ENGINE_KEYBOARD_H__
#define __L4RC_ENGINE_KEYBOARD_H__

#include "WindowDesc.h"

/// \brief The keyboard handler.
///
/// This is a polled keyboard handler. Its GetState() function
/// must be called once per frame. The keyboard state from
/// the previous frame is retained so that queries can determine
/// whether a key changed state.

class LKeyboard: public LWindowDesc{
  static const int NUMKEYS = 256; ///< Number of keys on the keyboard.

  private:
    unsigned char m_pState[NUMKEYS]; ///< Space for current state of keys.
    unsigned char m_pOldState[NUMKEYS]; ///< Space for current state of keys.

    bool m_isScrollDown = false;
    bool m_isScrollUp = false;

    bool Trigger(const WPARAM, bool); ///< Check for key changing state.
    bool Trigger(bool); ///< Check for any key changing state.

  public:
    LKeyboard(); ///< Constructor.

    void GetState(); ///< Poll the keyboard state.

    const bool Down(const WPARAM) const; ///< Check for key down.

    bool TriggerDown(const WPARAM); ///< Check for key changing from up to down.
    bool TriggerUp(const WPARAM); ///< Check for key changing from down to up.
    
    bool TriggerDown(); ///< Check for any key changing from up to down.
    bool TriggerUp(); ///< Check for any key changing from down to up.

    bool ScrollUp() { return m_isScrollUp; }
    bool ScrollDown() { return m_isScrollDown; }
}; //LKeyboard

#endif //__L4RC_ENGINE_KEYBOARD_H__
