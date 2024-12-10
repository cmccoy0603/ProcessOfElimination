#include "BossTeleporter.h"
#include "Player.h"
#include "RoomManager.h"
#include "UIManager.h"

BossTeleporter::BossTeleporter(const Vector2& pos) : CObject(eSprite::TeleportTile, pos) {
	m_fXScale = 1.25f;
	m_fYScale = 1.25f;
}

void BossTeleporter::move() {
	if (m_vPos.Distance(m_vPos, m_pPlayer->m_vPos) < 75) {
		//Display little popup
		m_pUIManager->showInteractPopup = true;
		m_pUIManager->interactText = isBoss == true ? "Press 'E' to go to boss" : "Press 'E' to continue";

		//See if the user pressed the key to teleport
		if (m_pKeyboard->TriggerDown('E')) {
			if (isBoss) {
				m_pRoomManager->startBoss();
			}
			else {
				m_pRoomManager->nextFloor();
			}
			kill();
		}
	}
}

//We don't want to create a shape, screw that
void BossTeleporter::createShape() {

}