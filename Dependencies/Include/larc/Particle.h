/// \file Particle.h
/// \brief Interface for the particle class LParticle.

#ifndef __L4RC_ENGINE_PARTICLE_H__
#define __L4RC_ENGINE_PARTICLE_H__

#include "Defines.h"
#include "SpriteDesc.h"

/// \brief The particle descriptor.
///
/// The particle descriptor describes a particle. It's templated so that we can
/// define a 2D and a 3D version with a minimum of fuss.
/// \tparam VECTOR A vector class.
/// \tparam SPRITEDESC A sprite descriptor class.

template<class VECTOR, class SPRITEDESC>
class LParticleDesc: public SPRITEDESC{
  public:
    VECTOR m_vVel = VECTOR::Zero; ///< Velocity.
    VECTOR m_vAccel = VECTOR::Zero; ///< Acceleration.

    float m_fFriction = 0.0f; ///< Coefficient of friction.
    float m_fRSpeed = 0.0f; ///< Rotational speed.
    float m_fLifeSpan = FLT_MAX; ///< Time it will live for.

    float m_fMaxScale = 1.0f; ///< Maximum scale.
    float m_fScaleInFrac = 0.0f; ///< Fraction of life growing in.
    float m_fScaleOutFrac = 0.0f; ///< Fraction of life shrinking out.

    float m_fFadeInFrac = 0.0f; ///< Fraction of life fading in.
    float m_fFadeOutFrac = 0.0f; ///< Fraction of life fading out.
}; //LParticleDesc

/// \brief A particle.
///
/// A particle is a sprite that exists for a brief time. It can grow in and
/// shrink out, and also fade in and fade out using an alpha channel. It's
/// templated so we can define a 2D and a 3D version with a minimum of fuss.
/// \tparam VECTOR A vector class.
/// \tparam SPRITEDESC A sprite descriptor class.
 
template<class VECTOR, class SPRITEDESC>
class LParticle: public LParticleDesc<VECTOR, SPRITEDESC>{ 
  public:
    float m_fBirthTime = 0.0f; ///< Time of creation.

    LParticle(const LParticleDesc<VECTOR, SPRITEDESC>&, float); ///< Constructor.

    void move(float); ///< Move and rotate.
    void rescale(float); ///< Rescale.
    void fade(float); ///< Fade.
    void translate(const VECTOR&); ///< Translate.
}; //LParticle

///////////////////////////////////////////////////////////////////////////////
// Handy abbreviations for 2D and 3D.

using LParticleDesc2D = LParticleDesc<Vector2, LSpriteDesc2D>; ///< 2D particle descriptor.
using LParticleDesc3D = LParticleDesc<Vector3, LSpriteDesc3D>; ///< 3D particle descriptor.

using LParticle2D = LParticle<Vector2, LSpriteDesc2D>; ///< 2D particle.
using LParticle3D = LParticle<Vector3, LSpriteDesc3D>; ///< 3D particle.

#endif //__L4RC_ENGINE_PARTICLE_H__
