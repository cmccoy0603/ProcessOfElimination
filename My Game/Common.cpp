/// \file Common.cpp
/// \brief Code for the class CCommon.
///
/// This file contains declarations and initial values
/// for CCommon's static member variables.

#include "Common.h"
#include "Renderer.h"


CRenderer* CCommon::m_pRenderer = nullptr;
CObjectManager* CCommon::m_pObjectManager = nullptr;
UIManager* CCommon::m_pUIManager = nullptr;
Player* CCommon::m_pPlayer = nullptr;
Vector2* CCommon::m_mousePos = nullptr;
int* CCommon::m_scrapAmt = nullptr;
int* CCommon::m_waveNumber = nullptr;
WaveController* CCommon::m_pWaveController = nullptr;
Vector2 CCommon::m_vWorldSize = Vector2::Zero;
LParticleEngine2D* CCommon::m_pParticleEngine = nullptr;
CTileManager* CCommon::m_pTileManager = nullptr;


float CCommon::GetRadians(Vector2 posOne, Vector2 posTwo) {
	Vector2 diff = posTwo - posOne;
	float angleRad = atan2f(diff.y, diff.x);
	return angleRad;
}

float CCommon::GetDegrees(Vector2 posOne, Vector2 posTwo) {
	Vector2 diff = posTwo - posOne;
	float angleRad = atan2f(diff.y, diff.x);
	return XMConvertToDegrees(angleRad);
}

float CCommon::GetRadiansBetween(Vector2 posOne, Vector2 posTwo) {
	Vector2 vec(-posTwo.y, posTwo.x);
	float b = posOne.Dot(posTwo);
	float p = posOne.Dot(vec);
	return atan2f(p, b);
}

Vector2 CCommon::RotateVector(Vector2 vec, float angle) {
	Vector2 result = Vector2::Zero;
	result = vec.x * Vector2(cos(angle), sin(angle)) + vec.y * Vector2(-sin(angle), cos(angle));
	return result;
}