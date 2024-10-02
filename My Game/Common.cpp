/// \file Common.cpp
/// \brief Code for the class CCommon.
///
/// This file contains declarations and initial values
/// for CCommon's static member variables.

#include "Common.h"


CRenderer* CCommon::m_pRenderer = nullptr;
CObjectManager* CCommon::m_pObjectManager = nullptr;
Player* CCommon::m_pPlayer = nullptr;
Vector2* CCommon::m_mousePos = nullptr;


float CCommon::GetDegrees(Vector2 posOne, Vector2 posTwo) {
	Vector2 diff = posTwo - posOne;
	float angleRad = atan2f(diff.y, diff.x);
	return angleRad;
}