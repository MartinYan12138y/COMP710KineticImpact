#pragma once
// COMP710 - KineticImpact
// Infantry.h - Auto-follow + auto-fire FSM; T-key repair mode  (TDD §3.5 / §4.3 / §4.4)

#include "GameObject.h"
#include "Types.h"
#include "Vec2.h"
#include <SDL.h>

class Tank;
class Scene;

class Infantry : public GameObject
{
public:
    Infantry(Vec2 position, Faction faction);
    ~Infantry();

    void update(float dt) override;
    void render(SDL_Renderer* renderer) override;
    void onCollision(GameObject* other) override;

    // ── Repair (TDD §3.5 / §6.4) ──────────────────────────────────────────────
    // Applies 1% of section maxHp per second; prioritises destroyed sections
    void repairTank(float dt);

    // ── Combat ─────────────────────────────────────────────────────────────────
    void shootAt(GameObject* target, Scene* scene);

    // ── Configuration ──────────────────────────────────────────────────────────
    void setFollowTarget(Tank* tank)    { m_followTarget = tank; }
    void setRepairMode(bool enabled)    { m_repairMode = enabled; }
    bool isInRepairMode()         const { return m_repairMode; }

private:
    // FSM helpers (TDD §4.4)
    void followAndFight(float dt, Scene* scene);
    void updateState(float dt, Scene* scene);
    GameObject* findNearestEnemy(Scene* scene) const;

    // ── State ──────────────────────────────────────────────────────────────────
    AIState     m_state          = AIState::IDLE;
    bool        m_repairMode     = false;

    // ── Targets ────────────────────────────────────────────────────────────────
    Tank*       m_followTarget   = nullptr;  // Friendly tank to follow / repair
    GameObject* m_attackTarget   = nullptr;  // Current enemy target

    // ── Timers ─────────────────────────────────────────────────────────────────
    float       m_attackCooldown = 0.0f;     // Seconds until next shot

    SDL_Texture* m_texture = nullptr;
};
