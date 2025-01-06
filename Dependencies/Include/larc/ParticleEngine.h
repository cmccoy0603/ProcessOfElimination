/// \file ParticleEngine.h
/// \brief Interface for the particle engine class LParticleEngine.

#ifndef __L4RC_ENGINE_PARTICLEENGINE_H__
#define __L4RC_ENGINE_PARTICLEENGINE_H__

#include "Random.h"
#include "Component.h"
#include "Particle.h"
#include "SpriteRenderer.h"

#include <list>
#include <vector>

/// \brief An abstract particle engine.
///
/// A particle engine is responsible for managing a system of particles. Its
/// step function must be called once per animation frame. Templates are used to
/// make this class independent of operating system and renderer implementation.
/// \tparam PARTICLE Partice class.
/// \tparam PARTICLEDESC Particle descriptor.
/// \tparam VECTOR Vector.

template<class PARTICLE, class PARTICLEDESC, class VECTOR>
class LParticleEngine: public LComponent{
  protected:
    std::list<PARTICLE*> m_stdList; ///< Particle list.
    
    void move(); ///< Move all particles.
    float GetLifeFraction(const PARTICLE*); ///< Get life fraction.
    void cull(); ///< Cull old dead particles
    void rescale(); ///< Compute new particle scales.
    void fade(); ///< Compute new particle alpha channel.

  public:
    LParticleEngine(); ///< Constructor.
    virtual ~LParticleEngine(); ///< Destructor.
    
    void create(const PARTICLEDESC& d); ///< Create particle.
    void step(); ///< Animation step.

    void clear(float=0.1f); ///< Fade out all particles.
    void clear(UINT); ///< Clear out a particular kind of particle. 
    
    void translate(const VECTOR&); ///< Translate.
}; //LParticleEngine

/////////////////////////////////////////////////////////////////////////////////////

/// \brief The 2D particle engine.
///
/// The 2D particle engine needs a pointer to a 2D renderer
/// and will use this to draw particles.

class LParticleEngine2D:
  public LParticleEngine<LParticle2D, LParticleDesc2D, Vector2>
{
  private:
    LSpriteRenderer* m_pRenderer = nullptr; ///< Pointer to a 2D renderer.

  public:
    LParticleEngine2D(LSpriteRenderer*); ///< Constructor.
    void Draw(); ///< Draw particles.
}; //LParticleEngine2D

/////////////////////////////////////////////////////////////////////////////////////

/// \brief The 3D particle engine.
///
/// The 3D particle engine can deliver a vector of 3D sprite
/// descriptors that need to be rendered.

class LParticleEngine3D:
  public LParticleEngine<LParticle3D, LParticleDesc3D, Vector3>
{
  private: 
    LBaseCamera* m_pCamera = nullptr; ///< Pointer to a camera.

  public:
    LParticleEngine3D(LBaseCamera* = nullptr); ///< Constructor.

    void GetRenderList(std::vector<LSpriteDesc3D>&); ///< Get render list.
}; //LParticleEngine3D

#endif //__L4RC_ENGINE_PARTICLEENGINE_H__
