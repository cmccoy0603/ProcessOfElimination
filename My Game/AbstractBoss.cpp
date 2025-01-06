#include "AbstractBoss.h"
#include "WaveController.h"

AbstractBoss::AbstractBoss(float health, float damage, float speed, const Vector2& position, eSprite spriteType, float scrapAmt) : AbstractEnemy(health, damage, speed, position, spriteType, scrapAmt) {

}

void AbstractBoss::onDeath() {
    m_pWaveController->bossDeath();
    dropScrap();
    LivingEntity::onDeath();
    bossDrop();
}

void AbstractBoss::onMinionDeath() {
    return;
}

void AbstractBoss::bossDrop() {
    //Drop two health potions (so the player isn't almost dead going to level 2
    for (int i = 0; i < 2; i++) {
        CObject* object = m_pObjectManager->createPickup(eGameObjects::HealingPot, randomNearbyPos());
        BatteryDrop* batteryDrop = dynamic_cast<BatteryDrop*>(object);
    }

	eGameObjects drop = eGameObjects::EnergyPotion;

    //Drop a powerup
	int rand = m_pRandom->randn(0, 6);
	if (rand <= 1) {
		drop = eGameObjects::DamageUp;
	}
	else if (rand <= 2) {
		drop = eGameObjects::RenewableBattery;
	}
	else if (rand <= 3) {
		drop = eGameObjects::Bigbattery;
	}
	else if (rand <= 4) {
		drop = eGameObjects::HealthUp;
	}
	else if (rand <= 5) {
		drop = eGameObjects::FireRateUp;
	}
	else if (rand <= 6) {
		drop = eGameObjects::SpeedUp;
	}

	m_pObjectManager->createPickup(drop, m_vPos);
}