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
		
		if (rand()%6 <= 1) {
			contents.push_back(eGameObjects::SpeedUp);
		}
		else if (rand() % 6 <= 2) {
			contents.push_back(eGameObjects::RenewableBattery);
		}
		else if (rand() % 6 <= 3) {
			contents.push_back(eGameObjects::Bigbattery);
		}
		else if (rand() % 6 <= 4) {
			contents.push_back(eGameObjects::HealthUp);
		}
		else if (rand() % 6 <= 5) {
			contents.push_back(eGameObjects::FireRateUp);
		}
		else if (rand() % 6 <= 6) {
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