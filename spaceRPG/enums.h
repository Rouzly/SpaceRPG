#pragma once
enum class ResourceType {
    FOOD,
    ENERGY,
    MINERALS,
    FUEL,
    ARTIFACTS
};

enum class ArtifactType {
    RESOURCE,
    TECH_TYPE,
    RELIC,
    MODULE,
    CONSUMABLE
};

enum class ModuleSlot {
    SHIELD,
    WEAPON,
    SCANNER,
    UTILITY
};

enum class ExpeditionStatus {
    PLANNING,
    IN_PROGRESS,
    COMPLETED,
    FAILED,
    LOST
};

enum class QuestObjective {
    EXPLORE_SECTOR,
    GATHER_RESOURCES,
    RESEARCH_TECH,
    DEFEND_COLONY,
    DIPLOMACY,
    DEFEAT_ALIENS
};

enum class AlienRace {
    ZORGS,      // Агрессивные
    VENARI,     // Торговцы
    MYSTICS,    // Дают технологии
    NEUTRALS    // Нейтральные
};

enum class DisasterType {
    METEOR_SHOWER,
    SOLAR_FLARE,
    SPACE_STORM,
    EARTHQUAKE,
    ALIEN_INFESTATION
};