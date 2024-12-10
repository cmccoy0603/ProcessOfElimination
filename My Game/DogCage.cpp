#include "DogCage.h"
#include "Player.h"
#include "RoomManager.h"
#include "UIManager.h"
#include <Timer.h>
#include <Sound.h>

DogCage::DogCage(const Vector2& pos) : CObject(eSprite::Cage, pos) {
	//Play a sound upon its spawn
	m_pAudio->play(eSound::DogWhine);
	lastBark = m_pTimer->GetTime();
}

void DogCage::move() {
	CObject::move();

	float distance = m_vPos.Distance(m_vPos, m_pPlayer->m_vPos);
	if (distance < 75) {
		//Display little popup
		m_pUIManager->showInteractPopup = true;
		m_pUIManager->interactText = "Press 'E' to go to interact";

		//See if the user pressed the key to teleport
		if (m_pKeyboard->TriggerDown('E')) {
			if (m_pPlayer->getrecharge() < 0) {
				//If the player doesn't have enough energy
				return;
			}
			m_pPlayer->decrementRecharge();	///<Get rid of a battery
			//Spawn a dog
			m_pObjectManager->create(eGameObjects::Dog, m_vPos);
			//Give a little notification
			m_pUIManager->showUpgradeNotification(L"You got a dog");
			//Delete yourself
			kill();
		}
	}
	//Have the dog make a noise occasionally
	else if (distance < 800) {
		if (lastBark + 20.0 < m_pTimer->GetTime()) {
			lastBark = m_pTimer->GetTime();
			m_pAudio->play(eSound::DogGroan);
		}
	}
}

//We don't want to create a shape, screw that
void DogCage::createShape() {

}