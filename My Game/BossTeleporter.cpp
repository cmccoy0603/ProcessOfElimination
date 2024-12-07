#include "BossTeleporter.h"
#include "Player.h"
#include "RoomManager.h"
#include "UIManager.h"

BossTeleporter::BossTeleporter(const Vector2& pos) : CObject(eSprite::TeleportTile, pos) {

}

void BossTeleporter::move() {
	if (m_vPos.Distance(m_vPos, m_pPlayer->m_vPos) < 75) {
		//Display little popup
		m_pUIManager->showInteractPopup = true;

		//See if the user pressed the key to teleport
		if (m_pKeyboard->Down('E')) {
			if (isBoss) {
				m_pRoomManager->startBoss();
			}
			else {
				m_pRoomManager->nextFloor();
			}
		}
	}
}

//We don't want to create a shape, screw that
void BossTeleporter::createShape() {

}