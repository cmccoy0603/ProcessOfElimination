/// \file Controller.h
/// \brief Interface for the XBox 360 controller class LXBoxController.

#ifndef __L4RC_ENGINE_CONTROLLER_H__
#define __L4RC_ENGINE_CONTROLLER_H__

#include <windows.h>
#include <XInput.h>

#include "Defines.h"

/// \brief The XBox 360 controller class.
///
/// Polled controller class providing access to control states and
/// whether whether buttons have toggled (were up and went down)
/// since the last frame.

class LXBoxController{
  protected:
    XINPUT_STATE m_strState; ///< Controller's current state (polled each frame).
    
    bool m_bButtonADown = false; ///< A button is down.
    bool m_bButtonBDown = false; ///< B button is down.
    bool m_bButtonXDown = false; ///< X button is down.
    bool m_bButtonYDown = false; ///< Y button is down.
    bool m_bButtonLSDown = false; ///< Left shoulder button is down.
    bool m_bButtonRSDown = false; ///< Right shoulder button is down.

    const bool ButtonDown(DWORD)  const; ///< Check button state.

  public:
    void GetState(); ///< Get controller's current state.
    bool IsConnected(); ///< Query whether controller is connected.
    void Vibrate(WORD=0, WORD=0); ///< Set left and right rumble.
    
    const Vector2 GetRThumb() const; ///< Get position of right thumb stick.
    const Vector2 GetLThumb() const; ///< Get position of left thumb stick.
    
    const float GetRTrigger() const; ///< Get position of right trigger.
    const float GetLTrigger() const; ///< Get position of left trigger.

    const bool GetButtonAToggle(); ///< Get button A toggle state.
    const bool GetButtonBToggle(); ///< Get button B toggle state.
    const bool GetButtonXToggle(); ///< Get button X toggle state.
    const bool GetButtonYToggle(); ///< Get button Y toggle state.
    
    const bool GetDPadRight() const; ///< Get digital pad right button state.
    const bool GetDPadLeft() const; ///< Get digital pad left button state.
    const bool GetDPadUp() const; ///< Get digital pad up button state.
    const bool GetDPadDown() const; ///< Get digital pad down button state.
    
    const bool GetButtonRSToggle(); ///< Get right shoulder button toggle.
    const bool GetButtonLSToggle(); ///< Get left shoulder button toggle.
}; //LXBoxController

#endif //__L4RC_ENGINE_CONTROLLER_H__
