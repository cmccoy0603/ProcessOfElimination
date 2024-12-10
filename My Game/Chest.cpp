#include "Chest.h"
#include <random>
#include "ComponentIncludes.h"
#include "UIManager.h"

Chest::Chest(const Vector2& pos) :
CObject(eSprite::Chest, pos) {
	m_fXScale = 0.2;
	m_fYScale = 0.2;
	srand(time(NULL));
	setContents(2);
}

void Chest::setContents(int count) {
	for (int i = 0; i < count; i++) {
		
		if (rand()%10 <= 2) {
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
		else if (rand() % 10 <= 8) {
			contents.push_back(eGameObjects::FireRateUp);
		}
		else {
			contents.push_back(eGameObjects::DamageUp);
		}

		
	}
}

void Chest::open() {
	float angle = 2*PI/contents.size();
	int i = 0;
	for (eGameObjects& obj : contents) {
		Vector2 offset = Vector2(cos(angle * i), sin(angle * i)) * 50.0;
		m_pObjectManager->createPickup(obj, m_vPos+offset);
		i++;
	}
	kill();
}

void Chest::move() {
	CObject::move();
	float distance = m_vPos.Distance(m_vPos, m_pPlayer->m_vPos);

	if (distance < openRadius && m_pPlayer->energy > openCost) {
		m_pUIManager->interactText = "Press 'E' to open chest";
		//Display little popup
		m_pUIManager->showInteractPopup = true;

		//See if the user pressed the key to teleport
		if (m_pKeyboard->Down('E')) {
			if (m_pPlayer->hasBatteries()) {
				m_pPlayer->consumeBattery();
				open();
			}
		}
	}
}