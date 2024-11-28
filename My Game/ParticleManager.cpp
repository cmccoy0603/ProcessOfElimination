#include "ParticleManager.h"
#include <ParticleEngine.h>
#include <Random.h>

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