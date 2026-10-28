#ifndef MAP_H
#define MAP_H

#include "raylib.h"
#include "defs/types_env.h"
#include "defs/constants.h"

void InitNewMap(Map* map,char* name,int rows, int columns);
void InitMap(Map* map);
void Draw_MapEntity(MapEntity* entity, Map* map);
void UpdateEntityMovement(Map* map, float dt);
void DrawWaterEffects(Map* map,int x, int y);
void DrawSimpleSparkle(Vector2 pos, Color color, float size);
void ResetAllHitFlags(Map* map);
void Close_Map(Map* map);
MapEntity* AddEntity(Map* map);
void RemoveEntityAt(Map* map, int index);
void InitPlayer(Map* map);
Color GetEntityColor(MapEntity *entity);
void Draw_Tile(Map* map, int x, int y);
Vector2 GetWorldToIso(Vector2 worldPos);
Vector2 GetIsoWorldToGrid(Vector2 worldPos);
Vector2 GetIsoWorldToGridWithHeight(Map* map, Vector2 screenWorldPos);
Vector2 GetGridToIsoWorld(int x, int y);
int  PollTrait(Map* map, TraitFlags traits, float distance);
void AddBuilding(Map* map, BuildingZone* building);
void Remove_Building(Map* map, BuildingZone* building);
int CheckTargetTrait(Player *player,Map *map, TraitFlags trait);
void AssignNewMovementComponent(Map* map, MapEntity* entity);
void AssignNewCombatComponent(Map *map, MapEntity *entity);
MovementComponent* GetPlayerMovementComponent(Map* map);
void ApplyDamageToEnemy(Map *map, int enemy_entity_index, int damage);
void SpawnFloatingText(Map *map, Vector2 worldPos, const char *text,
                       Color color);
#endif
