/// \file Window.h
/// \brief Interface for the window class LWindow.

#ifndef __L4RC_ENGINE_WINDOW_H__
#define __L4RC_ENGINE_WINDOW_H__

#include <Windows.h>

#include "Defines.h"
#include "tinyxml2.h"
#include "Settings.h"
#include "WindowDesc.h"

/// \brief The window class. 
///
/// LWindow handles Windows specific things. This will help you to keep the rest
/// of your code as OS-independent as possible. Gnarly things that it handles
/// includes making a window whose client area is a specific width and height,
/// and making sure that the window maintains its aspect ratio if the user is
/// brave enough to resize it by dragging on one of the window's edges or
/// corners.

class LWindow: 
  public LWindowDesc,
  public LSettingsManager{

  private:
    static LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM); ///< The Window Procedure.

  private:
    HWND CreateGameWindow(HINSTANCE); ///< Create default window.
    bool InitGameWindow(_In_ HINSTANCE);  ///< Initialize the game window.
    static void GetBorderSizes(int& w, int& h); ///< Get window border width and height.

    static void EnforceAspectRatio(WPARAM, RECT*); ///< Enforce aspect ratio.
    static void EnforceAspectRatio(MINMAXINFO*); ///< Enforce aspect ratio. 

    void OpenDebugConsole(); ///< Open debug console window.
    void CloseDebugConsole(); ///< Close debug console window.

  public:
    template<typename t0, typename t1, typename t2> int WinMain(
      _In_ HINSTANCE, bool, const t0&, const t1&, const t2&); ///< WinMain.
}; //LWindow

template<typename t0, typename t1, typename t2> 
int LWindow::WinMain(_In_ HINSTANCE hInst, bool console, const t0& init,
  const t1& update, const t2& close)
{
  if(console)OpenDebugConsole();

  if(!InitGameWindow(hInst))return 1;
  init(); 
  
  MSG msg = {0}; //current message

  while(msg.message != WM_QUIT){
    if(PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)){ 
      TranslateMessage(&msg);
      DispatchMessage(&msg); 
    } //if

    else update();
  } //while
  
  close();
  if(console)CloseDebugConsole();
  CoUninitialize();

  return (int)msg.wParam;
} //WinMain

#endif //__L4RC_ENGINE_WINDOW_H__
