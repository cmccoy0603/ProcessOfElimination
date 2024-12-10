#include "ParticleManager.h"
#include <ParticleEngine.h>
#include "ObjectManager.h"
#include <Random.h>
#include <Timer.h>
#include <limits>

ParticleManager::ParticleManager() {

}

void ParticleManager::PlayExplosion(const Vector2 center, float radius) {
	for (int i = 0; i < 25; i++) {
		LParticleDesc2D d;
		d.m_vPos = center;
		//Move the particle around somewhere
		float randomX = m_pRandom->randf();
		float randomY = m_pRandom->randf();

		//Shift the random x and y value
		randomX = (randomX * 2.0 * radius) - radius;
		randomY = (randomY * 2.0 * radius) - radius;
		//Update the particles position
		d.m_vPos += Vector2(randomX, randomY);

		d.m_nSpriteIndex = (UINT)eSprite::Spark;
		d.m_fLifeSpan = 0.30f;
		d.m_fMaxScale = 1.5f;
		d.m_fScaleInFrac = 0.4f;
		d.m_fScaleOutFrac = 0.3f;
		d.m_fFadeOutFrac = 0.5f;
		d.m_f4Tint = XMFLOAT4(Colors::Orange);
		m_pParticleEngine->create(d);
	}
}

void ParticleManager::PlaySplat(const Vector2 center) {
	//Play a few particles
	for (int i = 0; i < 15; i++) {
		//Degrees
		
		float randf = static_cast <float> (rand()) / static_cast <float> (RAND_MAX); //random number from 0.0 to 1.0
		float randomOffset = static_cast <float> (rand()) / static_cast <float> (RAND_MAX); //random number from 0.0 to 1.0
		randomOffset *= (PI * 2.0);   //random number from 0.0 to PI/2

		LParticleDesc2D d;
		d.m_nSpriteIndex = (UINT)eSprite::Splat_fragment;
		d.m_nCurrentFrame = m_pRandom->randn(0, 2);
		d.m_vPos = center;
		d.m_fLifeSpan = 0.5f;
		d.m_fMaxScale = 1.5f;
		d.m_fScaleInFrac = 0.2f;
		d.m_fFadeOutFrac = 0.9f;
		Vector2 direction = Vector2(cos(randomOffset), sin(randomOffset));
		direction.Normalize();
		d.m_vVel = direction * (200.0 + 100.0 * randf);
		d.m_vAccel = -direction * 5.0;
		m_pParticleEngine->create(d); //create particle
	}

	//Leave a decal
	Vector2 decalCenter = center;
	m_pObjectManager->createDecal(5.0f, decalCenter, eSprite::Splat);
}

void ParticleManager::PlayTubeExplode(const Vector2 center) {
	//Play a few particles
	for (int i = 0; i < 1125; i++) {
		//Degrees

		float randf = static_cast <float> (rand()) / static_cast <float> (RAND_MAX); //random number from 0.0 to 1.0
		float randomOffset = static_cast <float> (rand()) / static_cast <float> (RAND_MAX); //random number from 0.0 to 1.0
		randomOffset *= (PI * 2.0);   //random number from 0.0 to PI/2

		LParticleDesc2D d;
		d.m_nSpriteIndex = (UINT)eSprite::Glass_fragment;
		d.m_nCurrentFrame = m_pRandom->randn(0, 2);
		d.m_vPos = center;
		d.m_fLifeSpan = (randf * 4.5f);
		d.m_fMaxScale = 1.15;
		d.m_fScaleInFrac = 0.1f;
		d.m_fFadeOutFrac = 0.3f;
		Vector2 direction = Vector2(cos(randomOffset), sin(randomOffset));
		direction.Normalize();
		d.m_vVel = direction * (100 + m_pRandom->randn(100, 250) * randf);
		d.m_vAccel = Vector2::Zero;
		d.m_fRoll = randomOffset;
		m_pParticleEngine->create(d); //create particle
	}

	for (int i = 0; i < 500; i++) {
		//Degrees

		float randf = static_cast <float> (rand()) / static_cast <float> (RAND_MAX); //random number from 0.0 to 1.0
		float randomOffset = static_cast <float> (rand()) / static_cast <float> (RAND_MAX); //random number from 0.0 to 1.0
		randomOffset *= (PI * 2.0);   //random number from 0.0 to PI/2

		LParticleDesc2D d;
		d.m_nSpriteIndex = (UINT)eSprite::Liquid_fragment;
		d.m_nCurrentFrame = m_pRandom->randn(0, 2);
		d.m_vPos = center;
		d.m_fLifeSpan = 4.0f;
		d.m_fMaxScale = 1.25f;
		d.m_fScaleInFrac = 0.2f;
		d.m_fFadeOutFrac = 0.4f;
		Vector2 direction = Vector2(cos(randomOffset), sin(randomOffset));
		direction.Normalize();
		d.m_vVel = direction * (75 + m_pRandom->randn(50, 150) * randf);
		d.m_vAccel = Vector2::Zero;
		d.m_fRoll = randomOffset;
		m_pParticleEngine->create(d); //create particle
	}

	//Leave a decal
	Vector2 decalCenter = center;
	float max = std::numeric_limits<float>::max();
	m_pObjectManager->createDecal(max, decalCenter, eSprite::Destroyed_tube);
}


Decal::Decal(float lifetime, eSprite t, Vector2 pos) : CObject(t, pos) {
	timeStart = m_pTimer->GetTime();
	timeEnd = timeStart + lifetime;
	//fadeStart = timeStart + (lifetime / 2);
}

void Decal::move() {
	float currTime = m_pTimer->GetTime();
	//If its life time is over kill it
	if (currTime > timeEnd) {
		kill();
	}


	float percentage =  1 - (currTime / timeEnd);
	m_fAlpha = percentage;
	
	/*
	//Only fade it if its past half its lifetime
	if (currTime >= fadeStart) {
		//Get lifetime percentage
		float percentage = std::fmin(1, 1 - ((currTime - fadeStart) / (timeEnd - fadeStart)));
		m_fAlpha = percentage;
	}
	*/

	
}

//We don't want a shape so we just make a blank function
void Decal::createShape() {
	
}