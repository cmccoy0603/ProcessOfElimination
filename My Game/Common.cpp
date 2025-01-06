/// \file Common.cpp
/// \brief Code for the class CCommon.
///
/// This file contains declarations and initial values
/// for CCommon's static member variables.

#include "Common.h"
#include "Renderer.h"
#include <Random.h>


CRenderer* CCommon::m_pRenderer = nullptr;
CObjectManager* CCommon::m_pObjectManager = nullptr;
UIManager* CCommon::m_pUIManager = nullptr;
Player* CCommon::m_pPlayer = nullptr;
Dog* CCommon::m_pDog = nullptr;
Vector2* CCommon::m_mousePos = nullptr;
int* CCommon::m_scrapAmt = nullptr;
int* CCommon::m_waveNumber = nullptr;
WaveController* CCommon::m_pWaveController = nullptr;
Vector2 CCommon::m_vWorldSize = Vector2::Zero;
LParticleEngine2D* CCommon::m_pParticleEngine = nullptr;
CTileManager* CCommon::m_pTileManager = nullptr;
RoomManager* CCommon::m_pRoomManager = nullptr;
ParticleManager* CCommon::m_pParticleManager = nullptr;

GameState* CCommon::m_pGameState = nullptr;

b2WorldId CCommon::worldId = { 0, 0 };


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

Vector3 CCommon::SmoothDamp(Vector3 currPos, Vector3 targetPos, Vector3& velocity, float smoothTime, float deltaTime, float maxSpeed) {
	float omega = 2.0f / smoothTime;
	float x = omega * deltaTime;
	float exp = 1.0f / (1.0f + x + 0.48f * x * x + 0.235f * x * x * x);

	Vector3 delta = targetPos - currPos;

	//Want to make sure it doesn't move too fast
	float maxDelta = maxSpeed * smoothTime;

	//Clamp the delta into the maxes (so it doesn't move too fast)
	delta.x = std::clamp(delta.x, -maxDelta, maxDelta);
	delta.y = std::clamp(delta.y, -maxDelta, maxDelta);
	delta.z = std::clamp(delta.z, -maxDelta, maxDelta);

	//Make a temp velocity
	Vector3 temp = (velocity + omega * delta) * deltaTime;
	velocity = (velocity - omega * temp) * exp;

	Vector3 output = currPos + delta + temp;

	return output;
}

float CCommon::EaseInOut(float t) {
	return t < 0.5f ? 4 * t * t * t : 1 - std::pow(-2 * t + 2, 3) / 2;
}

template <typename T>
T CCommon::GetRandomElement(const std::vector<T>& vec) {
	if (vec.empty()) {
		throw std::invalid_argument("Vector is empty, cannot get a random element.");
	}

	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_int_distribution<> dis(0, vec.size() - 1);

	return vec[dis(gen)];
}

float CCommon::lerp(float a, float b, float t) {
	return (a * (1.0 - t)) + (b * t);
}

Vector2 CCommon::toVector(b2Vec2 in) {
	return Vector2(in.x, in.y);
}