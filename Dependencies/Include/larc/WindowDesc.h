/// \file WindowDesc.h
/// \brief Interface for the window descriptor LWindowDesc.

#ifndef __L4RC_ENGINE_WINDOWDESC_H__
#define __L4RC_ENGINE_WINDOWDESC_H__

#include <Windows.h>

#include "Defines.h"

/// \brief The window descriptor.
///
/// LWindowDesc is a singleton class containing the game's instance handle and
/// the window handle to the primary (in fact the only) window created by this
/// application. Making it a singleton class means that we can avoid passing its
/// member variables around as parameters, which makes the code minisculely
/// faster, and more importantly, reduces function clutter.

class LWindowDesc{
  protected: 
    static HWND m_Hwnd; ///< Window handle.
    static HINSTANCE m_hInst; ///< Instance handle.
    static bool m_bExitSizeMove; ///< User just finished moving/resizing window.
    static bool scrollUp;
    static bool scrollDown;
}; //LWindowDesc

#endif //__L4RC_ENGINE_WINDOWDESC_H__
