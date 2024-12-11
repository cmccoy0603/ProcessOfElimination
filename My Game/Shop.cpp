#include "Shop.h"
#include <random>
#include "ComponentIncludes.h"
#include "UIManager.h"

Shop::Shop(const Vector2& pos) :
	CObject(eSprite::Shop, pos) {
	m_fXScale = 0.2;
	m_fYScale = 0.2;
	srand(time(NULL));
	setContents();
}

void Shop::setContents() {
	for (int i = 0; i < weaponCount; i++) {
		
		if (rand() % 7 <= 0) {
			contents.push_back(eGameObjects::Shotgun);
			lines.push_back(to_string(i + 1) + ": Shotgun, 30 Scrap");
			priceTable[i] = 30;
		}
		else if (rand() % 7 <= 1) {
			contents.push_back(eGameObjects::Sniper);
			lines.push_back(to_string(i + 1) + ": Sniper Rifle, 30 Scrap");
			priceTable[i] = 30;
		}
		else if (rand() % 7 <= 2) {
			contents.push_back(eGameObjects::PelletGun);
			lines.push_back(to_string(i + 1) + ": Pellet Gun, 25 Scrap");
			priceTable[i] = 25;
		}
		else if (rand() % 7 <= 3) {
			contents.push_back(eGameObjects::BetterRifle);
			lines.push_back(to_string(i + 1) + ": Assault Rifle, 15 Scrap");
			priceTable[i] = 15;
		}
		else if (rand() % 7 <= 4) {
			contents.push_back(eGameObjects::MachineGun);
			lines.push_back(to_string(i + 1) + ": Machine Gun, 40 Scrap");
			priceTable[i] = 40;
		}
		else if (rand() % 7 <= 5) {
			contents.push_back(eGameObjects::RocketLauncher);
			lines.push_back(to_string(i + 1) + ": Rocket Launcher, 50 Scrap");
			priceTable[i] = 50;
		}
		else {
			contents.push_back(eGameObjects::BurstRifle);
			lines.push_back(to_string(i + 1) + ": Burst Rifle, 30 Scrap");
			priceTable[i] = 30;
		}
	}

	for (int i = 0; i < pickupCount; i++) {

		if (rand() % 7 <= 0) {
			contents.push_back(eGameObjects::SpeedUp);
			lines.push_back(to_string(i + 1 + weaponCount) + ": Speed Upgrade, 15 Scrap");
			priceTable[i + weaponCount] = 15;
		}
		else if (rand() % 7 <= 1) {
			contents.push_back(eGameObjects::Bigbattery);
			lines.push_back(to_string(i + 1 + weaponCount) + ": Big Battery, 15 Scrap");
			priceTable[i + weaponCount] = 15;
		}
		else if (rand() % 7 <= 2) {
			contents.push_back(eGameObjects::HealthUp);
			lines.push_back(to_string(i + 1 + weaponCount) + ": Health Upgrade, 15 Scrap");
			priceTable[i + weaponCount] = 15;
		}
		else if (rand() % 7 <= 3) {
			contents.push_back(eGameObjects::FireRateUp);
			lines.push_back(to_string(i + 1 + weaponCount) + ": Fire Rate Upgrade, 15 Scrap");
			priceTable[i + weaponCount] = 15;
		}
		else if (rand() % 7 <= 4) {
			contents.push_back(eGameObjects::RenewableBattery);
			lines.push_back(to_string(i + 1 + weaponCount) + ": Energy Reduction Upgrade, 15 Scrap");
			priceTable[i + weaponCount] = 15;
		}
		else if (rand() % 7 <= 5) {
			contents.push_back(eGameObjects::Battery);
			lines.push_back(to_string(i + 1 + weaponCount) + ": Battery, 10 Scrap");
			priceTable[i + weaponCount] = 10;
		}
		else {
			contents.push_back(eGameObjects::DamageUp);
			lines.push_back(to_string(i + 1 + weaponCount) + ": Damage Upgrade, 15 Scrap");
			priceTable[i + weaponCount] = 15;
		}
	}
}

void Shop::move() {
	float distance = m_vPos.Distance(m_vPos, m_pPlayer->m_vPos);

	if (distance < 75 && open == false) {
		m_pUIManager->interactText = "Press 'E' to view shop";
		//Display little popup
		m_pUIManager->showInteractPopup = true;

		//See if the user pressed the key to teleport
		if (m_pKeyboard->Down('E')) {
			open = true;
		}
	}
	else if (distance < 75 && open == true) {
		m_pUIManager->shopLines = lines;
		m_pUIManager->showShop = true;

		if (m_pKeyboard->Down('1')) {
			if (*m_scrapAmt >= priceTable[0]) {
				*m_scrapAmt -= priceTable[0];
				m_pObjectManager->createPickup(contents.at(0), m_vPos);
				open = false;
			}
		}
		if (m_pKeyboard->Down('2')) {
			if (*m_scrapAmt >= priceTable[1]) {
				*m_scrapAmt -= priceTable[1];
				m_pObjectManager->createPickup(contents.at(1), m_vPos);
				open = false;
			}
		}
		if (m_pKeyboard->Down('3')) {
			if (*m_scrapAmt >= priceTable[2]) {
				*m_scrapAmt -= priceTable[2];
				m_pObjectManager->createPickup(contents.at(2), m_vPos);
				open = false;
			}
		}
		if (m_pKeyboard->Down('4')) {
			if (*m_scrapAmt >= priceTable[3]) {
				*m_scrapAmt -= priceTable[3];
				m_pObjectManager->createPickup(contents.at(3), m_vPos);
				open = false;
			}
		}
		if (m_pKeyboard->Down('5')) {
			if (*m_scrapAmt >= priceTable[4]) {
				*m_scrapAmt -= priceTable[4];
				m_pObjectManager->createPickup(contents.at(4), m_vPos);
				open = false;
			}
		}
	}
	else {
		open = false;
	}
}