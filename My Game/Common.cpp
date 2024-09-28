/// \file Common.cpp
/// \brief Code for the class CCommon.
///
/// This file contains declarations and initial values
/// for CCommon's static member variables.

#include "Common.h"

#include "GameDefines.h"


CRenderer* CCommon::m_pRenderer = nullptr;
CObjectManager* CCommon::m_pObjectManager = nullptr;
Player* CCommon::m_pPlayer = nullptr;
Vector2* CCommon::m_mousePos = nullptr;

float CCommon::getDegrees(Vector2 posOne, Vector2 posTwo) {
	float delta_x = posTwo.x - posOne.x;
	float delta_y = posTwo.y - posOne.y;
	float angleRad = atan2f(delta_y, delta_x);
	return XMConvertToDegrees(angleRad);
}