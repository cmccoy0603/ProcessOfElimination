/// \file Timer.h
/// \brief Interface for the timer LTimer.
///
/// I can't take much credit for this because it's adapted from Microsoft demos.

#ifndef __L4RC_ENGINE_TIMER_H__
#define __L4RC_ENGINE_TIMER_H__

#include <algorithm>
#include "WindowDesc.h"

/// \brief The timer class.
///
/// The timer class allows you to measure frame time and total time. It has
/// a Tick function that you should call once per frame with the code that you
/// want executed once per frame as a parameter. The timer can be set into
/// fixed timestep mode in which the frame time reported is always fixed. This
/// is important in physics games since locking to the monitor frame rate is
/// bound to give you unequal frame times because monitor frequency is almost
/// always not what you expect. For example, a monitor advertized at 60Hz (which
/// Windows will report is 60Hz) may actually be 59.3Hz.

class LTimer: LWindowDesc{
  private: //member constants
    static const uint64_t m_nTicksPerSec = 10000000; ///< Integer format represents time using 10,000,000 ticks per second.

  protected: //member variables
    LARGE_INTEGER m_qpcFrequency = {0}; ///< Performance counter frequency in QPC units.
    LARGE_INTEGER m_qpcLastTime = {0}; ///< Performance counter time in QPC units.
    uint64_t m_qpcMaxDelta = 0; ///< Performance counter maximum time interval in QPC units.
    uint64_t m_qpcSecondCounter = 0; ///< Performance counter second counter in QPC units.

    uint64_t m_nElapsedTicks = 0; ///< Elapsed ticks in current frame.
    uint64_t m_nTotalTicks = 0; ///< Total ticks since program started.
    uint64_t m_nLeftOverTicks = 0; ///< For fixed timestep calculations.

    uint32_t m_nFrameCount = 0; ///< Total number of frames.
    uint32_t m_nFramesPerSec = 0; ///< Number of frames per second.
    uint32_t m_nFramesThisSec = 0; ///< Number of frames so far in current second.

    bool m_bFixedTimeStep = false; ///< Whether in fixed timestep mode.
    uint64_t m_nTargetTicks = 0; ///< Desired ticks per frame (fixed timestep mode).

    uint64_t m_nTimeDelta = 0; ///< Local variable for time interval.
    
  protected: //helper functions
    void ResetElapsedTime(); ///< Reset elapsed time in fixed timestep mode.

    static double TicksToSeconds(uint64_t); ///< Convert ticks to seconds.
    static uint64_t SecondsToTicks(double); ///< Convert seconds to ticks.

    template<typename t> void FixedTimeStepTick(const t&); ///< One time tick in fixed timestep mode.
    template<typename t> void VariableTimeStepTick(const t&); ///< One time tick in variable timestep mode.

  public:
    LTimer(); ///< Constructor.

    template<typename t> void Tick(const t&); ///< One tick per frame.

    const float GetFrameTime() const; ///< Get time in seconds since last Tick.

    const float GetTime() const;///< Get current time in seconds.
   
    const uint32_t GetFrameCount() const; ///< Get total number of frames since start of the program. 
    const uint32_t GetFPS() const; ///< Get the current framerate.

    void SetFixedTimeStep(bool=true); ///< Set fixed or variable timestep mode.
    void SetFrameTime(double); ///< Set desired seconds per frame.
}; //LTimer

////////////////////////////////////////////////////////////////////////////////
//Templated member functions that to be in this header file.

/// Process one time tick, either fixed or variable rate.
/// \param update Function to be called once per tick.

template<typename t> void LTimer::Tick(const t& update){
  if(m_bExitSizeMove){ //player has potentially moved the window to another monitor
    ResetElapsedTime();
    m_bExitSizeMove = false;
  } //if

  //get current time

  LARGE_INTEGER currentTime;
  QueryPerformanceCounter(&currentTime);
  
  //process current time into various member variables

  m_nTimeDelta = currentTime.QuadPart - m_qpcLastTime.QuadPart;
  m_nTimeDelta = std::min<uint64_t>(m_nTimeDelta, m_qpcMaxDelta); //clamp time deltas (e.g. after paused in the debugger)

  m_qpcLastTime = currentTime;
  m_qpcSecondCounter += m_nTimeDelta;

  m_nTimeDelta *= m_nTicksPerSec;
  m_nTimeDelta /= m_qpcFrequency.QuadPart;

  const uint32_t lastFrameCount = m_nFrameCount;

  //perform a time step

  if(m_bFixedTimeStep) 
    FixedTimeStepTick([&](){update();});
  else VariableTimeStepTick([&](){update();});

  //track the framerate

  if(m_nFrameCount != lastFrameCount)
    m_nFramesThisSec++;

  if(m_qpcSecondCounter >= static_cast<uint64_t>(m_qpcFrequency.QuadPart)){
    m_nFramesPerSec = m_nFramesThisSec;
    m_nFramesThisSec = 0;
    m_qpcSecondCounter %= m_qpcFrequency.QuadPart;
  } //if
} //Tick

/// Process one time tick, variable rate.
/// \param update Function to be called once per tick.

template<typename t> void LTimer::VariableTimeStepTick(const t& update){    
  m_nElapsedTicks = m_nTimeDelta;
  m_nTotalTicks += m_nTimeDelta;
  m_nLeftOverTicks = 0;
  m_nFrameCount++;

  update();
} //VariableTimeStepTick

/// Process one time tick, fixed rate.
/// If the app is running very close to the target elapsed time (within 1/4 of a
/// millisecond) just clamp the clock to exactly match the target value. This 
/// prevents tiny and irrelevant errors from accumulating over time. Without this
/// clamping, a game that requested a 60 fps fixed update, running with vsync
/// enabled on a 59.94 NTSC display, would eventually accumulate enough tiny
/// errors that it would drop a frame. It is better to just round 
/// small deviations down to zero to leave things running smoothly.
/// \param update Function to be called once per tick.

template<typename t> void LTimer::FixedTimeStepTick(const t& update){
  uint64_t timeDelta = m_nTimeDelta;

  if(abs(static_cast<int64_t>(timeDelta - m_nTargetTicks)) < m_nTicksPerSec/4000)
    timeDelta = m_nTargetTicks;

  m_nLeftOverTicks += timeDelta;

  while(m_nLeftOverTicks >= m_nTargetTicks){
    m_nElapsedTicks = m_nTargetTicks;
    m_nTotalTicks += m_nTargetTicks;
    m_nLeftOverTicks -= m_nTargetTicks;
    m_nFrameCount++;

    update();
  } //while
} //FixedTimeStepTick

#endif //__L4RC_ENGINE_TIMER_H__
