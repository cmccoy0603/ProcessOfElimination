/// \file BaseCamera.h
/// \brief Interface for the base camera class LBaseCamera.

#ifndef __L4RC_ENGINE_BASECAMERA_H__
#define __L4RC_ENGINE_BASECAMERA_H__

#include "CameraCommon.h"
#include "SpriteDesc.h"

/// \brief The base camera.
///
/// Basic camera functionality including position, orientation, velocity, and
/// frustum culling. 

class LBaseCamera: public LCameraCommon{
  protected: 
    Vector3 m_vPos = Vector3::Zero; ///< Position.
    Vector3 m_vVel = Vector3::Zero; ///< Velocity.

    float m_fYaw = 0.0f; ///< Yaw angle.
    float m_fPitch = 0.0f; ///< Pitch angle.
    float m_fRoll = 0.0f; ///< Roll angle.

    Vector3 m_vView = Vector3::UnitZ; ///< View vector.
    Vector3 m_vUp = Vector3::UnitY; ///< Up vector.

	  BoundingFrustum m_frustum; ///< View frustum for frustum clipping.

    void BuildViewFrustum(); ///< Build the view frustum.
    virtual void Update(); ///< Update matrices and frustum.

  public:
    LBaseCamera(); ///< Constructor.

    void SetPerspective(float, float, float, float); ///< Set perspective camera.
    void SetOrthographic(float, float, float, float); ///< Set orthographic camera.

    virtual void Move(float); ///< Move along velocity vector.
    void MoveTo(const Vector3&); ///< Move to new position.
    void AddToPos(const Vector3&); ///< Add to position.

    void SetVel(const Vector3&); ///< Set velocity.

    void AddToYaw(float); ///< Add to yaw.
    void AddToPitch(float); ///< Add to pitch.
    void AddToRoll(float); ///< Add to roll.
    
    void SetYaw(float); ///< Set yaw.
    void SetPitch(float); ///< Set pitch.
    void SetRoll(float); ///< Set roll.
    
    const float GetYaw() const; ///< Get yaw.
    const float GetPitch() const; ///< Get pitch.
    const float GetRoll() const; ///< Get roll.

    void RotateToFaceCamera(LSpriteDesc3D&); ///< Rotate to face camera.

    bool BoxInFrustum(const BoundingBox&); ///< Does the box overlap the view frustum?
    
    const Vector3& GetViewVector() const; ///< Get the view vector.
    const Vector3& GetUpVector() const; ///< Get the up vector.
    const BoundingFrustum& GetFrustum() const; ///< Get the view frustum.
    const Vector3& GetPos() const; ///< Get position.
}; //LBaseCamera

#endif //__L4RC_ENGINE_BASECAMERA_H__
