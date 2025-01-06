/// \file EventTimer.h
/// \brief Interface for the event timer class LEventTimer.

#include "Component.h"

#ifndef __L4RC_ENGINE_EVENTTIMER_H__
#define __L4RC_ENGINE_EVENTTIMER_H__

/// \brief The event timer.
///
/// The event timer triggers regularly with a random delay time that consists
/// of a fixed component and a variable component. The current delay time,
/// which is computed each time the event is triggered, is computed to be the
/// fixed delay component plus a random fraction of the variable delay
/// component. Function Triggered() must be called at least once per frame
/// to query and update the event.

class LEventTimer: public LComponent{
  protected:
    float m_fLastEvent = 0; ///< Last time event triggered.
    float m_fCurDelay = 0; ///< Current delay to next trigger.

    float m_fFixedDelay = 0; ///< Fixed component of delay time.
    float m_fVbleDelay = 0; ///< Variable component of delay time.

  public:
    LEventTimer(const float, const float=0.0f); ///< Constructor.

    bool Triggered(); ///< Check if triggered.
    void SetDelay(const float); ///< Set fixed delay between events.
    void SetDelay(const float, const float); ///< Set delay between events.
}; //LEventTimer

#endif //__L4RC_ENGINE_EVENTTIMER_H__
