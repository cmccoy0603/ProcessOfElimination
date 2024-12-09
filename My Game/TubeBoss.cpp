#include "TubeBoss.h"
#include "ComponentIncludes.h"
#include "Player.h"
#include "ParticleManager.h"
#include "WaveController.h"

TubeBoss::TubeBoss(const Vector2& pos)
    : AbstractBoss(500, 5, 150, pos, eSprite::Tube, 0) {

    lockRotation = true;

    //First phase shoot a bunch of shots with gaps
    Behavior* radialShotOne = new RadialShoot(0, 0, 100, 10, 12, 0, this, projectileTypes::TubeRadial);
    Behavior* radialShotTwo = new RadialShoot(0, 0, 100, 10, 12, 11.25f, this, projectileTypes::TubeRadial);
    Behavior* radialShotHard = new RadialShoot(3.0f, 1.0f, 350, 10, 28, 0, this, projectileTypes::KindaBigNonPiercing);
    radialShotHard->AddCondition([&]() { return currPhase == Phase::RADIAL; });

    OperationBehavior* stopRadial = new OperationBehavior(12.0f, 0, this, ([&]() {
        shouldPickPhase = true;
        lastPhase = Phase::RADIAL; }));
    stopRadial->AddCondition([&]() { return currPhase == Phase::RADIAL; });

    //The series for the radial shot
    SeriesBehavior* radialSeries = new SeriesBehavior(1.5f, this);
    radialSeries->addPeriods({ .75f, .75f });
    radialSeries->addBehavior(radialShotOne);
    radialSeries->addBehavior(radialShotTwo);
    radialSeries->AddCondition([&]() { return currPhase == Phase::RADIAL; });

    behaviors.push_back(radialShotHard);
    behaviors.push_back(radialSeries);
    behaviors.push_back(stopRadial);


    //Shot gun blasts
    OperationBehavior* getTarget = new OperationBehavior(0, 0, this, ([&]() {
        shotgunTarget = m_pPlayer->m_vPos; }));
    Behavior* shotgunOne = new ShotgunShoot(0, 0, 375, 25, 5, 15, this, projectileTypes::KindaBigNonPiercing);
    shotgunOne->SetTarget([&]() { return shotgunTarget; });
    Behavior* shotgunTwo = new ShotgunShoot(0, 0, 375, 25, 5, 15, this, projectileTypes::Big);
    shotgunTwo->SetTarget([&]() { return shotgunTarget; });
    Behavior* shotgunThree = new ShotgunShoot(0, 0, 375, 25, 5, 15, this, projectileTypes::KindaBigNonPiercing);
    shotgunThree->SetTarget([&]() { return shotgunTarget; });
    Behavior* shotgunFour = new ShotgunShoot(0, 0, 375, 25, 5, 15, this, projectileTypes::Big);
    shotgunFour->SetTarget([&]() { return shotgunTarget; });


    //The series for the shotgun blasts
    SeriesBehavior* shotgunSeries = new SeriesBehavior(2.0f, this);
    shotgunSeries->addPeriods({ 1.0f, .05f, .15f, .15f, .15f });
    shotgunSeries->addBehavior(getTarget);
    shotgunSeries->addBehavior(shotgunOne);
    shotgunSeries->addBehavior(shotgunTwo);
    shotgunSeries->addBehavior(shotgunThree);
    shotgunSeries->addBehavior(shotgunFour);
    shotgunSeries->AddCondition([&]() { return currPhase == Phase::SHOTGUN; });

    OperationBehavior* stopShotgun = new OperationBehavior(8.0f, 0, this, ([&]() {
        shouldPickPhase = true;
        lastPhase = Phase::SHOTGUN; }));
    stopShotgun->AddCondition([&]() { return currPhase == Phase::SHOTGUN; });

    behaviors.push_back(shotgunSeries);
    behaviors.push_back(stopShotgun);

    //Sniper Phase
    OperationBehavior* flash = new OperationBehavior(0, 0, this, ([&]() {
        m_f4Tint = XMFLOAT4(100.0f, 100.0f, 100.0f, 1.0); }));
    OperationBehavior* unflash = new OperationBehavior(0, 0, this, ([&]() {
        m_f4Tint = XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0); }));
    Behavior* sniper = new LinearShoot(0, 0, 700, 35, this, projectileTypes::Big);
    sniper->SetTarget([&]() { return m_pPlayer->m_vPos; });


    //The series for the sniper
    SeriesBehavior* sniperSeries = new SeriesBehavior(2.0f, this);
    sniperSeries->addPeriods({ 1.5f, .1f, 0});
    sniperSeries->addBehavior(flash);
    sniperSeries->addBehavior(unflash);
    sniperSeries->addBehavior(sniper);
    sniperSeries->AddCondition([&]() { return currPhase == Phase::SNIPER; });

    OperationBehavior* stopSniper = new OperationBehavior(5.0f, 0, this, ([&]() {
        shouldPickPhase = true;
        lastPhase = Phase::SNIPER; }));
    stopSniper->AddCondition([&]() { return currPhase == Phase::SNIPER; });

    behaviors.push_back(sniperSeries);
    behaviors.push_back(stopSniper);


    //The Machine gun phase
    Behavior* machineGun = new LinearShoot(0.15f, 1.5f, 400, 10, this, projectileTypes::KindaBigNonPiercing);
    machineGun->SetTarget([&]() { return m_pPlayer->m_vPos; });
    machineGun->AddCondition([&]() {return currPhase == Phase::MACHINE_GUN; });

    OperationBehavior* stopMachineGun = new OperationBehavior(7.0f, 0, this, ([&]() {
        shouldPickPhase = true;
        lastPhase = Phase::MACHINE_GUN; }));
    stopMachineGun->AddCondition([&]() { return currPhase == Phase::MACHINE_GUN; });

    behaviors.push_back(machineGun);
    behaviors.push_back(stopMachineGun);

    //And finally the minion phase
    //Becomes invincible and spawns some guys
    OperationBehavior* becomeInvincible = new OperationBehavior(2.0f, 0, this, ([&]() {
        isInvincible = true;
        shouldPickPhase = false;
        numWaves = 3;
        spawnWave();
        hasDoneMinions = true;
        currPhase = Phase::INVULNERABLE;
        //Maybe even play a sound
        m_pAudio->play(eSound::Door_close, 1.5f);
        m_nCurrentFrame = 1; }));
    becomeInvincible->AddCondition([&]() { return m_health < m_maxHealth / 2 && !hasDoneMinions; });
    //Whoopsies we're vulnerable
    OperationBehavior* becomeVulnerable = new OperationBehavior(0, 0, this, ([&]() {
        isInvincible = false;
        shouldPickPhase = true;
        wrapItUpFolks = false;
        lastPhase = Phase::INVULNERABLE;
        m_nCurrentFrame = 0; }));
    becomeVulnerable->AddCondition([&]() { return wrapItUpFolks; });

    behaviors.push_back(becomeInvincible);
    behaviors.push_back(becomeVulnerable);


    //Now how do we pick the phases anyways
    OperationBehavior* pickPhase = new OperationBehavior(0, 0, this, ([&]() {
        shouldPickPhase = false;
        //Change the currPhase
        currPhase = getRandPhase(); }));
    pickPhase->AddCondition([&]() { return shouldPickPhase; });

    behaviors.push_back(pickPhase);
}

void TubeBoss::takeDamage(float amount) {
    if (isInvincible) {
        //play deflect noise
        m_pAudio->play(eSound::Block, 1.25f);
        return;
    }
    AbstractEnemy::takeDamage(amount);
}

void TubeBoss::onMinionDeath() {
    printf("On minion death with %i minions\n", numMinions);
    if (numMinions > 1) {
        numMinions--;
        return;
    }
    //Do we want to spawn another wave?
    //If no, wrap it up folks and return
    if (numWaves <= 0) {
        wrapItUpFolks = true;
        return;
    }
    //Otherwise spawn a new wave
    spawnWave();
}

void TubeBoss::spawnWave() {
    numMinions = 0;
    for (eGameObjects& obj : m_pWaveController->enemiesToSpawn(100)) {
        m_pObjectManager->create(obj, getPosNearBoss());
        numMinions++;
    }
    numWaves--;
}

void TubeBoss::onDeath() {
    //Play a shattering particle effect
    m_pParticleManager->PlayTubeExplode(m_vPos);

    m_pAudio->play(eSound::Crash, .75f);

    LivingEntity::onDeath();
}

Vector2 TubeBoss::getPosNearBoss() {
    float randOffsetX = m_pRandom->randf() * 200.0f;  ///<Random float from [0-200]
    randOffsetX -= 100.0f; ///<Now its from [-100,100];

    float randOffsetY = m_pRandom->randf() * 200.0f;  ///<Random float from [0-200]
    randOffsetY -= 100.0f; ///<Now its from [-100,100];

    Vector2 newPos = m_vPos + Vector2(randOffsetX, randOffsetY);

    return newPos;
}

Phase TubeBoss::getRandPhase() {
    Phase picked = Phase::NONE;
    //Keep trying to get a phase we haven't done before
    do {
        int rand = m_pRandom->randn(0, 3);
        switch (rand) {
            case 0:
                picked = Phase::RADIAL;
                break;
            case 1:
                picked = Phase::SHOTGUN;
                break;
            case 2:
                picked = Phase::MACHINE_GUN;
                break;
            case 3:
                picked = Phase::SNIPER;
                break;
        }
    } while (picked == lastPhase);
    
    return picked;
}

void TubeBoss::createShape() {
    bodyId = b2CreateBody(worldId, &bodyDef);
    b2Circle circle = { {0, 0}, 50.0 * m_fXScale };
    b2ShapeDef shapeDef = b2DefaultShapeDef();
    shapeDef.filter.categoryBits = collisionTypes::Enemies;
    shapeDef.filter.maskBits = collisionTypes::Environment | collisionTypes::PlayerLayer | collisionTypes::FriendlyProjectiles;
    b2CreateCircleShape(bodyId, &shapeDef, &circle);
    shapeCreated = true;
}