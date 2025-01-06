/// \file sound.h
/// \brief Interface for the sound class LSound.

#ifndef __L4RC_ENGINE_SOUND_H__
#define __L4RC_ENGINE_SOUND_H__

#include <Audio.h>

#include "Defines.h"
#include "Abort.h"

#include "WindowDesc.h"
#include "Settings.h"
#include "Component.h"
#include "BaseCamera.h"

/// \brief The sound descriptor.
///
/// A sound descriptor contains the information needed to identify an instance
/// of a sound effect.

class LSoundDesc{
  public:
    size_t m_nEffectIndex = 0; ///< Effect index.
    size_t m_nInstanceIndex = 0; ///< Instance index.
}; //LSoundDesc

/// \brief The playable sound descriptor.
///
/// The playable sound descriptor describes a sound that is playable by
/// `LSound`. It consists of a pointer to a sound effect, an array of
/// pointers to instances of the sound effect, and a flag that indicates
/// whether the sound has been played in the current frame. This flag must
/// be unset at the start of each frame and set whenever an instance of
/// the sound is played.

class LPlayableSoundDesc{
  friend class LSound;

  private:
    SoundEffect* m_pSoundEffect = nullptr; ///< Sound effect.
    SoundEffectInstance** m_pInstance = nullptr; ///< Instance array.
    size_t m_nInstanceCount = 0; ///< Number of instances.
    bool m_bPlayedThisFrame = false; ///< Whether sound was started this frame.

    public:
      ~LPlayableSoundDesc();
}; //LPlayableSoundDesc

/// \brief The Audio Player. 
///
/// The Audio Player allows you to play multiple overlapping copies of sounds
/// simultaneously. It reads settings from the XML settings file, including a
/// list of file names to be loaded. It can set the volume, pitch, and position
/// of each sound instance played. Since it implements 3D sound, make sure your
/// sound files are mono, not stereo. If you hear a horrible screeching sound
/// instead of your nice sound sample, it probably means that your sound file is
/// stereo, not mono. Use a sound editor such as Audacity to convert your sound
/// from stereo to mono. Make sure you call BeginFrame once per frame to prevent
/// multiple copies of a sound from playing at the same time, which only makes
/// one sound but LOUDER.

class LSound: 
  public LWindowDesc,
  public LSettingsManager,
  public LComponent{
  
  private:
    const float DEPTH = 100.0f; ///< Default Z depth for 2D sounds.
    static bool m_bSingularityViolation; ///< Enforces that this is a singular class.

  protected:
    AudioEngine* m_pAudioEngine = nullptr; ///< XAudio 2.8 Engine wrapped up in DirectXTK.
    LPlayableSoundDesc* m_pSound = nullptr; ///< Playable sounds.
    size_t m_nCount = 0; ///< Number of sounds.

    AudioListener m_cListener; ///< Audio listener.
    Vector2 m_vEmitterPos; ///< Position of the emitter (the thing making the sound).
    Vector3 m_vListenerPos; ///< Position of the listener.

    bool m_bMuted = false; ///< Whether mute is on.
    float m_fScale = 500.0f; ///< Coordinate scale factor.

    void createInstances(size_t, size_t, SOUND_EFFECT_INSTANCE_FLAGS); ///< Create sound instances.
    void LoadByIndex(size_t, const char*); ///< Load sound by index.
    size_t getNextInstance(size_t); ///< Get the next instance that is not playing.

  public:
    LSound(); ///< Constructor.
    ~LSound(); ///< Destructor.
    
    template<class t> void Initialize(t n); ///< Initialize.
    template<class t> void Load(t, const char*); ///< Load sound.
    
    template<class t> LSoundDesc play(t, const Vector2&, float=1, float=0); ///< Play sound.
    template<class t> LSoundDesc play(t, const Vector3&, float=1, float=0); ///< Play sound.
    template<class t> LSoundDesc play(t, float=1); ///< Play sound.

    template<class t> LSoundDesc loop(t); ///< Loop a sound.
    template<class t> LSoundDesc loop(t, const Vector2&); ///< Loop a sound.
    template<class t> LSoundDesc loop(t, const Vector3&); ///< Loop a sound.
    
    template<class t> LSoundDesc vary(t, float=0.1f, float=1, float=0); ///< Play a randomly varied sound.
    template<class t> LSoundDesc vary(t, const Vector2&, float=0.1f, float=1, float=0); ///< Play a randomly varied sound.
    template<class t> LSoundDesc vary(t, const Vector3&, float=0.1f, float=1, float=0); ///< Play a randomly varied sound.

    template<class t> void setVolume(t, float); ///< Set volume for a sound

    void BeginFrame(); ///< Start of frame notification.

    void mute(); ///< Mute/unmute the sounds.
    void stop(); ///< Stop all sounds.
    template<class t> void stop(t); ///< Stop a sound.
    void stop(const LSoundDesc&); ///< Stop a sound instance.
    
    void SetListenerPos(const Vector3&); ///< Set listener position.
    void SetListenerOrient(const Vector3&, const Vector3&); ///< Set listener orientation.
    void SetListener(LBaseCamera*); ///< Set listener to camera pos and orientation.

    void SetScale(const float); ///< Set scale for the sound world.
}; //LSound

///////////////////////////////////////////////////////////////////////////////

/// Delete old sound descriptors and create the required number of new ones.
/// \tparam t Sound enumerated type.
/// \param e Number of sounds.

template<class t> inline void LSound::setVolume(t e, float volume) {
    // Ensure the sound index is within bounds
    size_t i = static_cast<size_t>(e);
    if (i >= m_nCount) return;

    // Clamp volume between 0 and 1
    volume = std::clamp(volume, 0.0f, 1.0f);

    // Iterate through all instances of this sound
    for (size_t j = 0; j < m_pSound[i].m_nInstanceCount; j++) {
        // Safely set volume for each sound instance
        if (m_pSound[i].m_pInstance[j] != nullptr) {
            m_pSound[i].m_pInstance[j]->SetVolume(volume);
        }
    }
} //setVolume


template<class t> void LSound::Initialize(t e){ 
  delete [] m_pSound; //delete any old sound descriptors
  m_nCount = (size_t)e; //number of new sound descriptors
  m_pSound = new LPlayableSoundDesc[m_nCount]; //create new playable sound descriptors
} //Initialize

/// Load information about a sound from global variable `g_xmlSettings`,
/// then load the sound sample as per that information. Abort if something
/// goes wrong. Uses `LoadByIndex()` to do the actual work.
/// \tparam t Sound enumerated type.
/// \param e Sound type.
/// \param name Sound name in XML file.

template<class t> void LSound::Load(t e, const char* name){
  LoadByIndex((UINT)e, name);
} //Load

/// Play a sound effect in mono.
/// \tparam t Sound enumerated type.
/// \param e Type of sound to be played.
/// \param vol Volume (defaults to 1.0f).
/// \return Sound descriptor for playing sound.

template<class t> LSoundDesc LSound::play(t e, float vol){
  return play(e, m_vListenerPos, vol);
} //play

/// Play a sound effect in stereo.
/// \tparam t Sound enumerated type.
/// \param e Type of sound to be played.
/// \param s Position of emitter in 2D.
/// \param vol Volume (defaults to 1.0f).
/// \param p Pitch (defaults to zero).
/// \return Sound descriptor for playing sound.

template<class t>
LSoundDesc LSound::play(t e, const Vector2& s, float vol, float p){
  return play(e, Vector3(s.x, s.y, DEPTH), vol, p);
} //play

/// Play a sound effect in stereo.
/// \tparam t Sound enumerated type.
/// \param e Type of sound to be played.
/// \param s Position of emitter in 3D.
/// \param vol Volume (defaults to 1.0f).
/// \param p Pitch (defaults to zero).
/// \return Sound descriptor for playing sound.

template<class t>
LSoundDesc LSound::play(t e, const Vector3& s, float vol, float p){
  LSoundDesc desc;
  const size_t i = (size_t)e; //index

  if(i >= m_nCount || m_bMuted || m_pSound[i].m_bPlayedThisFrame) //if bad index, or muted, or already started
    return desc; //bail out

  desc.m_nEffectIndex = i;
  const size_t instance = getNextInstance(i); //instance of sound

  if(instance < m_pSound[i].m_nInstanceCount){ //if unused copy found
    desc.m_nInstanceIndex = instance;
    m_pSound[i].m_pInstance[instance]->Play(); //play it
    m_pSound[i].m_bPlayedThisFrame = true;
    
    //set position
    AudioEmitter emitter;
    emitter.SetPosition(s/m_fScale);
    SoundEffectInstance* pInst = m_pSound[i].m_pInstance[instance];
    pInst->Apply3D(m_cListener, emitter);
    
    //set volume and pitch
    pInst->SetVolume(vol);
    pInst->SetPitch(p);
  } //if

  return desc;
} //play

/// Loop a sound effect in mono.
/// \tparam t Sound enumerated type.
/// \param e Type of sound to be looped.
/// \return Sound descriptor for playing sound.

template<class t> LSoundDesc LSound::loop(t e){
  return loop(e, m_vListenerPos);
} //loop

/// Loop a sound effect in stereo.
/// \tparam t Sound enumerated type.
/// \param e Type of sound to be looped.
/// \param s Position of emitter in 2D.
/// \return Sound descriptor for playing sound.

template<class t>
LSoundDesc LSound::loop(t e, const Vector2& s){
  return play(e, Vector3(s.x, s.y, DEPTH));
} //loop

/// Loop a sound effect in stereo.
/// \tparam t Sound enumerated type.
/// \param e Type of sound to be looped.
/// \param s Position of emitter in 3D.
/// \return Sound descriptor for playing sound.

template<class t>
LSoundDesc LSound::loop(t e, const Vector3& s){
  const size_t i = (size_t)e;
  LSoundDesc desc;

  if(i >= m_nCount || m_bMuted || m_pSound[i].m_bPlayedThisFrame) //if bad index, or muted, or already started
    return desc; //bail out
  
  desc.m_nEffectIndex = i;
  const size_t instance = getNextInstance(i); //instance of sound

  if(instance < m_pSound[i].m_nInstanceCount){ //if unused copy found
    desc.m_nInstanceIndex = instance;
    m_pSound[i].m_pInstance[instance]->Play(true); //play looped
    m_pSound[i].m_bPlayedThisFrame = true;
    
    //set position
    AudioEmitter emitter;
    emitter.SetPosition(Vector3(s));
    m_pSound[i].m_pInstance[instance]->Apply3D(m_cListener, emitter);
  } //if

  return desc;
} //loop

/// Play a sound effect in mono, but slightly differently each  time it is 
/// played. The pitch is varied up and down by a random amount scaled by a
/// coefficient of variability that is provided as a parameter.
/// \tparam t Sound enumerated type.
/// \param e Type of sound to be played.
/// \param var Coefficient of variability (defaults to 0.25).
/// \param vol Volume (defaults to 1.0).
/// \param p Pitch (defaults to 0).
/// \return Sound descriptor for playing sound.

template<class t>
LSoundDesc LSound::vary(t e, float var, float vol, float p){
  p += var*(2.0f*m_pRandom->randf() - 1.0f); //vary pitch
  return play(e, m_vEmitterPos, vol, p); //play at new volume and pitch
} //vary

/// Play a sound effect in stereo, but slightly differently each  time it is
/// played. The pitch is varied up and down by a random amount scaled by a
/// coefficient of variability that is provided as a parameter.
/// \tparam t Sound enumerated type.
/// \param e Type of sound to be played.
/// \param s Position of emitter in 2D.
/// \param var Coefficient of variability (defaults to 0.25).
/// \param vol Volume (defaults to 1.0).
/// \param p Pitch (defaults to 0).
/// \return Sound descriptor for playing sound.

template<class t>
LSoundDesc LSound::vary(t e, const Vector2& s, float var, float vol, float p){
  p += var*(2.0f*m_pRandom->randf() - 1.0f); //vary pitch
  return play(e, s, vol, p); //play at new volume and pitch
} //vary

/// Play a sound effect in stereo, but slightly differently each  time it is 
/// played. The pitch is varied up and down by a random amount scaled by a
/// coefficient of variability that is provided as a parameter.
/// \tparam t Sound enumerated type.
/// \param e Type of sound to be played.
/// \param s Position of emitter in 3D.
/// \param var Coefficient of variability (defaults to 0.25).
/// \param vol Volume (defaults to 1.0).
/// \param p Pitch (defaults to 0).
/// \return Sound descriptor for playing sound.

template<class t>
LSoundDesc LSound::vary(t e, const Vector3& s, float var, float vol, float p){
  p += var*(2.0f*m_pRandom->randf() - 1.0f); //vary pitch
  return play(e, s, vol, p); //play at new volume and pitch
} //vary

/// Stop all instances of a sound effect.
/// \tparam t Sound enumerated type.
/// \param e Type of sound to be stopped.

template<class t>void LSound::stop(t e){
  size_t i = (size_t)e; //index
  if(i >= m_nCount)return; //out of range

  for(int j=0; j<m_pSound[i].m_nInstanceCount; j++) //for each instance
    m_pSound[i].m_pInstance[j]->Stop(); //stop instance
} //stop

#endif //__L4RC_ENGINE_SOUND_H__
