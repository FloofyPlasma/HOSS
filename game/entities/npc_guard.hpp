#pragma once

#include <hoss/Entity.hpp>
#include <hoss/Handle.hpp>
#include <hoss/Properties.hpp>

enum class FilterType {
  Everything,
  PlayersOnly,
  NPCsOnly,
  Physics,
};

enum class PatrolMode { Random, Waypoints, Stationary };

class NpcGuard : public hoss::Entity {
  HOSS_ENTITY(NpcGuard, hoss::Entity);

  float m_flPatrolSpeed = 100.f;
  float m_flAlertRange = 512.f;
  bool m_bAggressive = false;
  hoss::Handle<hoss::Entity> m_hPatrolTarget;
  FilterType m_eFilter = FilterType::Everything;
  PatrolMode m_ePatrolMode = PatrolMode::Random;

public:
  void Spawn() override;
  void Think(float dt) override;
  void OnTouch(hoss::Entity* other) override;
  void OnDestroy() override;

  static constexpr auto PROPERTIES = hoss::Props(
      hoss::Prop(&NpcGuard::m_flPatrolSpeed, "patrol_speed", 100.f)
          .Label("Patrol Speed")
          .Tooltip("Movement speed while patrolling (units/sec)"),

      hoss::Prop(&NpcGuard::m_flAlertRange, "alert_range", 512.f)
          .Label("Alert Range")
          .Tooltip("Distance at which the guard notices the player"),

      hoss::Prop(&NpcGuard::m_bAggressive, "aggressive", false)
          .Label("Aggressive")
          .Tooltip("If true, attacks on sight rather than calling for backup"),

      hoss::Prop(&NpcGuard::m_hPatrolTarget, "patrol_target")
          .Label("Patrol Target")
          .Tooltip("Entity to patrol toward. Leave empty for random patrol"),

      hoss::Prop(&NpcGuard::m_eFilter, "filter", FilterType::Everything)
          .Label("Filter")
          .Tooltip("What entity types can activate this guard's triggers"),

      hoss::Prop(&NpcGuard::m_ePatrolMode, "patrol_mode", PatrolMode::Random)
          .Label("Patrol Mode")
          .Tooltip("How the guard moves between patrol points")

  );

  float m_flThinkAccum = 0.f;
};
