#include "Shop.h"
#include <random>
#include "ComponentIncludes.h"

Shop::Shop(const Vector2& pos) :
	CObject(eSprite::Chest, pos) {
	m_fXScale = 0.2;
	m_fYScale = 0.2;
	srand(time(NULL));
	setContents(2);
}

void Shop::setContents(int count) {
	for (int i = 0; i < count; i++) {

		if (rand() % 10 <= 2) {
			contents.push_back(eGameObjects::SpeedUp);
		}
		else if (rand() % 10 <= 3) {
			contents.push_back(eGameObjects::RenewableBattery);
		}
		else if (rand() % 10 <= 4) {
			contents.push_back(eGameObjects::Bigbattery);
		}
		else if (rand() % 10 <= 5) {
			contents.push_back(eGameObjects::HealthUp);
		}
		else if (rand() % 10 <= 6) {
			contents.push_back(eGameObjects::HealingPot);
		}
		else if (rand() % 10 <= 7) {
			contents.push_back(eGameObjects::Battery);
		}
		else {
			contents.push_back(eGameObjects::DamageUp);
		}


	}
}

void Shop::move() {
}